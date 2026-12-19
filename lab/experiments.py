import csv,subprocess
from runtime import ROOT,BIN
RUNS={
 'memory':('First-fit vs Best-fit','Records','Fragmentation (%)',['First-fit','Best-fit'],100,'module1-242740/results/fragmentation.csv'),
 'schedule':('FCFS vs Priority','Requests','Mean wait (time units)',['FCFS','Priority'],1,'graphs/circulation/fcfs_priority_waiting_time.csv'),
 'cache':('LRU vs FIFO','Cache size','Hit ratio (%)',['LRU','FIFO'],100,'module3-242779/results/lru_vs_fifo.csv'),
 'groups':('Group shutdown','Worker count','Stop time (ms)',['Stop + reap'],1,'extra-feature/process_group_experiment.csv')}
def measure(key):
    name,x,y,labels,scale,file=RUNS[key]
    target=ROOT/file
    target.parent.mkdir(exist_ok=True,parents=True)
    subprocess.run([BIN/key,target],check=True,timeout=12,capture_output=True)
    with target.open() as f: rows=list(csv.reader(f))[1:]
    if not rows:raise ValueError('Empty experiment')
    return [[int(r[0])]+[float(v)*scale for v in r[1:len(labels)+1]] for r in rows]
def render():
    subprocess.run([BIN/'render',*[ROOT/spec[-1] for spec in RUNS.values()],ROOT/'graphs'],
                   check=True,timeout=10,capture_output=True)
if __name__=='__main__':
    for key in RUNS:print(key,len(measure(key)),'measurements')
    render()
