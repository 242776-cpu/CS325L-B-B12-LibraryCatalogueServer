"""Each practice action has a prediction, a checked outcome and a spoken explanation."""
from collections import defaultdict
from runtime import BIN, Session, Rejected
import subprocess

PAGES = ['Book actions','Memory','Waiting line','Search cache','OS checks']
TITLE = ['Follow one book','Where will the record fit?','Who gets served next?',
         'Which search stays in memory?','Test the operating system']
INTRO = [
    'You control one practice book. The app fills in the details and checks each action.',
    'Two ways to choose a free block. This simulation is separate from the Add button.',
    'Two ways to order borrowing requests. These are simulated times, not seconds on your laptop.',
    'Two ways to remember recent searches. This is a separate experiment from the live search box.',
    'Choose a check and run it. Each one uses its own temporary library.']
# Button, expected result, explanation, relevant source
BOOK = [
('Add book','Expect one copy of B-01, titled Networks.',
 'Add checks for a matching ID. This list began empty, so a helper called a thread added the book. A mutex works like a key that lets only one thread change the list at a time.',
 'Catalogue::addBook • std::find_if, then push_back'),
('Add the same ID again','Expect a rejection. There should still be exactly one book.',
 'The ID check found B-01. Rejecting a duplicate is a successful test because every book must have a unique ID.',
 'lab/worker.cpp • ADD checks Catalogue::findBook'),
('Update title','Expect the same ID with a new title, Computer Networks.',
 'Update finds B-01 and replaces its details. A semaphore gives permission to start the update. A mutex makes sure only one helper changes the record at a time.',
 'ThreadWorkers::updateBook → Catalogue::updateBook'),
('Search for “Computer”','Expect the updated book in the search results.',
 'The catalogue sent the edit to Search through a message channel called a named pipe. Search scans the index for text containing “Computer”. The cache comparison is a separate experiment.',
 'cat2search → SearchIndex::search • substring match'),
('Race Alice and Bilal','Expect one winner. Either student can win, but only one can borrow the copy.',
 'Two threads try to borrow the same book. A mutex keeps the availability check and loan entry together. The second thread sees the first loan and is turned away.',
 'LoanManager::borrowBook • mutex, then circ2cat availability message'),
('Try to delete it','Expect deletion to be blocked while the book is on loan.',
 'The worker checks availability before removing a record. This rule protects the active loan. The list does not change.',
 'lab/worker.cpp • DELETE checks availability'),
('Return the book','Expect the winning student’s loan to end. The book should be available again.',
 'A return thread closes the matching loan. Circulation tells Catalogue that the book is available. A detached thread finishes without needing another thread to join it.',
 'CirculationThreads::returnDetached → LoanManager::returnBook'),
('Delete the book','Expect zero books and zero matching search results.',
 'Delete finds the ID and removes that entry. Search removes it from the index. The SIGUSR1 signal tells Circulation to check for loans whose books are missing.',
 'Catalogue::deleteBook • erase, then cat2search and SIGUSR1')]
def verify(ok,why):
    if not ok: raise ValueError(why)

