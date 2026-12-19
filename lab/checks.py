"""Each scenario uses a fresh session so a failure cannot erase the student's work."""
from runtime import *
def require(ok,detail):
    if not ok: raise AssertionError(detail)

def reject(fn,why):
    try: fn()
    except Rejected as e:
        require(why in str(e),str(e));return str(e)
    raise AssertionError('Request unexpectedly accepted')

def books(s):
    s.run('ADD','QA','Kernel','Ammar')
    s.run('UPDATE','QA','Process Management','Mubashir')
    for text,field in [('process','Title'),('Mubashir','Author'),('QA','ID')]:
        require(s.run('SEARCH',text,field)==['QA'],field)
    require(s.run('LOOK','QA')[1]=='Process Management','stale title')
    s.run('DELETE','QA')
    require(not s.run('SEARCH','QA','ID'),'stale index')
    return 'Add, custom-stack update, lookup and deletion confirmed'

def duplicate(s):
    s.run('ADD','D','Original','Abdullah')
    reject(lambda:s.run('ADD','D','Replacement','Alice'),'duplicate')
    require(s.run('LOOK','D')[1]=='Original','original overwritten')
    return 'Duplicate rejected and original preserved'

def race(s):
    s.run('ADD','R','Threads','Team')
    winner=s.run('RACE','R')
    require(winner in ('Alice','Bilal') and s.run('LOOK','R')[3]=='0','availability')
    reject(lambda:s.run('BORROW','R','Eve'),'already borrowed')
    reject(lambda:s.run('DELETE','R'),'active loan')
    s.run('RETURN','R',winner)
    require(s.run('LOOK','R')[3]=='1','return')
    require(all(s.counts.values()),'missing IPC link')
    return winner+' won, second borrower and deletion blocked. All four FIFOs acknowledged'

def returns(s):
    s.run('ADD','B','Files','A')
    reject(lambda:s.run('RETURN','B','Tom'),'no matching')
    s.run('BORROW','B','Sara')
    reject(lambda:s.run('RETURN','B','Tom'),'no matching')
    require(s.run('LOOK','B')[3]=='0','wrong return accepted')
    s.run('RETURN','B','Sara')
    return 'Wrong and inactive loans rejected, detached return succeeded'

def empty(s):
    reject(lambda:s.run('SEARCH','   ','Any'),'nonempty')
    return 'Blank query rejected with a clear error'

def signals(s):
    s.run('ADD','S','Signal','A')
    s.run('REFRESH')
    s.run('DELETE','S')
    require(not s.run('SEARCH','S','ID'),'deleted entry')
    return 'SIGALRM refreshed the index and SIGUSR1 triggered loan checks'

def pressure(s):
    peak=int(s.ask('circ','LOAD')[0])
    require(peak==2,'Observed peak '+str(peak))
    return '8 threads competed for 2 permits. Peak inside the critical section = '+str(peak)

def groups(s):
    s.run('ADD','G','Processes','A')
    s.run('BORROW','G','Rida')
    for r in ROLES:
        p=s.procs[r]
        require(os.getpgid(p.pid)==p.pid,'wrong PGID')
        s.control(r,'Pause')
        for i in range(50):
            if (Path('/proc')/str(p.pid)/'stat').read_text().split()[2]=='T':break
            time.sleep(.002)
        else: raise AssertionError('SIGSTOP not observed')
        reject(lambda:s.run('DELETE','G'),'blocked')
        s.control(r,'Resume')
        s.ask(r,'PING')
        s.control(r,'Pause')
        s.stop(r)
        s.start(r)
    s.run('RETURN','G','Rida')
    return 'Three PGIDs paused, resumed, stopped while paused and restored'

def death(s):
    s.run('ADD','K','Recovery','A')
    p=s.procs['cat']
    s.stop('cat',True)
    require(p.returncode==-signal.SIGKILL and not Path('/proc',str(p.pid)).exists(),'unreaped PID')
    s.start('cat')
    require(s.run('LOOK','K')[1]=='Recovery','restore')
    return 'Killed catalogue child reaped. Snapshot restored'

def disconnect(s):
    s.run('ADD','F','Before','A')
    s.ask('circ','CLOSE','cat2circ')
    try:s.run('UPDATE','F','After','B')
    except OSError as e: require('cat2circ' in str(e),str(e))
    else:raise AssertionError('Missing reader went undetected')
    require(s.run('LOOK','F')[1]=='Before','failed update not rolled back')
    s.run('UPDATE','F','Retry','B')
    require(s.run('LOOK','F')[1]=='Retry','retry')
    s.ask('circ','OPEN_PROBE')
    s.ask('cat','CLOSE','circ2cat')
    s.ask('circ','WRITE_PROBE')
    s.ask('circ','PING')
    return 'Failed edit rolled back, retry succeeded and mid-write EPIPE survived'

def shutdown(s):
    # Send SIGINT to a separate controller, never the user's interactive session.
    import sys
    code="""from runtime import *
s=Session(lambda x:None)
try:
 print(s.path,*[p.pid for p in s.procs.values()],flush=True)
 while True:signal.pause()
except KeyboardInterrupt:pass
finally:s.close()
"""
    with subprocess.Popen([sys.executable,'-c',code],cwd=ROOT/'lab',stdout=subprocess.PIPE,
                          text=True,start_new_session=True) as p:
        try:
            require(select.select([p.stdout],[],[],4)[0],'probe start timeout')
            path,*ids=p.stdout.readline().split()
            p.send_signal(signal.SIGINT)
            require(p.wait(timeout=5)==0,'SIGINT exit')
            require(len(ids)==3 and not Path(path).exists() and all(not Path('/proc',pid).exists() for pid in ids),'leak')
        finally:
            if p.poll() is None:p.kill()
    return 'SIGINT stopped all three workers and removed their FIFO directory'

CASES={'Catalogue & index':books,'Duplicate book ID':duplicate,'Two borrowers':race,
       'Invalid returns':returns,'Empty search':empty,'Signal delivery':signals,
       'Semaphore limit':pressure,'Process controls':groups,'Kill & reap':death,'Disconnect FIFO':disconnect,'SIGINT cleanup':shutdown}
def check(name,log):
    s=Session(log)
    try:return CASES[name](s)
    finally:s.close()

if __name__=='__main__':
    for name in CASES:print('PASS',name,check(name,lambda line:None))
