"""B12 integrated desktop. All writes use the original Linux worker session."""
from dashboard import *
from PyQt5.QtWidgets import QScrollArea,QSpinBox,QLayout
from theme import STYLE as GLASS,decorate,paint_backdrop,fix_tabs
from PyQt5.QtGui import QPainter
from policies import Storage,SearchCaches,schedule,wait_curve

def choice(*options):
    w=QComboBox()
    w.addItems(options)
    return w

def number(low,high,value):
    w=QSpinBox()
    w.setRange(low,high)
    w.setValue(value)
    return w

class Live(Lab):
    def __init__(self):
        super().__init__()
        self.feedback('Session ready. Pick a book or enter a new ID. Changes last until you close this window.')
        self.setWindowTitle('B12   •   Library Catalogue Server   /   Integrated edition')
        self.findChild(QSplitter).setSizes([635,100])
        fix_tabs(self.tabs)

    def paintEvent(self,e):
        p=QPainter(self);paint_backdrop(self,p)

    def showEvent(self,e):
        super().showEvent(e)
        if not getattr(self,'_decorated',False):
            self._decorated=True;decorate(self)

    def page(self,name,hint):
        shell=QScrollArea()
        shell.setWidgetResizable(True)
        shell.setFrameShape(QScrollArea.NoFrame)
        body=QWidget()
        layout=QVBoxLayout(body)
        layout.setSizeConstraint(QLayout.SetMinAndMaxSize)
        layout.setContentsMargins(20,16,20,18)
        layout.setSpacing(12)
        layout.addWidget(label(hint))
        shell.setWidget(body)
        self.tabs.addTab(shell,name.replace('&','&&'))
        return layout

    def plot(self,l,key):
        c=Chart()
        c.key=key
        l.addWidget(c)
        return c

    def draw_live(self,c,points):
        c.points=points
        c.update()
        self.results[c.key]=points

    def make_library(self):
        self.store=Storage(self.session.books)
        l=self.page('Catalogue','Choose a placement policy for the packed catalogue. Select a row to edit, delete or lend it.')
        self.fit=choice('First-fit','Best-fit')
        self.id,self.title,self.author=edit('Book ID'),edit('Title'),edit('Author')
        self.id.setMaximumWidth(132)
        l.addLayout(row(self.fit,self.id,self.title,self.author,
            self.button('Add',lambda:self.change('ADD'),'primary'),
            self.button('Update',lambda:self.change('UPDATE')),
            self.button('Delete',lambda:self.change('DELETE'),'danger')))
        self.library=table(['ID','Title','Author','Loan','Active block'])
        self.library.setMinimumHeight(170)
        self.library.cellClicked.connect(self.pick)
        l.addWidget(self.library)
        l.addLayout(row(self.button('Open in Borrow',self.open_loan),None,label('APPLICATION MEMORY   /   FREE SPACE','eyebrow')))
        self.alloc=label('')
        l.addWidget(self.alloc)
        self.memoryPlot=self.plot(l,'memory')
        l.addLayout(row(label('TWO CONCURRENT WRITES','eyebrow'),None,
            self.button('Add both',lambda:self.pair('ADD')),
            self.button('Update both',lambda:self.pair('UPDATE'))))
        l.addWidget(label('Use the same ID twice to test a conflict. The first thread to reserve the ID wins.'))
        self.pair_inputs=[]
        for i in (1,2):
            fields=[edit(h) for h in ('Book ID','Title','Author')]
            self.pair_inputs.append(fields)
            l.addLayout(row(label('Row '+str(i)),*fields))
        self.pair_result=label('')
        l.addWidget(self.pair_result)
        self.fit.currentIndexChanged.connect(lambda _:self.refresh())
        self.make_loans()

    def pair(self,op):
        rows=[tuple(w.text().strip() for w in row) for row in self.pair_inputs]
        self.pair_result.clear()
        trace,accepted=self.session.pair(op,rows)
        for k,t,a in accepted:
            self.store.apply(k,(t,a))
        self.reset_cache()
        self.pair_result.setText('Reservation order  '+trace)
        return f'{len(accepted)} saved, {2-len(accepted)} conflicts. Check the catalogue above.'

    def pick(self,i,j=0):
        for k,w in enumerate([self.id,self.title,self.author]):
            w.setText(self.library.item(i,k).text())
        self.book.setCurrentText(self.id.text())
        self.refresh()

    def open_loan(self):
        if self.id.text().strip() in self.session.books:
            self.book.setCurrentText(self.id.text().strip())
        self.tabs.setCurrentIndex(1)

    def change(self,op):
        k=self.id.text().strip()
        fields=() if op=='DELETE' else (self.title.text().strip(),self.author.text().strip())
        if not k or any(not x or len(x.encode())>180 for x in (k,*fields)):
            raise ValueError('Enter a valid ID, title and author (up to 180 bytes each).')
        staged=self.store.staged(k,fields or None)
        self.session.run(op,k,*fields)
        self.store=staged
        self.reset_cache()
        self.refresh()
        if fields:self.book.setCurrentText(k)
        return f'{op} confirmed for {k}. Search cache cleared.'

    def refresh(self):
        super().refresh()
        k=self.id.text().strip()
        s=self.session
        live=self.store.pools[self.fit.currentIndex()]
        rows=[]
        for key in s.books:
            i,pos,n=live.entries[key]
            fields=live.blocks[i][pos:pos+n].decode().rstrip('\n').split('\t')
            rows.append([*fields,s.loans.get(key,'Available'),live.location(key)])
        populate(self.library,rows)
        current=self.book.currentText()
        if list(s.books)!=[self.book.itemText(i) for i in range(self.book.count())]:
            self.book.clear()
            self.book.addItems(list(s.books))
            self.book.setCurrentText(current)
        self.loan_status()
        self.alloc.setText('      |      '.join(
            f'{name}    {p.fragmentation():.3f}% fragmented'+('    '+p.location(k) if k else '')
            for name,p in zip(('First-fit','Best-fit'),self.store.pools)))
        self.draw_live(self.memoryPlot,self.store.points)

    def make_loans(self):
        l=self.page('Borrow','One copy per ID. Queue uses the selected order. Race releases all named borrowers together and records the actual lock order.')
        self.book=choice()
        self.book.setMinimumWidth(120)
        self.loan=label('')
        self.who=edit('Borrower for return')
        self.book.currentTextChanged.connect(self.loan_status)
        l.addLayout(row(self.book,self.loan,None,self.who,self.button('Return',self.return_book)))
        self.mode=choice('FCFS','Priority','Mutex race')
        self.count=number(1,3,2)
        l.addLayout(row(label('Dispatch','eyebrow'),self.mode,label('Requests'),self.count,None,
                        self.button('Run requests',self.dispatch,'primary')))
        grid=QGridLayout()
        self.inputs=[]
        for i,h in enumerate(['Arrival','Student name or ID','Priority · 9 highest','Service units']):
            grid.addWidget(label(h),0,i)
        for i in range(3):
            widgets=(edit('Student '+str(i+1)),number(1,9,[2,9,4][i]),number(1,30,[4,1,2][i]))
            self.inputs.append(widgets)
            grid.addWidget(label(str(i+1)),i+1,0)
            for j,w in enumerate(widgets):grid.addWidget(w,i+1,j+1)
        l.addLayout(grid)
        self.mode.currentIndexChanged.connect(self.configure)
        self.count.valueChanged.connect(self.configure)
        self.configure()
        self.outcome=label('Enter the student names above. Service units model waiting time for requests ready together.')
        l.addWidget(self.outcome)
        self.orders=label('')
        l.addWidget(self.orders)
        self.waitPlot=self.plot(l,'schedule')

    def configure(self,*_):
        race=self.mode.currentIndex()==2
        self.count.setMinimum(2 if race else 1)
        for i,widgets in enumerate(self.inputs):
            for j,w in enumerate(widgets):
                w.setEnabled(i<self.count.value() and (not j or not race))

    def loan_status(self,*_):
        k=self.book.currentText()
        who=self.session.loans.get(k,'')
        self.loan.setText(('On loan to '+who) if who else ('Available' if k else 'No books'))
        if self.who.property('last')!=(k,who):
            self.who.setText(who)
            self.who.setProperty('last',(k,who))

    def return_book(self):
        self.session.run('RETURN',self.book.currentText(),self.who.text())
        self.found.setRowCount(0)
        return 'Returned. The book is available again.'

    def dispatch(self):
        key=self.book.currentText()
        if key not in self.session.books:raise ValueError('Choose a book first')
        if key in self.session.loans:raise ValueError('Already issued. Return this book before another run.')
        batch=[(a.text().strip(),b.value(),c.value()) for a,b,c in self.inputs[:self.count.value()]]
        names=[a for a,_,_ in batch]
        if any(not n or not n.isprintable() or len(n.encode())>180 for n in names) or len({n.casefold() for n in names})!=len(names):
            raise ValueError('Enter distinct student names or IDs in all active rows.')
        if self.mode.currentIndex()==2:
            winner=self.session.run('RACE',key,*names)
            self.orders.setText('Mutex order    '+self.session.lock_order)
            self.draw_live(self.waitPlot,[])
            self.waitPlot.hide()
        else:
            orders=[schedule(batch,p) for p in (False,True)]
            winner=orders[self.mode.currentIndex()][0][0]
            for i,(name,_) in enumerate(orders[self.mode.currentIndex()]):
                try:
                    self.session.run('BORROW',key,name)
                except Rejected as e:
                    if not i or 'already borrowed' not in str(e):raise
            self.orders.setText('Modelled wait per request   •   same initial queue\n'+'\n'.join(
                tag+'    '+'  →  '.join(f'{a} ({b})' for a,b in rows)
                for tag,rows in zip(['FCFS','Priority'],orders)))
            self.waitPlot.show()
            self.draw_live(self.waitPlot,wait_curve(batch))
        self.found.setRowCount(0)
        self.outcome.setText(key+'   /   '+self.mode.currentText()+'   •   Issued to '+winner+
            '   •   Rejected: '+(', '.join(n for n in names if n!=winner) or 'none'))
        return f'{key} issued to {winner}. One active loan.'

    def make_search(self):
        l=self.page('Search','Search the live index. Both cache policies see identical queries. Exact ID uses the FIFO directly and bypasses cache.')
        self.policy=choice('LRU','FIFO')
        self.capacity=number(1,8,3)
        self.query=edit('Title, author or ID')
        self.field=choice('Any','Title','Author','ID')
        self.query.returnPressed.connect(lambda:self.execute(self.search))
        l.addLayout(row(self.policy,label('Slots'),self.capacity,self.query,self.field,
            self.button('Search',self.search,'primary'),self.button('Exact ID lookup',lambda:self.search(True))))
        self.found=table(['ID','Title','Author','Availability'])
        self.found.setMinimumHeight(132)
        l.addWidget(self.found)
        l.addLayout(row(label('CACHE   /   NEXT TO EVICT FIRST','eyebrow'),None,
            self.button('Clear cache',self.reset_cache),self.button('Send SIGALRM',self.signal_refresh)))
        self.details=label('')
        l.addWidget(self.details)
        self.cachePlot=self.plot(l,'cache')
        self.capacity.valueChanged.connect(self.show_cache)
        self.policy.currentIndexChanged.connect(self.show_cache)
        self.reset_cache()

    def show_cache(self,*_):
        rows=[]
        for i,c in enumerate(self.caches.pairs[self.capacity.value()-1]):
            order='   →   '.join(f'{f}/{q}' for f,q in c.items)
            rows.append(('● ' if i==self.policy.currentIndex() else '')+['LRU','FIFO'][i]+
                f'   {c.hits} hits    {c.misses} misses    {c.ratio():.1f}%    |    '+(order or 'Empty')+
                ('    |    Removed '+c.evicted[1] if c.evicted else ''))
        self.details.setText('\n'.join(rows))
        self.draw_live(self.cachePlot,self.caches.curve())

    def reset_cache(self):
        self.caches=SearchCaches()
        self.found.setRowCount(0)
        self.show_cache()
        return 'Search history and cache cleared.'

    def signal_refresh(self):
        result=super().signal_refresh()
        self.reset_cache()
        return result

    def search(self,exact=False):
        if not self.query.text().strip():
            raise ValueError('Search box is empty. Enter a title, author or book ID first.')
        if exact:return super().search(True)
        self.found.setRowCount(0)
        ids,hit=self.caches.search(self.session,self.field.currentText(),self.query.text(),
            self.capacity.value(),self.policy.currentIndex())
        populate(self.found,[[k,*self.session.books[k],'On loan' if k in self.session.loans else 'Available'] for k in ids])
        self.show_cache()
        msg=f'{self.policy.currentText()}   {"HIT" if hit else "MISS"}   •   {len(ids)} matching books'
        self.log(msg)
        return msg

    def make_processes(self):
        super().make_processes()
        l=self.tabs.widget(self.tabs.count()-1).widget().layout()
        self.nthreads=number(1,32,10)
        self.limit=number(1,32,2)
        l.addLayout(row(label('Threads'),self.nthreads,label('Test permits'),self.limit,
            self.button('Test limits',self.limits),None,self.button('Stop all groups',self.shutdown,'danger'),
            self.button('Restart stopped',self.restart)))
        l.addLayout(row(self.button('Measure group shutdown',self.groups),label('Separate groups of 1, 2, 4, 8 and 16 workers.')))
        self.groupPlot=self.plot(l,'groups')
        self.groupPlot.hide()

    def limits(self):
        n,m=self.nthreads.value(),self.limit.value()
        peak=self.session.ask('circ','LOAD',str(n),str(m))[0]
        return f'{n} test threads • permits {m} • measured peak {peak}. Live borrow limit stays at 2.'

    def shutdown(self):
        for r in ROLES:self.session.stop(r)
        return 'All three worker groups stopped. Session records retained.'

    def restart(self):
        for r in ROLES:
            if self.session.status(r)=='Exited':self.session.stop(r)
            if self.session.status(r)=='Stopped':self.session.start(r)
        return 'Stopped workers restarted from the session snapshot.'

    def groups(self):
        self.draw_live(self.groupPlot,measure('groups'))
        self.groupPlot.show()
        return 'Shutdown measured on isolated process groups.'

    def make_experiments(self):
        pass  # Plots now live inside each module.

if __name__=='__main__':
    app=QApplication(sys.argv)
    app.setStyle('Fusion')
    app.setStyleSheet(GLASS)
    w=Live()
    w.show()
    for sig in (signal.SIGINT,signal.SIGTERM):signal.signal(sig,lambda *_:QTimer.singleShot(0,w.close))
    sys.exit(app.exec_())
