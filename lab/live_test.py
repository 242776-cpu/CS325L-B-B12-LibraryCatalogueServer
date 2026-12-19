import os
os.environ.setdefault('QT_QPA_PLATFORM','offscreen')
from live import *
app=QApplication([])
app.setStyle('Fusion')
app.setStyleSheet(STYLE)
w=Live()
w.resize(1120,780)
w.show()
def tab(i):
    w.tabs.setCurrentIndex(i)
    app.processEvents()
def click(text):
    button=next(b for b in w.findChildren(QPushButton) if b.text()==text and b.isVisible())
    button.click()
    app.processEvents()
def shot(name):
    if os.environ.get('B12_SHOTS'):
        w.grab().save(str(Path(os.environ['B12_SHOTS'])/(name+'.png')))
try:
    tab(0)
    w.fit.setCurrentIndex(1)
    w.id.setText('A1')
    w.title.setText('Memory')
    w.author.setText('Test')
    click('Add')
    assert w.session.books['A1'][0]=='Memory'
    shot('Catalogue')
    w.fit.setCurrentIndex(0)
    click('Add')
    assert len(w.session.books)==5 and 'duplicate' in w.message.text()
    assert w.store.pools[0].entries!=w.store.pools[1].entries
    click('Open in Borrow')
    w.count.setValue(3)
    for v,name in zip(w.inputs,['Sara','Umar','Zain']):v[0].setText(name)
    for i,winner in enumerate(['Sara','Umar',None]):
        w.mode.setCurrentIndex(i)
        click('Run requests')
        assert len(w.session.loans)==1 and w.session.loans['A1'] in ((winner,) if winner else ('Sara','Umar','Zain')),w.message.text()
        if i==1:shot('Borrow')
        if i==2:assert w.orders.text().count('TID')==3
        click('Return')
        assert not w.session.loans,w.message.text()
    tab(2)
    w.capacity.setValue(2)
    for query in ['Memory','Networks','Memory','Weiss','Memory']:
        w.query.setText(query)
        click('Search')
    a,b=w.caches.pairs[1]
    assert (a.hits,b.hits)==(2,1)
    shot('Search')
    w.policy.setCurrentIndex(1)
    click('Search')
    assert 'HIT' in w.message.text()
    tab(0)
    w.title.setText('Edited')
    click('Update')
    tab(2)
    click('Search')
    assert w.found.rowCount()==0 and 'MISS' in w.message.text()
    tab(3)
    w.limit.setValue(1)
    click('Test limits')
    assert 'peak 1.' in w.message.text(),w.message.text()
    click('Stop all groups')
    assert not w.session.procs
    click('Restart stopped')
    assert all(w.session.status(k)=='Running' for k in ROLES)
    click('Measure group shutdown')
    assert len(w.groupPlot.points)==5,w.message.text()
    shot('Processes')
    tab(0)
    click('Delete')
    assert 'A1' not in w.session.books and 'A1' not in w.store.pools[0].entries
    for widgets,fields in zip(w.pair_inputs,[('A','Alpha','X'),('B','Beta','Y')]):
        for widget,value in zip(widgets,fields):widget.setText(value)
    click('Add both')
    assert 'A' in w.session.books and 'B' in w.session.books
    w.pair_inputs[1][0].setText('A')
    click('Update both')
    assert 'conflict' in w.pair_result.text()
    assert w.session.run('LOOK','A')[1]==w.session.books['A'][0]
    assert len(w.session.books)==6
    tab(4)
    click('Run all tests')
    assert all(w.report[k][0]=='PASS' for k in CASES)
    print('PASS integrated Qt: placement, duplicate, queue, priority, 3-way race, return, cache hit and invalidation, permits, groups, recovery, delete and scenarios')
finally:
    w.close()
    app.processEvents()
    assert not w.session.path.exists()
