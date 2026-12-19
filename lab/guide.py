"""Beginner workspace. The original full console remains available on demand."""
import sys,signal,subprocess
from pathlib import Path
from PyQt5.QtCore import Qt,QTimer
from PyQt5.QtWidgets import (QApplication,QWidget,QLabel,QPushButton,QFrame,QVBoxLayout,
    QHBoxLayout,QGridLayout,QComboBox,QSizePolicy,QScrollArea,QDialog,QPlainTextEdit)
from lessons import PAGES,TITLE,INTRO,BOOK,Practice,load_traces,ALG,comparison,TESTS
from checks import CASES,check
from runtime import ROOT
from experiments import measure,RUNS

STYLE="""
QWidget {font:14px "DejaVu Sans";color:#18334b;background:#f2f5f8}
QLabel {background:transparent}
QFrame#rail {background:#122e43}
QFrame#panel {background:white;border:1px solid #dbe3ea;border-radius:12px}
QLabel#brand {font-weight:700;font-size:20px;color:white}
QLabel#railcap {color:#86cabc;font-size:12px;font-weight:700}
QLabel#sub {color:#50677b}
QLabel#headline {font-size:25px;font-weight:700}
QLabel#cap {font-size:12px;color:#087663;font-weight:700;letter-spacing:1px}
QLabel#answer {font-size:16px;font-weight:700;color:#126253}
QLabel#failed {color:#a83523;font-weight:700}
QLabel#cell,QLabel#th {background:#f0f5f8;padding:7px;font-size:13px}
QLabel#th {background:#e0eaf1;font-weight:700}
QLabel#last {background:#dff4ed;padding:7px;font-size:13px;font-weight:600;color:#075f50}
QPushButton,QComboBox {background:white;border:1px solid #cddae1;border-radius:7px;padding:10px 13px;font-weight:600}
QPushButton:hover {background:#e4f6f0}
QPushButton#go {background:#087563;border:none;padding:13px 22px;color:white}
QPushButton#go:hover {background:#056252}
QPushButton#nav {background:transparent;border:0;color:#ccdae4;text-align:left;padding:13px 11px}
QPushButton#nav:checked {background:#23546a;color:white}
QPushButton#nav:hover {background:#1e455b}
QPushButton#link {background:none;border:none;padding:5px;color:#126b70}
QPushButton:disabled {background:#e6edf1;color:#8198a4}
QComboBox QAbstractItemView {background:white;selection-background-color:#157565;selection-color:white}
QScrollArea {border:0}
QPlainTextEdit {font:13px monospace;background:white;padding:10px}
"""
def text(s='',kind='sub'):
    w=QLabel(s);w.setTextFormat(Qt.PlainText);w.setObjectName(kind)
    w.setWordWrap(True);w.setSizePolicy(QSizePolicy.Expanding,QSizePolicy.Preferred)
    return w

def button(s,fn,kind=''):
    w=QPushButton(s);w.setObjectName(kind);w.clicked.connect(lambda checked=False:fn());return w

def line(*items):
    l=QHBoxLayout()
    for w in items:
        if w is None:l.addStretch()
        else:l.addWidget(w)
    return l