class Practice:
    def __init__(self):
        self.events=[]
        self.session=Session(self.events.append)
        self.step=0
        self.winner=''
    def state(self):
        s=self.session
        return [str(len(s.books)), 'B-01' if s.books else '—',s.books.get('B-01',('—',))[0],
                s.loans.get('B-01','Available' if s.books else '—')]
    def act(self):
        i=self.step
        s=self.session
        start=len(self.events)
        before=self.state()
        key='B-01'
        if i==0:
            s.run('ADD',key,'Networks','A. Khan')
            verify(s.run('LOOK',key)[1]=='Networks' and len(s.books)==1,'Missing new record')
            result='One new book appeared.'
        elif i in (1,5):
            try:
                if i==1:s.run('ADD',key,'Duplicate','B. Khan')
                else:s.run('DELETE',key)
            except Rejected as error:
                verify(('duplicate ID' if i==1 else 'active loan') in str(error),str(error))
            else:raise ValueError('An unsafe operation was accepted')
            verify(self.state()==before and s.run('LOOK',key)[1]==before[2],'Unexpected change')
            result='Duplicate blocked. One copy remains.' if i==1 else 'Deletion blocked. '+self.winner+' still has the book.'
        elif i==2:
            s.run('UPDATE',key,'Computer Networks','A. Khan')
            verify(s.run('LOOK',key)[1]=='Computer Networks' and len(s.books)==1,'Title mismatch')
            result='Only the title changed. The ID stayed B-01.'
        elif i==3:
            verify(s.run('SEARCH','Computer','Title')==[key],'Search did not find the updated title')
            result='1 match found for “Computer” — B-01, Computer Networks.'
        elif i==4:
            self.winner=s.run('RACE',key)
            verify(self.winner in ('Alice','Bilal') and s.run('LOOK',key)[3]=='0','Loan mismatch')
            other='Alice' if self.winner=='Bilal' else 'Bilal'
            result=f'{self.winner} borrowed B-01. {other} was turned away.'
        elif i==6:
            s.run('RETURN',key,self.winner)
            verify(s.run('LOOK',key)[3]=='1' and not s.loans,'Loan still active')
            result=self.winner+' returned B-01. It is available again.'
        else:
            s.run('DELETE',key)
            verify(not s.books and not s.run('SEARCH',key,'ID'),'Record remained in the index')
            result='Catalogue and search both show zero books.'
        self.step+=1
        return before,self.state(),result,self.events[start:]

def load_traces():
    data=defaultdict(lambda:defaultdict(list))
    for line in subprocess.check_output([BIN/'trace'],text=True,timeout=4).splitlines():
        kind,name,*values=line.split('\t')
        data[kind][name].append(values)
    return data

ALG = {
'memory':('First-fit takes the first block large enough. Best-fit takes the smallest block large enough.',
          'Free blocks A, B, C start at 10, 6, 4 units. Each request must fit in one block.',
          ['Request 5 units','Request 9 units','Request 4 units'],
          ['Which block will each rule choose for 5 units?',
           'Check whether either side has one block large enough for 9.',
           'Compare the number of records placed and the free space left.'],
          'MemoryAllocator.cpp • allocate()'),
'schedule':('First come, first served (FCFS) picks the earliest arrival. Priority picks the highest number among waiting requests.',
            'A arrives at 0, B at 1, C at 2. Each job finishes before another starts.',
            ['Serve the first request','Serve the next request','Finish the queue'],
            ['Who is ready at time 0?','At time 4 both B and C are waiting. B arrived first, but C has higher priority.',
             'Compare the average wait. Wait means start time minus arrival time.'],
            'Scheduler.cpp • simulate()'),
'cache':('Least recently used (LRU) removes the item used longest ago. First in, first out (FIFO) removes the oldest arrival.',
         'Room for two searches. A = Books, B = Maps, C = Art. A hit means the answer is already stored.',
         ['Search A','Search B','Repeat A','Search C','Repeat A again'],
         ['Both caches start empty.','There is one free space left.','Watch which rule moves A to the back.',
          'Both caches are full. Watch which item disappears.','Which cache still remembers A?'],
         'SearchCache.h • BasicSearchCache::get and put')}

