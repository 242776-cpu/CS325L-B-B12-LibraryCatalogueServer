"""Exercise the actual default Qt walkthrough and its evidence dialogs."""
import os
os.environ.setdefault('QT_QPA_PLATFORM','offscreen')
from guide import *
app=QApplication([]);app.setStyle('Fusion');app.setStyleSheet(STYLE)
w=Guide();w.resize(990,680);w.show()
def shot(name):
    app.processEvents()
    if os.getenv('B12_GUIDE_SHOTS'):
        w.grab().save(str(Path(os.environ['B12_GUIDE_SHOTS'])/(name+'.png')))
def inspect(fn):
    read=[]
    def close():
        d=app.activeModalWidget()
        if d:
            read.append(d.findChild(QPlainTextEdit).toPlainText())
            d.accept()
    QTimer.singleShot(30,close);fn();assert read and read[0];return read[0]
try:
    shot('start')
    assert 'Semaphore' in inspect(w.words)
    for k in range(8):
        w.go.click();app.processEvents()
        assert w.practice.step==k+1 and w.pages[0]==k+1,w.hint.text()
        assert w.details and w.detail.isVisible()
        if k==4:shot('borrow')
    assert not w.practice.session.books
    assert 'SIGUSR1' in inspect(w.detail.click)
    assert w.traces['memory']['Best-fit'][0][1]=='Block B'
    assert w.traces['memory']['First-fit'][1][1]=='No fit'
    assert [int(row[-1]) for row in w.traces['schedule']['Priority']]==[0,2,4]
    assert [t[-1][-1] for t in w.traces['cache'].values()]==['2','1']
    for i,(kind,config) in enumerate(ALG.items(),1):
        w.next.click();assert w.current==i
        for k in range(len(config[2])):
            w.go.click();app.processEvents()
            assert w.pages[i]==k+1,w.hint.text()
            if kind=='memory' and k==1:shot('memory')
        assert w.more.isVisible()
        assert 'Row mean' in inspect(w.more.click)
        if kind=='cache':shot('cache')
    w.next.click()
    assert w.current==4
    for j in range(len(TESTS)):
        assert w.choose.currentIndex()==j
        w.go.click();app.processEvents()
        assert w.outcomes[j][0],w.outcomes[j]
        if j==7:assert 'Milliseconds' in inspect(w.more.click)
        w.next.click()
    assert w.current==0
    w.restart();w.go.click();assert w.practice.step==1
    print('PASS  Beginner GUI, 8 book actions, 11 algorithm steps, 4 measured runs, 11 OS checks, proof, glossary and restart')
finally:
    w.close();app.processEvents()
    assert not w.practice.session.path.exists()