class Guide(QWidget):
    def __init__(self):
        super().__init__()
        self.resize(1080,745);self.setMinimumSize(790,550)
        self.setWindowTitle('B12   •   Library practice')
        self.practice=Practice();self.history=[];self.pages=[0]*5
        self.traces=load_traces();self.outcomes={};self.advanced=None
        root=QHBoxLayout(self);root.setContentsMargins(0,0,0,0);root.setSpacing(0)
        rail=QFrame();rail.setObjectName('rail');rail.setFixedWidth(206);root.addWidget(rail)
        nav=QVBoxLayout(rail);nav.setContentsMargins(14,27,14,20);nav.setSpacing(6)
        nav.addWidget(text('B12    /    OS LAB','railcap'));nav.addWidget(text('Library lab','brand'));nav.addSpacing(26)
        self.nav=[]
        for i,name in enumerate(PAGES):
            if i in (0,1,4):
                nav.addSpacing(10);nav.addWidget(text({0:'START HERE',1:'ALGORITHMS',4:'PRACTICE'}[i],'railcap'))
            b=button(f'{i+1}    {name}',lambda i=i:self.open(i),'nav');b.setCheckable(True)
            self.nav.append(b);nav.addWidget(b)
        nav.addWidget(button('Word guide',self.words,'nav'))
        nav.addStretch();nav.addWidget(text('MANUAL CONTROLS','railcap'))
        nav.addWidget(button('Open full lab',self.full))
        nav.addWidget(text('Fresh session • includes xv6 and graphs','railcap'))
        body=QVBoxLayout();body.setContentsMargins(24,22,24,18);body.setSpacing(10);root.addLayout(body,1)
        self.header=text('','headline');self.subtitle=text();self.progress=text('','cap')
        body.addLayout(line(self.progress,button('Start over',self.restart,'link')))
        body.addWidget(self.header);body.addWidget(self.subtitle)
        self.choose=QComboBox();self.choose.addItems([t[0] for t in TESTS])
        self.choose.currentIndexChanged.connect(self.display);body.addWidget(self.choose)
        self.scroll=QScrollArea();self.scroll.setWidgetResizable(True);body.addWidget(self.scroll,1)
        self.hint=text('','');body.addWidget(self.hint)
        self.go=button('',self.advance,'go');self.detail=button('Show proof',self.proof,'link')
        self.more=button('Run full experiment',self.benchmark)
        self.next=button('Next lesson  →',self.forward)
        body.addLayout(line(self.detail,None,self.more,self.go,self.next))
        self.open(0)
    def words(self):
        self.dialog('Words you will hear in the demo', """Process — A running program. Our catalogue, loan desk and search each have a separate one.

Thread — A helper working inside a process. Two helpers can try to borrow one book at the same time.

Mutex — One key to a shared record. A second helper waits for the key before checking the same record.

Semaphore — A limited set of passes. Our test has two passes for eight waiting helpers.

Pipe — A path for messages. The window sends a request to a worker and reads its reply.

Named pipe (FIFO) — A message path with a name. cat2search carries book changes from Catalogue to Search.

Signal — A short notification. SIGUSR1 asks the loan desk to check loans. SIGALRM asks Search to rebuild its list.

PID — The number Linux gives a process. PGID is the number for a group that can be paused or stopped together.

Zombie — A finished child process whose parent has not collected its exit result yet. waitpid collects it.

Cache — A small store of recent results. A hit finds the result inside it. A miss means looking elsewhere.

FIFO in the cache — A rule that removes the oldest arrival first. This is a different use of FIFO from a named pipe.

Fragmentation — Free memory split into pieces. A record can be too large for any one piece even when there is enough space in total.

xv6 — A small teaching operating system. Its kernel runs inside QEMU, separately from the desktop app. A system call asks the kernel to do something.""")
    def full(self):
        if not self.advanced or self.advanced.poll() is not None:
            self.advanced=subprocess.Popen([sys.executable,ROOT/'lab/dashboard.py'],cwd=ROOT)
        else:self.hint.setText('The full lab is already open. Use Alt+Tab to switch windows.')
    def open(self,i):
        self.current=i
        for j,b in enumerate(self.nav):b.setChecked(i==j)
        self.header.setText(TITLE[i]);self.subtitle.setText(INTRO[i]);self.choose.setVisible(i==4)
        self.display()
    def restart(self):
        if self.current==0:
            self.practice.session.close();self.practice=Practice();self.history=[]
        elif self.current==4:self.outcomes.clear();self.choose.setCurrentIndex(0)
        self.pages[self.current]=0;self.display()
    def forward(self):
        if self.current==4:
            i=self.choose.currentIndex()
            if i+1<len(TESTS):self.choose.setCurrentIndex(i+1)
            else:self.open(0)
        else:self.open(self.current+1)
    def card(self):
        block=QFrame();block.setObjectName('panel');v=QVBoxLayout(block)
        v.setContentsMargins(18,16,18,16);v.setSpacing(10);self.layoutBox.addWidget(block)
        return v
    def grid(self,box,headers,rows):
        g=QGridLayout();g.setSpacing(2)
        for i,row in enumerate([headers]+rows):
            for j,x in enumerate(row):
                w=text(str(x),'th' if i==0 else 'last' if i==len(rows) else 'cell')
                g.addWidget(w,i,j)
                g.setColumnStretch(j,1 if j==0 else 3 if len(headers)==3 or j==3 else 2)
        box.addLayout(g)
    def explain(self,title,body,failed=False):
        c=self.card();c.addWidget(text(title,'failed' if failed else 'answer'))
        c.addWidget(text(body,''))
    def display(self,*args):
        i=self.current;n=self.pages[i]
        area=QWidget();self.layoutBox=QVBoxLayout(area)
        self.layoutBox.setContentsMargins(0,2,4,2);self.layoutBox.setSpacing(10)
        self.details='';self.more.setVisible(i in (1,2,3) or (i==4 and self.choose.currentIndex()==7))
        self.more.setText('Time group shutdown' if i==4 else 'Run full experiment');self.next.setText('Next lesson  →')
        self.next.setVisible(False);self.go.show()
        if i==0:
            length=len(BOOK);card=self.card()
            card.addWidget(text('PRACTICE BOOK    /    B-01','cap'))
            if not n:
                self.grid(card,['Stage','Books','ID','Title','Loan'],[['Now',*self.practice.state()]])
                card.addWidget(text('Ready to add    •    B-01     /     Networks     /     A. Khan',''))
                self.explain('Which algorithm does Add use?',
                'The program looks through book IDs one by one. This is linear search. Add, Update and Delete all use it. The memory lesson compares two ways of placing records in a simulation.')
            else:
                before,after,msg,events=self.history[-1]
                self.grid(card,['Stage','Books','ID','Title','Loan'],[['Before',*before],['After',*after]])
                self.explain('Passed   •   '+msg,BOOK[n-1][2])
                self.details=BOOK[n-1][3]+'\n\n'+'\n'.join(events)
            if n<length:
                self.go.setText(BOOK[n][0]);self.hint.setText('Next   •   '+BOOK[n][1])
            else:self.hint.setText('You finished the book’s journey. Next, see what First-fit and Best-fit actually do.')
        elif i<4:
            key=list(ALG)[i-1];rules,inputs,buttons,questions,source=ALG[key]
            length=len(buttons);trace=self.traces[key];c=self.card()
            c.addWidget(text(rules,''))
            if n:
                headers,rows,note,why=comparison(key,trace,n)
                self.grid(c,headers,rows);c.addWidget(text(note))
                self.explain('How to read the result',why)
                self.details=source+'\n\n'+inputs+'\n\n'+'\n'.join('   |   '.join(row) for row in [headers]+rows)
            else:
                c.addWidget(text(inputs))
                if i==1:self.grid(c,['Block','A','B','C'],[['Free','10 units','6 units','4 units']])
                if i==2:self.grid(c,['Job','Arrival','Duration','Priority'],[['A','0','4','1'],['B','1','5','2'],['C','2','1','9']])
                if i==3:self.grid(c,['Search','1','2','3','4','5'],[['Word','A','B','A','C','A']])
                self.explain('What will you measure?',[
                    'Count how many records fit. The full experiment also measures how scattered the free space is.',
                    'Find each job’s waiting time by subtracting arrival time from start time. A smaller average means less waiting.',
                    'Count how often a search is found in the cache. Divide hits by total searches. A larger percentage means fewer repeated lookups.'][i-1])
            if n<length:self.go.setText(buttons[n]);self.hint.setText(questions[n])
            else:self.hint.setText('Example complete. Run the larger experiment for the proposal, or continue to the next lesson.')
        else:
            j=self.choose.currentIndex();name=list(CASES)[j];_,task,expected,reason=TESTS[j]
            c=self.card();c.addWidget(text('WHAT THE TEST DOES','cap'));c.addWidget(text(task,''))
            c.addWidget(text('WHAT TO LOOK FOR','cap'));c.addWidget(text(expected,''))
            if j in self.outcomes:
                success,result,self.details=self.outcomes[j]
                self.explain(('Passed   •   ' if success else 'Check failed   •   ')+result,reason if success else 'Open the proof to inspect the last event, then retry.',not success)
                self.next.setText('Next check  →' if j+1<len(TESTS) else 'Back to books');self.next.show()
            else:self.explain('Why this matters',reason)
            self.go.setText('Run this check' if j not in self.outcomes else 'Run again')
            self.hint.setText('Your practice book stays safe. A blocked action can be the correct outcome.')
            self.progress.setText(f'CHECK {j+1} OF {len(TESTS)}    /    {sum(x[0] for x in self.outcomes.values())} PASSED')
        if i<4:
            self.progress.setText(f'LESSON {i+1} OF 5    /    {n} OF {length} STEPS DONE')
            self.more.setVisible(i in (1,2,3) and n==length)
            self.next.setVisible(n==length);self.go.setVisible(n<length)
        self.detail.setVisible(bool(self.details))
        self.layoutBox.addStretch();self.scroll.setWidget(area)
        self.scroll.verticalScrollBar().setValue(0)
    def advance(self):
        i=self.current
        try:
            if i==0:self.history.append(self.practice.act())
            if i==4:
                j=self.choose.currentIndex();log=[]
                try:answer=check(list(CASES)[j],log.append);ok=True
                except Exception as e:answer=str(e);ok=False
                self.outcomes[j]=(ok,answer,'\n'.join(log))
            else:self.pages[i]+=1
            self.display()
        except Exception as e:
            self.hint.setText('Step failed. Click Start over to retry. '+str(e))
    def dialog(self,title,info):
        d=QDialog(self);d.setWindowTitle(title);d.resize(720,480)
        l=QVBoxLayout(d);l.addWidget(text(title,'headline'))
        out=QPlainTextEdit();out.setReadOnly(True);out.setPlainText(info);l.addWidget(out)
        l.addWidget(button('Done',d.accept,'go'));d.exec_()
    def proof(self):self.dialog('Evidence for this step',self.details)
    def benchmark(self):
        if self.current==4:
            rows=measure('groups')
            self.dialog('How long does a group take to stop?',
                'The experiment starts separate groups of test workers. It measures the time from sending stop signals to collecting every exit result. Your three library workers stay open.\n\n'+
                'Workers       Milliseconds\n'+''.join(f'{n:>7}       {t:.3f}\n' for n,t in rows)+
                '\nOne millisecond is a thousandth of a second. A smaller time means faster cleanup. Repeat to see how the Linux scheduler changes the times.')
            return
        key=list(ALG)[self.current-1]
        name,x,y,labels,scale,path=RUNS[key]
        try:
            rows=measure(key)
            a,b=[sum(r[m] for r in rows)/len(rows) for m in (1,2)]
            best=(min if key!='cache' else max)(a,b)
            verdict='The averages are tied.' if abs(a-b)<1e-8 else labels[0 if a==best else 1]+' has the better average for these inputs.'
            self.dialog(name,'This is the full C++ experiment with a larger workload.\n\n'+
                {'memory':'Lower fragmentation means more free space is together in one block. Check the CSV for allocated counts too.',
                 'schedule':'Lower average waiting time is better. A priority rule can still make some people wait longer.',
                 'cache':'A higher percentage means more hits. Both rules see the same 16 searches at every cache size.'}[key]+
                 '\n\n'+y+'\n'+f'{x:<15}{labels[0]:>14}{labels[1]:>14}\n'+
                 ''.join(f'{r[0]:<15}{r[1]:>14.3f}{r[2]:>14.3f}\n' for r in rows)+
                 f'{"Row mean":<15}{a:>14.3f}{b:>14.3f}\n\n'+verdict+'\n\nSaved in '+path)
        except Exception as e:self.hint.setText('Experiment failed. '+str(e))
    def closeEvent(self,event):
        self.practice.session.close();event.accept()

def main():
    app=QApplication(sys.argv);app.setStyle('Fusion');app.setStyleSheet(STYLE)
    w=Guide();w.show()
    pulse=QTimer(w);pulse.timeout.connect(lambda:None);pulse.start(200)
    for sig in (signal.SIGINT,signal.SIGTERM):signal.signal(sig,lambda *_:QTimer.singleShot(0,w.close))
    return app.exec_()

if __name__=='__main__':sys.exit(main())
