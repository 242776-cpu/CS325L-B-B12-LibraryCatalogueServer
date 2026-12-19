"""Qt-independent supervisor. Only acknowledged transactions enter the session snapshot."""
import os, select, signal, subprocess, tempfile, time, shutil
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BIN = ROOT / '.lab-bin'
ROLES = {'cat':'Catalogue','circ':'Circulation','search':'Search & Index'}
CHANNELS = {'cat2circ':('cat','circ'), 'cat2search':('cat','search'),
            'circ2cat':('circ','cat'), 'search2cat':('search','cat')}
SEED = [('OS-001','Operating Systems','Silberschatz'),('OS-002','Modern Operating Systems','Tanenbaum'),
        ('CS-101','Data Structures','Weiss'),('CS-203','Computer Networks','Tanenbaum')]

# Signal handlers only record events. poll()/wait() reap in normal control flow.
child_events=0
def child_notice(sig,frame):
    global child_events
    child_events+=1
signal.signal(signal.SIGCHLD,child_notice)

class Rejected(Exception):
    """A business rule rejected the request before mutation."""

class Session:
    def __init__(self, log=print):
        self.log=log
        self.books={}
        self.loans={}
        self.procs={}
        self.paused=set()
        self.path=Path(tempfile.mkdtemp(prefix='b12-'))
        self.counts=dict.fromkeys(CHANNELS,0)
        self.closed=False
        try:
            for name in CHANNELS: os.mkfifo(self.path/name,0o600)
            log('FIFO directory  '+str(self.path))
            for role in ROLES: self.start(role)
        except BaseException:
            self.close()
            raise

    def start(self,r):
        if r in self.procs: raise Rejected('Already started')
        # Linux Popen uses fork/exec with a new session and two anonymous pipes.
        p=subprocess.Popen([BIN/'worker',r], cwd=self.path, stdin=subprocess.PIPE,
                           stdout=subprocess.PIPE,bufsize=0,start_new_session=True)
        self.procs[r]=p
        self.log(f'fork/exec  {r} PID={p.pid} PGID={p.pid}')
        try:
            self.ask(r,'PING')
            for id,(title,author) in self.books.items():
                self.ask(r,'RESTORE',id,title,author,self.loans.get(id,''))
        except Exception:
            self.stop(r)
            raise

    def status(self,r):
        p=self.procs.get(r)
        if not p: return 'Stopped'
        if p.poll() is not None: return 'Exited'
        return 'Paused' if r in self.paused else 'Running'

    def stop(self,r,force=False):
        p=self.procs.pop(r,None)
        self.paused.discard(r)
        if not p: return
        begin=time.monotonic()
        if p.poll() is None:
            try:
                os.killpg(p.pid,signal.SIGCONT)
                os.killpg(p.pid,signal.SIGKILL if force else signal.SIGTERM)
            except ProcessLookupError: pass
        try: p.wait(timeout=.6)
        except subprocess.TimeoutExpired:
            p.kill()
            p.wait()
        p.stdin.close()
        p.stdout.close()
        self.log(f'SIGCHLD / waitpid  {r} PID={p.pid} exit={p.returncode} notices={child_events} reaped in {(time.monotonic()-begin)*1000:.2f} ms')

    def control(self,r,action):
        if action=='Start': return self.start(r)
        if r not in self.procs: raise Rejected('Start this module first')
        if action in ('Stop','Kill'): return self.stop(r,action=='Kill')
        p=self.procs[r]
        sig=signal.SIGSTOP if action=='Pause' else signal.SIGCONT
        os.killpg(p.pid,sig)
        if action=='Pause': self.paused.add(r)
        else: self.paused.discard(r)
        self.log(f'{sig.name}  PGID={p.pid}  {r}')

    def close(self):
        if self.closed: return
        for r in list(self.procs): self.stop(r)
        shutil.rmtree(self.path)
        self.closed=True
        self.log('Removed all four FIFOs')

    def ask(self,r,*args):
        if self.status(r)!='Running': raise Rejected(ROLES[r]+' is '+self.status(r).lower())
        p=self.procs[r]
        raw=('\t'.join(args)+'\n').encode()
        if len(raw)>4096: raise Rejected('Request exceeds pipe limit')
        if os.write(p.stdin.fileno(),raw)!=len(raw): raise OSError('Short pipe write')
        end=time.monotonic()+2
        data=b''
        while not data.endswith(b'\n'):
            if not select.select([p.stdout],[],[],max(0,end-time.monotonic()))[0]:
                raise TimeoutError(r+' reply timeout')
            part=os.read(p.stdout.fileno(),4096)
            if not part: raise OSError(r+' worker exited')
            data+=part
        result=data.decode().rstrip('\n').split('\t')
        self.log(f'pipe  {r} [{p.pid}]  {args[0]}  →  {result[0]}')
        if not result[0].startswith('OK'):
            if args[0] in ('PUBLISH','REPORT','LOOK','READ','RESTORE'): raise OSError(result[0])
            raise Rejected(result[0])
        return result[1:]

    def transfer(self,name,id):
        src,dst=CHANNELS[name]
        if src=='cat': self.ask(src,'PUBLISH',id,name)
        else: self.ask(src,'REPORT' if src=='circ' else 'LOOK',id)
        result=self.ask(dst,'READ',name)
        self.counts[name]+=1
        self.log(f'FIFO  {name}  {src} → {dst}   {id}   ACK')
        return result

    def notify(self,r,sig,cmd):
        os.kill(self.procs[r].pid,sig)
        for _ in range(10):
            try: return self.ask(r,cmd)
            except Rejected as e:
                if 'waiting for' not in str(e): raise
                time.sleep(.01)
        raise OSError('Signal not acknowledged')

    def reset_workers(self):
        for r in list(self.procs): self.stop(r)
        for name in CHANNELS:
            (self.path/name).unlink(missing_ok=True)
            os.mkfifo(self.path/name,0o600)
        for r in ROLES: self.start(r)
        self.log('Restored last acknowledged session')

    def run(self,op,*values):
        v=[x.strip() for x in values]
        if any(not x or len(x.encode())>180 or not x.isprintable() for x in v):
            raise Rejected('Enter nonempty printable fields, up to 180 bytes each')
        if op=='SEARCH': return self.ask('search',op,*v)
        if op=='REFRESH': return self.notify('search',signal.SIGALRM,'REFRESH')
        if op=='LOOK':
            if any(self.status(r)!='Running' for r in ('cat','search')): raise Rejected('Start Catalogue and Search first')
            if v[0] not in self.books: raise Rejected('Unknown book ID')
            return self.transfer('search2cat',v[0])
        for r in ROLES:
            if self.status(r)!='Running': raise Rejected('Writes blocked while '+ROLES[r]+' is '+self.status(r).lower())
        id=v[0]
        if op=='ADD' and len(self.books)>=100: raise Rejected('Lab limit of 100 books')
        try:
            if op in ('ADD','UPDATE','DELETE'):
                self.ask('cat',op,*v)
            else:
                result=self.ask('circ',op,*v)
                if op=='RACE': self.lock_order=result[1]; self.log('Loan mutex order: '+result[1])
                self.transfer('circ2cat',id)
            self.transfer('cat2circ',id)
            self.transfer('cat2search',id)
            if op=='DELETE':
                self.notify('circ',signal.SIGUSR1,'CHECK')
                del self.books[id]
            elif op in ('ADD','UPDATE'): self.books[id]=tuple(v[1:])
            elif op=='RETURN': self.loans.pop(id,None)
            else: self.loans[id]=result[0] if op=='RACE' else v[1]
        except OSError:
            self.reset_workers()
            raise
        return self.loans.get(id,'')

    def pair(self,op,rows):
        if any(self.status(r)!='Running' for r in ROLES):
            raise Rejected('Start all workers first')
        if any(not x or not x.isprintable() or len(x.encode())>180 for row in rows for x in row):
            raise Rejected('Complete both rows with printable fields of up to 180 bytes')
        if op=='ADD' and len(self.books.keys() | {r[0] for r in rows})>100:
            raise Rejected('Lab limit of 100 books')
        try:
            trace,*indices=self.ask('cat','PAIR_'+op,*rows[0],*rows[1])
            accepted=[rows[int(i)] for i in indices]
            for key,_,_ in accepted:
                self.transfer('cat2circ',key)
                self.transfer('cat2search',key)
        except (OSError,Rejected):
            self.reset_workers()
            raise
        for key,t,a in accepted:
            self.books[key]=(t,a)
        self.log('Reservation order:'+trace)
        return trace,accepted

    def seed(self):
        for b in SEED:
            if b[0] not in self.books:self.run('ADD',*b)