def comparison(kind,trace,n):
    first,second=trace.values()
    headers=['Step',*trace.keys()]
    rows=[]
    if kind=='memory':
        rows=[['Start','10  /  6  /  4','10  /  6  /  4']]
        for i in range(n):
            rows.append([first[i][0]+' units']+[r[i][1]+'    →    '+'  /  '.join(r[i][2:5]) for r in (first,second)])
        note='Numbers show free units left in A / B / C.'
        why=['First-fit uses A because 10 is enough. Best-fit uses B because 6 is the smallest block that holds 5.',
             'First-fit has 15 free units, but its largest block is only 6. Best-fit kept all 10 units in A and can place 9.',
             'First-fit placed 2 of 3 records. Best-fit placed all 3. The larger experiment also measures fragmentation, the share of free space outside the largest block.'][n-1]
    elif kind=='schedule':
        note='Job A takes 4 units (priority 1), B takes 5 (priority 2), C takes 1 (priority 9).'
        for i in range(n):
            row=[str(i+1)]
            for items in (first,second):
                job,arrival,burst,priority,wait=items[i]
                start=int(arrival)+int(wait)
                row.append(f'{job}    •    {start}–{start+int(burst)}    •    wait {wait}')
            rows.append(row)
        if n==3:
            rows.append(['Mean wait']+[f'{sum(int(a[4]) for a in r)/3:.2f} units' for r in (first,second)])
        why=['Only A has arrived. Both rules start A immediately and let it finish at time 4.',
             'FCFS chooses B, waiting 4 − 1 = 3 units. Priority chooses C, waiting 4 − 2 = 2 units.',
             'FCFS averages (0 + 3 + 7) ÷ 3. Priority averages (0 + 2 + 4) ÷ 3. Priority helped C but made B wait longer. Other inputs can change the result.'][n-1]
    else:
        note='Read each pair from left to right. The left item goes first when space is needed.'
        for i in range(n):
            rows.append(['Find '+first[i][0]]+[r[i][1]+'     •     '+'   '.join(r[i][2]) for r in (first,second)])
        if n==5:rows.append(['Hit ratio']+[f'{a[-1][3]}/5   =   {int(a[-1][3])*20}%' for a in (first,second)])
        why=['Both had to load A. A missed search is normal when the cache is empty.',
             'Both caches now hold A and B. A is next in line to leave.',
             'Both found A. LRU treats it as recently used and moves it behind B. FIFO keeps arrival order.',
             'To fit C, LRU drops B. FIFO drops A. Now try A again.',
             'LRU kept A, so it scores a second hit. FIFO had to load A again. More hits saved lookups on this sequence.'][n-1]
    return headers,rows,note,why if n else ''

TESTS=[
('Can an edited book be found?', 'Add a book, change its title, search for it and delete it.', 'The new title should appear, then disappear after deletion.', 'The catalogue sends edits to the search index through a named pipe.'),
('Can two books share one ID?', 'Try to save two titles with the same ID.', 'The second title should be refused.', 'Checking IDs prevents an old book from being overwritten by a new one.'),
('Can two people borrow one copy?', 'Start two competing requests for the same book.', 'Only one borrower should win. Either name is correct.', 'A mutex lets one thread check and record the loan at a time.'),
('Can the wrong student return a book?', 'Try a return without a loan, then try the wrong name.', 'Both attempts should be refused. The actual borrower can return it.', 'The loan must be active and match both the student and the book.'),
('What if the search is blank?', 'Submit a search made of spaces.', 'A clear error should stop the search.', 'Checking input early avoids an accidental broad query.'),
('Do the workers get notifications?', 'Send a refresh signal, then delete a book.', 'Search should rebuild its index and Circulation should check loans.', 'SIGALRM requests a refresh. SIGUSR1 asks the loan worker to recheck its records.'),
('Can we limit busy threads?', 'Send eight threads through a gate with two permits.', 'At most two should enter together. The test looks for a peak of two.', 'A semaphore counts available places. A thread gives its place back when it leaves.'),
('Can we pause a module?', 'Pause, resume and restart each of the three workers.', 'Writes should stop while a worker is paused. The saved loan should survive restart.', 'A process group lets the controller pause or resume a module with one signal.'),
('What if a worker crashes?', 'Force the catalogue process to exit, then restart it.', 'The old process should be cleaned up and the book should come back.', 'The parent collects the exit status with waitpid and restores the last confirmed records.'),
('What if communication breaks?', 'Disconnect the receiving end of a named pipe while editing.', 'The failed edit should be undone. A retry should work.', 'A named pipe is a channel between programs. The sender handles a missing reader without crashing.'),
('Does closing the app clean up?', 'Send the same signal as Ctrl+C to a separate practice app.', 'Three workers should exit and the temporary pipes should disappear.', 'SIGINT tells the controller to clean up before exiting. Your main window stays open.')]
