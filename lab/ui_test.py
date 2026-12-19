"""Drive the actual Qt buttons, including expected failures. No display required."""
import os
os.environ.setdefault('QT_QPA_PLATFORM','offscreen')
from dashboard import *
app=QApplication([]);app.setStyle('Fusion');app.setStyleSheet(STYLE)
w=Lab();w.resize(1010,690);w.show();app.processEvents()
def tab(n):
    w.tabs.setCurrentIndex(n);app.processEvents()
def click(name):
    b=next(x for x in w.findChildren(QPushButton) if x.text()==name and x.isVisible())
    assert b.isEnabled(),name
    b.click();app.processEvents()
def shot(name):
    if os.getenv('B12_SHOTS'):w.grab().save(str(Path(os.environ['B12_SHOTS'])/(name+'.png')))
try:
    shot('Library')
    w.id.setText('T-12');w.title.setText('Systems');w.author.setText('Test')
    click('Add');assert 'T-12' in w.session.books
    click('Add');assert 'duplicate' in w.message.text()
    w.title.setText('Concurrency');click('Update')
    click('Race two borrowers');assert w.who.text() in ('Alice','Bilal')
    click('Delete');assert 'active loan' in w.message.text()
    click('Return');click('Borrow');click('Return')
    tab(1);w.query.setText('Concurrency');click('Search');assert w.found.rowCount()==1
    w.query.setText('T-12');click('Exact ID lookup');assert w.found.item(0,1).text()=='Concurrency'
    click('Send SIGALRM')
    tab(2);click('Inspect Linux /proc');click('Check loans • SIGUSR1');click('Test 8 threads');shot('Processes')
    for r in ROLES:
        for action in ('Pause','Resume','Stop','Start'):
            w.controls[r][1][action].click();app.processEvents()
        assert w.session.status(r)=='Running'
    tab(0);click('Delete');assert 'T-12' not in w.session.books
    tab(3);click('Run all tests');assert all(w.report[k][0]=='PASS' for k in CASES)
    shot('Tests')
    tab(4);click('Run all four')
    for i,k in enumerate(RUNS):
        w.choice.setCurrentIndex(i);app.processEvents();assert w.chart.points==w.results[k]
        if k=='cache':shot('Algorithms')
    if not shutil.which('qemu-system-riscv64'):
        tab(5);click('Build & test xv6')
        end=time.monotonic()+5
        while not w.boot.isEnabled() and time.monotonic()<end:app.processEvents();time.sleep(.01)
        assert 'Incomplete' in w.kernel_status.text(),w.kernel_status.text()
    print('PASS  Qt actions, records, race, signals, process controls, 11 scenarios and four charts')
finally:
    w.close();app.processEvents()
    assert not w.session.path.exists()
