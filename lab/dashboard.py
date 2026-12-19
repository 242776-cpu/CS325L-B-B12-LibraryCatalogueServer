#!/usr/bin/python3
import sys,datetime,traceback
from PyQt5.QtCore import Qt,QTimer,QPointF,QProcess
from PyQt5.QtGui import QColor,QPainter,QPen
from PyQt5.QtWidgets import (QApplication,QWidget,QLabel,QVBoxLayout,QHBoxLayout,QGridLayout,
    QTableWidget,QHeaderView,QAbstractItemView,QTableWidgetItem,QPushButton,QLineEdit,
    QPlainTextEdit,QTabWidget,QComboBox,QSplitter,QFileDialog,QSizePolicy)
from checks import CASES,check
from runtime import *
from experiments import RUNS,measure,render
STYLE="""
QWidget {font: 13px "DejaVu Sans";color:#193347;background:#f4f7fa}
QLabel {background:transparent}
QLabel#title {font-size:23px;font-weight:700;color:#123047}
QLabel#eyebrow {font-weight:700;color:#087968;letter-spacing:1px}
QLabel#hint {color:#52697c}
QPushButton {background:white;border:1px solid #cad6de;border-radius:6px;padding:8px 12px;font-weight:600}
QPushButton:hover {background:#e1f1f0;border-color:#299888}
QPushButton#primary{background:#087968;color:white;border-color:#087968}
QPushButton#primary:hover{background:#07594e}
QPushButton#danger{color:#ad3543}
QPushButton:disabled{color:#90a2ae;background:#eef1f5;border-color:#e1e6ea}
QLineEdit,QComboBox{background:white;border:1px solid #c5d4df;border-radius:6px;padding:8px}
QLineEdit:focus{border:1px solid #078171}
QTabWidget::pane{border:1px solid #dae4eb;background:white}
QTabBar::tab{padding:12px 19px;background:#e6edf2;color:#466074;font-weight:400}
QTabBar::tab:selected{color:#087968;background:white;border-top:3px solid #087968}
QTableWidget{background:white;alternate-background-color:#f2f7fa;border:1px solid #dce6ec;selection-background-color:#d0eee9;selection-color:#154842}
QHeaderView::section{background:#e9f0f5;border:none;color:#405971;font-weight:600;padding:8px}
QPlainTextEdit{background:#102939;color:#c7efe6;font:12px monospace;border:none;border-radius:6px;padding:6px}
QSplitter::handle {background:#dce6ec;height:5px}
"""
def label(text,kind='hint'):
    w=QLabel(text);w.setObjectName(kind);w.setTextFormat(Qt.PlainText);w.setWordWrap(kind=='hint');return w

def row(*items):
    lay=QHBoxLayout()
    for w in items:
        if w is None:lay.addStretch()
        else:lay.addWidget(w)
    return lay

def table(headers):
    w=QTableWidget(0,len(headers));w.setHorizontalHeaderLabels(headers)
    w.horizontalHeader().setSectionResizeMode(QHeaderView.Stretch)
    w.verticalHeader().hide();w.verticalHeader().setDefaultSectionSize(32)
    w.setEditTriggers(QAbstractItemView.NoEditTriggers)
    w.setSelectionBehavior(QAbstractItemView.SelectRows)
    w.setSelectionMode(QAbstractItemView.SingleSelection)
    w.setShowGrid(False);w.setAlternatingRowColors(True)
    return w

def populate(w,rows):
    w.setRowCount(len(rows))
    for i,values in enumerate(rows):
        for j,x in enumerate(values):
            cell=QTableWidgetItem(str(x));cell.setToolTip(str(x))
            if x in ('PASS','Available','Running'):cell.setForeground(QColor('#2f9e83'))
            if x in ('FAIL','Stopped','Exited'):cell.setForeground(QColor('#d2475c'))
            w.setItem(i,j,cell)

def edit(hint):
    w=QLineEdit();w.setPlaceholderText(hint);w.setMaxLength(180);return w

