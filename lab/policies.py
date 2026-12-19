"""Application policies. Replay is isolated from the worker command pipes."""
from collections import OrderedDict
from copy import deepcopy

class Pool:
    """Slotted byte storage for a second, packed copy of the catalogue."""
    sizes = (512, 96, 160, 64, 128, 256)

    def __init__(self, best):
        self.best = best
        self.blocks = [bytearray(n) for n in self.sizes]
        self.entries = {}

    def holes(self):
        occupied = [[] for _ in self.blocks]
        for i, start, size in self.entries.values():
            occupied[i].append((start, size))
        for i, block in enumerate(self.blocks):
            pos = 0
            for start, size in sorted(occupied[i])+[(len(block),0)]:
                if start > pos:
                    yield i, pos, start-pos
                pos = start+size

    def write(self, key, fields):
        if key in self.entries:
            i, start, n = self.entries.pop(key)
            self.blocks[i][start:start+n] = bytes(n)
        if fields is None:
            return
        data = ('\t'.join((key,*fields))+'\n').encode()
        fits = [h for h in self.holes() if h[2]>=len(data)]
        if not fits:
            fits=[(len(self.blocks),0,1024)]
            self.blocks.append(bytearray(1024))
        i, pos, _ = min(fits,key=lambda h:h[2]) if self.best else fits[0]
        self.blocks[i][pos:pos+len(data)] = data
        self.entries[key] = i,pos,len(data)

    def fragmentation(self):
        free = [h[2] for h in self.holes()]
        return 100*(1-max(free)/sum(free)) if free else 0

    def location(self,key):
        if key not in self.entries:
            return 'released'
        i,pos,n=self.entries[key]
        return f'B{i+1} +{pos} · {n} bytes'

class Storage:
    def __init__(self, books):
        self.pools=[Pool(False),Pool(True)]
        self.points=[[0,*(p.fragmentation() for p in self.pools)]]
        for k,v in books.items():
            self.apply(k,v)

    def apply(self,k,v):
        for pool in self.pools:
            pool.write(k,v)
        # Latest measurement at each count on the current growth path.
        count=len(self.pools[0].entries)
        self.points=self.points[:count]
        self.points.append([count,*(p.fragmentation() for p in self.pools)])

    def staged(self,k,v):
        copy=deepcopy(self)
        copy.apply(k,v)
        return copy

def schedule(batch, priority):
    # All requests ready at time zero. Python's stable sort preserves ties.
    order=sorted(batch,key=lambda r:-r[1]) if priority else batch
    elapsed=0
    result=[]
    for name,rank,cost in order:
        result.append((name,elapsed))
        elapsed+=cost
    return result

def wait_curve(batch):
    def mean(rows):
        return sum(w for _,w in rows)/len(rows)
    return [[i,*(mean(schedule(batch[:i],p)) for p in (False,True))]
            for i in range(1,len(batch)+1)]

class Cache:
    def __init__(self,capacity,lru):
        self.capacity=capacity
        self.lru=lru
        self.items=OrderedDict()
        self.hits=self.misses=0
        self.evicted=None

    def access(self,key,ids):
        self.evicted=None
        if key in self.items:
            self.hits+=1
            if self.lru:
                self.items.move_to_end(key)
            return
        self.misses+=1
        if len(self.items)==self.capacity:
            self.evicted=self.items.popitem(last=False)[0]
        self.items[key]=tuple(ids)

    def ratio(self):
        return 100*self.hits/max(1,self.hits+self.misses)

class SearchCaches:
    def __init__(self):
        self.pairs=[[Cache(n,True),Cache(n,False)] for n in range(1,9)]

    def search(self,s,field,text,capacity,policy):
        if s.status('search')!='Running':
            raise ValueError('Start or resume Search first')
        key=(field,text.strip())
        live=self.pairs[capacity-1][policy]
        hit=key in live.items
        ids=live.items[key] if hit else s.run('SEARCH',key[1],field)
        for pair in self.pairs:
            for cache in pair:
                cache.access(key,ids)
        return ids,hit

    def curve(self):
        return [[i+1,a.ratio(),b.ratio()] for i,(a,b) in enumerate(self.pairs)]