class Chart(QWidget):
    def __init__(self):
        super().__init__();self.points=[];self.setMinimumSize(360,205)
    def paintEvent(self,event):
        p=QPainter(self);p.setRenderHint(QPainter.Antialiasing)
        from theme import paint_glass_card
        paint_glass_card(p,self.rect().adjusted(1,1,-2,-2));p.setPen(QColor('#6d7a96'))
        if not self.points:
            p.drawText(self.rect(),Qt.AlignCenter,'Run a comparison to plot its measurements');return
        p.setRenderHint(QPainter.Antialiasing)
        points=self.points
        _,x,y,labels,*_=RUNS[self.key]
        high=max(.001,max(max(a[1:]) for a in points))*1.1
        w,h=self.width()-92,self.height()-102
        p.drawText(15,21,y)
        for i in range(5):
            yy=44+h-i*h/4
            p.setPen(QColor(150,165,205,90));p.drawLine(60,int(yy),60+w,int(yy))
            p.setPen(QColor('#6d7a96'));p.drawText(5,int(yy)+4,f'{high*i/4:.3g}')
        for j,name in enumerate(labels):
            color=QColor(['#5b6cff','#e0709a'][j])
            p.setPen(color);p.drawText(self.width()-230+j*116,21,'● '+name)
            last=None
            for a in points:
                xx=60+w*(a[0]-points[0][0])/max(1,points[-1][0]-points[0][0])
                q=QPointF(xx,44+h-h*a[j+1]/high)
                if j==0 and (len(points)<15 or a[0]%10==0):
                    p.setPen(QColor('#6d7a96'));p.drawText(int(xx)-6,64+h,str(a[0]))
                p.setPen(QPen(color,2,Qt.DashLine if j else Qt.SolidLine))
                if last is not None:p.drawLine(last,q)
                p.setBrush(color);p.drawEllipse(q,3,3);last=q
        p.setPen(QColor('#6d7a96'));p.drawText(self.width()//2-35,self.height()-9,x)

class Lab(QWidget):
    def __init__(self):
        super().__init__()
        self.setWindowTitle('B12  /  Library Catalogue Server')
        self.resize(1180,790);self.setMinimumSize(950,610)
        self.logbox=QPlainTextEdit();self.logbox.setReadOnly(True);self.logbox.setMaximumBlockCount(3000)
        self.session=Session(self.log);self.session.seed()
        self.tabs=QTabWidget();self.message=label('');self.stats=label('','eyebrow')
        self.report={};self.results={};self.kernel=None;self.ending=False
        self.make_library();self.make_search();self.make_processes()
        self.make_cases();self.make_experiments();self.make_kernel()
        outer=QVBoxLayout(self);outer.setContentsMargins(20,14,20,14);outer.setSpacing(9)
        outer.addLayout(row(label('Library Catalogue Server','title'),None,self.stats))
        split=QSplitter(Qt.Vertical);split.setChildrenCollapsible(False);split.addWidget(self.tabs)
        box=QWidget();layout=QVBoxLayout(box);layout.setContentsMargins(0,6,0,0)
        layout.addLayout(row(label('LIVE OS EVENTS','eyebrow'),None,self.button('Save log',self.save_log),self.button('Clear',self.logbox.clear)))
        layout.addWidget(self.logbox);split.addWidget(box);split.setSizes([510,156])
        outer.addWidget(split);outer.addWidget(self.message)
        self.timer=QTimer(self);self.timer.timeout.connect(self.tick);self.timer.start(500)
        self.refresh();self.feedback('Start with Tests & conflicts → Run all tests. Select a book to try a manual operation.')
    def log(self,line):
        self.logbox.appendPlainText(datetime.datetime.now().strftime('%H:%M:%S')+'   '+line)
    def feedback(self,msg,bad=False):
        self.message.setStyleSheet('padding:9px 14px;border:1px solid rgba(255,255,255,.9);border-radius:12px;color:'+('#b3364b;background:rgba(255,226,231,.75)' if bad else '#3a45c2;background:rgba(228,232,255,.75)'))
        self.message.setText(msg)
    def execute(self,fn):
        try:
            result=fn()
            if isinstance(result,str):self.feedback(result)
        except Exception as e:
            self.feedback(str(e),True);self.log('Rejected / error  '+str(e))
            if not isinstance(e,(Rejected,OSError,ValueError)):traceback.print_exc()
        finally:self.refresh()
    def button(self,text,fn,kind=''):
        b=QPushButton(text);b.setObjectName(kind);b.clicked.connect(lambda _=False:self.execute(fn));return b
    def page(self,name,hint):
        box=QWidget()
        lay=QVBoxLayout(box);lay.setSpacing(10);lay.setContentsMargins(14,14,14,14)
        lay.addWidget(label(hint));self.tabs.addTab(box,name.replace('&','&&'));return lay
    def make_library(self):
        l=self.page('Library','Select a row to edit it or manage its loan. Change the ID to add a new book. Records stay in this session.')
        self.id=edit('Book ID');self.title=edit('Title');self.author=edit('Author')
        self.id.setMaximumWidth(150)
        l.addLayout(row(self.id,self.title,self.author,self.button('Add',lambda:self.change('ADD'),'primary'),
                        self.button('Update',lambda:self.change('UPDATE')),self.button('Delete',lambda:self.change('DELETE'),'danger')))
        self.library=table(['Book ID','Title','Author','Status','Borrower'])
        self.library.cellClicked.connect(self.pick);l.addWidget(self.library,1)
        self.who=edit('Borrower ID');self.who.setText('Student-01')
        l.addLayout(row(label('CIRCULATION','eyebrow'),self.who,self.button('Borrow',lambda:self.change('BORROW'),'primary'),
            self.button('Return',lambda:self.change('RETURN')),self.button('Race two borrowers',lambda:self.change('RACE')),
            self.button('Load samples',self.seed)))
        l.addWidget(label('Race starts two simultaneous requests for the selected book. Return it with the winning name before repeating.'))
    def seed(self):
        self.session.seed();return 'Missing sample records restored.'
    def pick(self,i,j=0):
        for k,w in enumerate([self.id,self.title,self.author]):w.setText(self.library.item(i,k).text())
        if self.library.item(i,4).text()!='—':self.who.setText(self.library.item(i,4).text())
    def change(self,op):
        key=self.id.text().strip()
        values=[key]
        if op in ('ADD','UPDATE'):values.extend([self.title.text(),self.author.text()])
        if op in ('BORROW','RETURN'):values.append(self.who.text())
        winner=self.session.run(op,*values)
        self.found.setRowCount(0)
        if op=='RACE':
            self.who.setText(winner);return f'{winner} won the loan. The mutex prevented a second loan.'
        return f'{op} confirmed for {key}. See the event log for worker and FIFO acknowledgements.'
    def make_search(self):
        l=self.page('Search','Search by substring, or use an exact ID to ask Catalogue through search2cat. Signal refresh rebuilds the index on a detached thread.')
        self.query=edit('Try Tanenbaum, OS-001 or Networks');self.field=QComboBox();self.field.addItems(['Any','Title','Author','ID'])
        self.query.returnPressed.connect(lambda:self.execute(self.search))
        l.addLayout(row(self.query,self.field,self.button('Search',self.search,'primary'),
            self.button('Exact ID lookup',lambda:self.search(True)),self.button('Send SIGALRM',self.signal_refresh)))
        self.found=table(['ID','Title','Author','Availability']);l.addWidget(self.found)
    def signal_refresh(self):
        self.session.run('REFRESH');return 'SIGALRM acknowledged. Index rebuilt.'
    def search(self,exact=False):
        self.found.setRowCount(0)
        if exact:
            key,title,author,a=self.session.run('LOOK',self.query.text())
            data=[[key,title,author,'Available' if a=='1' else 'On loan']]
        else:
            ids=self.session.run('SEARCH',self.query.text(),self.field.currentText())
            data=[[k,*self.session.books[k],'On loan' if k in self.session.loans else 'Available'] for k in ids]
        populate(self.found,data);return str(len(data))+' matching books'
    def make_processes(self):
        l=self.page('Processes & IPC','Each module owns a Linux process group. Pause or stop a module, try a write, then resume or start it to restore service.')
        grid=QGridLayout();self.controls={}
        for i,r in enumerate(ROLES):
            info=label('');grid.addWidget(label(ROLES[r],'eyebrow'),i,0);grid.addWidget(info,i,1)
            buttons={}
            for j,act in enumerate(['Start','Pause','Resume','Stop','Kill']):
                b=self.button(act,lambda r=r,a=act:self.action(r,a),'danger' if act=='Kill' else '')
                grid.addWidget(b,i,2+j);buttons[act]=b
            self.controls[r]=info,buttons
        grid.setColumnStretch(1,1);l.addLayout(grid)
        l.addLayout(row(self.button('Inspect Linux /proc',self.inspect),self.button('Check loans • SIGUSR1',self.recheck),
                        self.button('Test 8 threads',self.pressure),None))
        self.channels=table(['Named FIFO','Source','Destination','Acknowledgements']);l.addWidget(self.channels)
        path=label('Inspect with ls -l '+str(self.session.path)+'    •    Kill uses SIGKILL and reaps the selected worker.')
        path.setTextInteractionFlags(Qt.TextSelectableByMouse);l.addWidget(path)
    def inspect(self):
        for r,p in self.session.procs.items():
            folder=Path('/proc',str(p.pid))
            info=[v for v in (folder/'status').read_text().splitlines() if v.startswith(('State:','Threads:'))]
            endpoints=[os.readlink(fd) for fd in (folder/'fd').iterdir()]
            self.log(f'{r} actual PGID={os.getpgid(p.pid)}  '+ '  '.join(info+endpoints))
        return 'Linux process states and pipe descriptors recorded in Live OS events.'
    def recheck(self):
        if self.session.status('circ')!='Running':raise Rejected('Start or resume Circulation first')
        self.session.notify('circ',signal.SIGUSR1,'CHECK')
        return 'SIGUSR1 delivered. Check the log for orphan loans.'
    def pressure(self):
        peak=self.session.ask('circ','LOAD')[0]
        self.feedback('8 competing threads. Peak concurrent borrowers = '+peak+' (limit 2).',peak!='2')
    def action(self,r,a):
        self.session.control(r,a);return ROLES[r]+' • '+self.session.status(r)
    def tick(self):
        for r in list(self.session.procs):
            if self.session.status(r)=='Exited':
                self.session.stop(r);self.feedback(ROLES[r]+' exited. Use Start to recover.',True)
        self.status()
    def status(self):
        s=self.session
        for r,(info,buttons) in self.controls.items():
            state=s.status(r);p=s.procs.get(r)
            info.setText(state+(f'    PID / PGID  {p.pid}' if p else ''))
            for a,b in buttons.items():
                b.setEnabled({'Start':p is None,'Pause':state=='Running','Resume':state=='Paused','Stop':bool(p),'Kill':bool(p)}[a])
        n=sum(s.status(r)=='Running' for r in ROLES)
        self.stats.setText(f'B12    /    {len(s.books)} BOOKS     {len(s.loans)} LOANS     {n}/3 RUNNING')
    def refresh(self):
        s=self.session;self.status()
        populate(self.library,[[id,*fields,'On loan' if id in s.loans else 'Available',s.loans.get(id,'—')] for id,fields in s.books.items()])
        populate(self.channels,[[name,ROLES[a],ROLES[b],s.counts[name]] for name,(a,b) in CHANNELS.items()])
    def make_cases(self):
        l=self.page('Tests & conflicts','Tests use isolated workers and sample records. Your open library stays unchanged. Select a case to repeat it.')
        l.addLayout(row(self.button('Run all tests',lambda:self.test(list(CASES)),'primary'),
                         self.button('Run selected',self.selected_test),None,self.button('Save results',self.export)))
        self.cases=table(['Scenario','Result','Observed outcome'])
        for i,width in [(0,200),(1,85)]:
            self.cases.horizontalHeader().setSectionResizeMode(i,QHeaderView.Fixed);self.cases.setColumnWidth(i,width)
        self.show_cases();self.cases.selectRow(0);l.addWidget(self.cases)
    def show_cases(self):
        populate(self.cases,[[k,*self.report.get(k,('Ready','—'))] for k in CASES])
    def selected_test(self):
        i=self.cases.currentRow()
        if i<0:raise Rejected('Select a case first')
        return self.test([list(CASES)[i]])
    def test(self,names):
        passed=0
        for name in names:
            self.log('TEST   '+name)
            try:msg=check(name,self.log);state='PASS';passed+=1
            except Exception as e:state='FAIL';msg=str(e)
            self.report[name]=(state,msg);self.log(state+'  '+msg);self.show_cases();self.cases.repaint()
        self.feedback(f'{passed}/{len(names)} scenarios passed. Results are separate from xv6.',passed!=len(names))
    def make_experiments(self):
        l=self.page('Algorithms','Run the C++ experiments with repeatable inputs. Shutdown times are live measurements using separate benchmark groups.')
        self.choice=QComboBox();self.choice.addItems([v[0] for v in RUNS.values()])
        l.addLayout(row(self.choice,self.button('Run selected',lambda:self.experiment(False),'primary'),self.button('Run all four',lambda:self.experiment(True)),None,self.button('Save results',self.export)))
        self.chart=Chart();self.numbers=table([]);self.numbers.setMaximumWidth(385)
        l.addLayout(row(self.chart,self.numbers),1)
        self.desc=label('');l.addWidget(self.desc)
        self.choice.currentIndexChanged.connect(self.draw);self.draw()
    def experiment(self,all_runs):
        keys=list(RUNS) if all_runs else [list(RUNS)[self.choice.currentIndex()]]
        for k in keys:
            self.results[k]=measure(k);self.log(f'C++  {k}  →  {RUNS[k][-1]}')
        if all_runs:render()
        self.draw();return 'Measurements refreshed. Change the dropdown to view each comparison.'
    def draw(self,*args):
        key=list(RUNS)[self.choice.currentIndex()]
        _,x,y,labels,_,_=RUNS[key]
        self.chart.key=key;self.chart.points=self.results.get(key,[]);self.chart.update()
        self.numbers.setColumnCount(1+len(labels));self.numbers.setHorizontalHeaderLabels([x,*labels])
        populate(self.numbers,[[a[0]]+[f'{x:.3f}' for x in a[1:]] for a in self.chart.points])
        self.desc.setText({'cache':'Same 16 queries for both policies at capacities 1–8. Higher hit ratio is better.',
            'groups':'1, 2, 4, 8 and 16 workers. The timer includes signal delivery and waitpid.',
            'memory':'External fragmentation = 100 × (1 − largest free block / total free space). Lower is better.',
            'schedule':'Mean waiting time from arrival to service start. Priority is non-preemptive. Lower is better.'}[key])
    def make_kernel(self):
        l=self.page('xv6 kernel','Runs the RISC-V kernel in QEMU on one CPU. Requires QEMU 7.2+ and a RISC-V compiler. Linux tests do not count as kernel passes.')
        l.addWidget(label('prtest    Priority range and child updates     •     zcount    Zombie count before and after wait     •     scount    Per-process syscall count'))
        self.boot=self.button('Build & test xv6',self.kernel_start,'primary')
        self.kernel_status=label('Not run');l.addLayout(row(self.boot,self.kernel_status,None))
        self.output=QPlainTextEdit();self.output.setReadOnly(True);l.addWidget(self.output)
    def kernel_start(self):
        self.output.clear();self.boot.setEnabled(False);self.kernel_status.setText('Building and booting…')
        p=self.kernel=QProcess(self);p.setProcessChannelMode(QProcess.MergedChannels)
        p.readyReadStandardOutput.connect(self.kernel_output);p.finished.connect(self.kernel_done)
        p.start('/usr/bin/setsid',[sys.executable,'-u',str(ROOT/'lab/xv6_test.py')])
    def kernel_output(self):
        self.output.appendPlainText(bytes(self.kernel.readAllStandardOutput()).decode(errors='replace').rstrip())
    def kernel_done(self,code,status):
        self.kernel_output();self.boot.setEnabled(True)
        self.kernel_status.setText('PASS • all three programs' if code==0 and status==QProcess.NormalExit else 'Incomplete • see console')
        self.log('xv6  '+self.kernel_status.text())
    def save_log(self):
        path,_=QFileDialog.getSaveFileName(self,'Save log','B12-events.txt')
        if path:Path(path).write_text(self.logbox.toPlainText());return 'Event log saved'
    def export(self):
        path,_=QFileDialog.getSaveFileName(self,'Save measurements','B12-results.txt')
        if not path:return
        with open(path,'w') as f:
            print('B12   ',datetime.datetime.now(),file=f)
            for k in CASES:print(k,*self.report.get(k,('Not run',)),sep=' | ',file=f)
            for k,rows in self.results.items():
                name,x,y,labels,*_=RUNS[k];print('\n',name,y,file=f);print(x,*labels,sep=',',file=f)
                for a in rows:print(*a,sep=',',file=f)
            print('\nxv6',self.kernel_status.text(),self.output.toPlainText(),file=f)
        return 'Results saved'
    def closeEvent(self,e):
        self.timer.stop()
        if self.kernel and self.kernel.state()!=QProcess.NotRunning:
            pid=int(self.kernel.processId())
            if pid>1:
                try:os.killpg(pid,signal.SIGTERM)
                except ProcessLookupError:self.kernel.terminate()
            self.kernel.waitForFinished(1500)
        self.session.close();e.accept()

def main():
    app=QApplication(sys.argv);app.setStyle('Fusion');app.setStyleSheet(STYLE)
    w=Lab();w.show()
    for sig in (signal.SIGINT,signal.SIGTERM):signal.signal(sig,lambda *_:QTimer.singleShot(0,w.close))
    return app.exec_()
if __name__=='__main__':sys.exit(main())
