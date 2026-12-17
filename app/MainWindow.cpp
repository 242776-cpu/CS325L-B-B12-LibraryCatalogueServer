#include "MainWindow.h"

#include <QAbstractItemView>
#include <QFrame>
#include <QSpinBox>
#include <QTextStream>
#include <QFile>
#include <QDir>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QStatusBar>
#include <QTabWidget>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QStringList>
#include <QVBoxLayout>
#include <QWidget>
#include <QPainter>
#include <QPaintEvent>
#include <QPolygonF>
#include <QVector>
#include <QColor>
#include <QSizePolicy>
#include <algorithm>
#include <vector>

using library::catalogue::Book;
using library::catalogue::Result;
using library::circulation::Loan;
using library::circulation::LoanResult;

namespace {
class ShutdownChart final : public QWidget {
public:
 explicit ShutdownChart(QWidget *parent=nullptr):QWidget(parent){setMinimumHeight(260);setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);}
 void setData(const QVector<int>&w,const QVector<double>&t){workers_=w;times_=t;update();}
protected:
 void paintEvent(QPaintEvent*) override {
  QPainter p(this);p.setRenderHint(QPainter::Antialiasing);p.fillRect(rect(),QColor("#fbfdff"));
  QRectF a(62,24,width()-92,height()-76);p.setPen(QColor("#dce6ef"));
  for(int i=0;i<=4;++i){qreal y=a.bottom()-a.height()*i/4.0;p.drawLine(QPointF(a.left(),y),QPointF(a.right(),y));}
  p.setFont(QFont("Ubuntu",9));p.setPen(QColor("#61758c"));p.drawText(QRectF(2,a.top(),54,18),Qt::AlignRight|Qt::AlignVCenter,"ms");
  p.drawText(QRectF(a.left(),height()-37,a.width(),22),Qt::AlignCenter,"Workers in process group");
  if(workers_.isEmpty()||times_.isEmpty()){p.setFont(QFont("Ubuntu",11,QFont::DemiBold));p.drawText(rect(),Qt::AlignCenter,"Run the shutdown benchmark to display measured results");return;}
  double maxV=0;for(double v:times_)maxV=std::max(maxV,v);maxV=std::max(.01,maxV*1.18);
  for(int i=0;i<=4;++i){double v=maxV*i/4.0;qreal y=a.bottom()-a.height()*i/4.0;p.setPen(QColor("#718399"));p.drawText(QRectF(4,y-9,50,18),Qt::AlignRight|Qt::AlignVCenter,QString::number(v,'f',2));}
  QPolygonF line;int n=std::min(workers_.size(),times_.size());
  for(int i=0;i<n;++i){qreal x=n==1?a.center().x():a.left()+a.width()*i/(n-1.0);qreal y=a.bottom()-a.height()*times_[i]/maxV;line<<QPointF(x,y);p.setPen(QColor("#60758c"));p.drawText(QRectF(x-20,a.bottom()+7,40,18),Qt::AlignCenter,QString::number(workers_[i]));}
  p.setPen(QPen(QColor("#087f8c"),3.2,Qt::SolidLine,Qt::RoundCap,Qt::RoundJoin));p.drawPolyline(line);
  for(const auto &pt:line){p.setBrush(Qt::white);p.setPen(QPen(QColor("#087f8c"),2.5));p.drawEllipse(pt,5,5);}
 }
private:QVector<int>workers_;QVector<double>times_;
};
QLabel *heading(const QString &value)
{
    auto *label = new QLabel(value);
    label->setObjectName("sectionHeading");
    return label;
}
QLabel *muted(const QString &value)
{
    auto *label = new QLabel(value);
    label->setObjectName("mutedText");
    label->setWordWrap(true);
    return label;
}
QPushButton *actionButton(const QString &value, bool primary = false)
{
    auto *button = new QPushButton(value);
    button->setProperty("primary", primary);
    button->setMinimumHeight(36);
    return button;
}
QTableWidget *makeTable(const QStringList &headers)
{
    auto *table = new QTableWidget(0, headers.size());
    table->setHorizontalHeaderLabels(headers);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->horizontalHeader()->setMinimumSectionSize(90);
    table->verticalHeader()->setVisible(false);
    table->verticalHeader()->setDefaultSectionSize(38);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setAlternatingRowColors(true);
    table->setShowGrid(false);
    table->setFocusPolicy(Qt::NoFocus);
    return table;
}
QFrame *statCard(const QString &caption, QLabel **valueLabel, const QString &detail)
{
    auto *card = new QFrame;
    card->setObjectName("statCard");
    auto *box = new QVBoxLayout(card);
    box->setContentsMargins(18, 14, 18, 14);
    box->setSpacing(4);
    auto *name = new QLabel(caption.toUpper());
    name->setObjectName("statCaption");
    auto *value = new QLabel("0");
    value->setObjectName("statValue");
    auto *hint = new QLabel(detail);
    hint->setObjectName("statHint");
    box->addWidget(name);
    box->addWidget(value);
    box->addWidget(hint);
    *valueLabel = value;
    return card;
}
void putRow(QTableWidget *table, int row, const QStringList &values)
{
    table->insertRow(row);
    for (int column = 0; column < values.size(); ++column) {
        auto *item = new QTableWidgetItem(values[column]);

        if (values[column] == "Available" ||
            values[column] == "Returned") {
            item->setBackground(QColor("#e5f5ed"));
            item->setForeground(QColor("#176b45"));
        } else if (values[column] == "Borrowed" ||
                   values[column] == "Active") {
            item->setBackground(QColor("#fff2df"));
            item->setForeground(QColor("#9a5b08"));
        }

        table->setItem(row, column, item);
    }
}
QString availability(bool available) { return available ? "Available" : "Borrowed"; }
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), searchCoordinator_(catalogue_), tabs_(nullptr)
{
    setWindowTitle("B12 | Library Operations");
    resize(1320, 840);
    setMinimumSize(1024, 700);

    auto *central = new QWidget;
    central->setObjectName("appCanvas");
    auto *root = new QVBoxLayout(central);
    root->setContentsMargins(26, 22, 26, 18);
    root->setSpacing(16);

    // A compact dark masthead gives the desktop application a consistent identity.
    auto *hero = new QFrame;
    hero->setObjectName("hero");
    auto *heroRow = new QHBoxLayout(hero);
    heroRow->setContentsMargins(22, 18, 22, 18);
    heroRow->setSpacing(16);
    auto *mark = new QLabel("B12");
    mark->setObjectName("brandMark");
    mark->setAlignment(Qt::AlignCenter);
    mark->setFixedSize(58, 58);
    heroRow->addWidget(mark, 0, Qt::AlignVCenter);

    auto *brand = new QVBoxLayout;
    brand->setSpacing(3);
    auto *eyebrow = new QLabel("AIR UNIVERSITY  /  OPERATING SYSTEMS LAB");
    eyebrow->setObjectName("heroEyebrow");
    auto *title = new QLabel("Library Operations");
    title->setObjectName("heroTitle");
    auto *subtitle = new QLabel("Catalogue management  ·  Circulation  ·  Search & Index");
    subtitle->setObjectName("heroSubtitle");
    brand->addWidget(eyebrow);
    brand->addWidget(title);
    brand->addWidget(subtitle);
    heroRow->addLayout(brand, 1);

    systemBadge_ = new QLabel("GUI READY  ·  LOCAL MODE");
    systemBadge_->setObjectName("statusBadge");
    systemBadge_->setAlignment(Qt::AlignCenter);
    heroRow->addWidget(systemBadge_, 0, Qt::AlignVCenter);
    root->addWidget(hero);

    // Live summary cards are refreshed after catalogue and circulation changes.
    auto *metrics = new QHBoxLayout;
    metrics->setSpacing(12);
    metrics->addWidget(statCard("Catalogue records", &bookCountValue_, "Books stored in this session"));
    metrics->addWidget(statCard("Available", &availableCountValue_, "Ready to borrow"));
    metrics->addWidget(statCard("Active loans", &activeLoansValue_, "Currently checked out"));
    metrics->addWidget(statCard("Indexed records", &indexedBooksValue_, "Searchable catalogue entries"));
    root->addLayout(metrics);

    tabs_ = new QTabWidget(this);
    tabs_->setDocumentMode(true);
    tabs_->addTab(createCatalogueTab(), "  Catalogue  ");
    tabs_->addTab(createCirculationTab(), "  Circulation  ");
    tabs_->addTab(createSearchTab(), "  Search & Index  ");
    tabs_->addTab(createControlTab(), "  Process Groups  ");
    root->addWidget(tabs_, 1);
    setCentralWidget(central);
    statusBar()->showMessage("Ready. This interface currently uses the in-process module integration path.");

    setStyleSheet(R"CSS(
        * { font-family: "Ubuntu", "Noto Sans", "Arial"; }
        QMainWindow, QWidget#appCanvas { background: #f3f6fb; color: #172338; font-size: 13px; }
        QFrame#hero { background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #12213a, stop:1 #1c3b61); border: 1px solid #203d61; border-radius: 15px; }
        QLabel#brandMark { background: #e7f4ff; color: #153b63; border-radius: 13px; font-size: 18px; font-weight: 900; }
        QLabel#heroEyebrow { color: #9bb5d4; font-size: 9px; font-weight: 800; letter-spacing: 1.5px; }
        QLabel#heroTitle { color: #ffffff; font-size: 25px; font-weight: 800; }
        QLabel#heroSubtitle { color: #c1d0e1; font-size: 11px; }
        QLabel#statusBadge { background: #173d45; color: #b8f0da; border: 1px solid #2a6a64; border-radius: 10px; padding: 9px 13px; font-size: 9px; font-weight: 800; }
        QFrame#statCard { background: #ffffff; border: 1px solid #e1e8f1; border-radius: 12px; }
        QLabel#statCaption { color: #7a8799; font-size: 9px; font-weight: 800; letter-spacing: 1px; }
        QLabel#statValue { color: #18375a; font-size: 25px; font-weight: 800; }
        QLabel#statHint { color: #8b97a8; font-size: 10px; }
        QTabWidget::pane { border: 1px solid #e0e7f0; background: #ffffff; border-radius: 12px; top: -1px; }
        QTabBar::tab { background: transparent; color: #718096; padding: 13px 17px; margin-right: 5px; border-bottom: 3px solid transparent; font-weight: 700; }
        QTabBar::tab:selected { color: #176b87; background: #f7fbff; border-bottom: 3px solid #20a6a0; }
        QTabBar::tab:hover:!selected { color: #294965; background: #edf4fa; }
        QLabel#sectionHeading { color: #1a2c45; font-size: 19px; font-weight: 800; }
        QLabel#mutedText { color: #77869a; font-size: 11px; }
        QFrame#panel { background: #ffffff; border: 1px solid #e3e9f1; border-radius: 12px; }
        QPushButton { background: #f1f5f9; color: #31445e; border: 1px solid #dce4ee; border-radius: 7px; padding: 9px 15px; min-height: 18px; font-weight: 700; }
        QPushButton:hover { background: #e5edf6; border-color: #c5d4e5; }
        QPushButton:pressed { background: #d8e4f0; }
        QPushButton[primary="true"] { background: #167d89; color: #ffffff; border: 1px solid #167d89; }
        QPushButton[primary="true"]:hover { background: #116976; border-color: #116976; }
        QLineEdit, QSpinBox { background: #fbfcfe; color: #1d2e43; border: 1px solid #d8e1ec; border-radius: 7px; padding: 10px 11px; selection-background-color: #167d89; }
        QLineEdit:focus, QSpinBox:focus { background: #ffffff; border: 1px solid #40a8ae; }
        QTableWidget { background:#ffffff; alternate-background-color:#f3f7fb; color:#23354d; border:1px solid #dce5ef; border-radius:10px; selection-background-color:#d8eef0; selection-color:#123b49; padding:5px; gridline-color:#edf2f7; outline:0; }
        QTableWidget::item { padding:8px 10px; border:none; border-bottom:1px solid #edf2f7; }
        QTableWidget::item:hover { background:#eaf4f8; }
        QTableWidget::item:selected { background:#d8eef0; color:#123b49; }
        QHeaderView::section { background:#e9f0f6; color:#3f5872; padding:12px 10px; border:none; border-bottom:2px solid #cbd9e6; font-size:10px; font-weight:900; letter-spacing:.4px; }
        QStatusBar { background: #eaf0f6; color: #66788e; border-top: 1px solid #dce5ef; }
        QStatusBar::item { border: none; }
    )CSS");
}

MainWindow::~MainWindow() = default;

QWidget *MainWindow::createCatalogueTab()
{
    auto *page = new QWidget;
    auto *layout = new QVBoxLayout(page);
    layout->setContentsMargins(22, 22, 22, 22);
    layout->setSpacing(14);
    layout->addWidget(heading("Catalogue management"));
    layout->addWidget(muted("Create, update and remove book records. Book data is managed by the Catalogue module."));
    auto *panel = new QFrame; panel->setObjectName("panel");
    auto *panelLayout = new QVBoxLayout(panel);
    auto *row = new QHBoxLayout;
    bookId_ = new QLineEdit; bookId_->setPlaceholderText("Book ID"); row->addWidget(bookId_, 1);
    bookTitle_ = new QLineEdit; bookTitle_->setPlaceholderText("Book title"); row->addWidget(bookTitle_, 2);
    bookAuthor_ = new QLineEdit; bookAuthor_->setPlaceholderText("Author"); row->addWidget(bookAuthor_, 2);
    auto *add = actionButton("Add book", true);
    auto *update = actionButton("Update selected");
    auto *remove = actionButton("Delete selected");
    row->addWidget(add); row->addWidget(update); row->addWidget(remove);
    panelLayout->addLayout(row);
    auto *helperRow = new QHBoxLayout;
    helperRow->addWidget(muted("Select a row to edit it. Book IDs must be unique."), 1);
    auto *demoData = actionButton("Load demo dataset");
    helperRow->addWidget(demoData);
    panelLayout->addLayout(helperRow);
    layout->addWidget(panel);

    connect(demoData, &QPushButton::clicked, this, [this] {
        if (!catalogue_.getAllBooks().empty()) {
            setMessage("Demo data can only be loaded into an empty catalogue.", true);
            return;
        }
        const std::vector<Book> sampleBooks = {
            {"OS-001", "Operating System Concepts", "Abraham Silberschatz et al.", true},
            {"OS-002", "Modern Operating Systems", "Andrew S. Tanenbaum", true},
            {"CS-003", "The C++ Programming Language", "Bjarne Stroustrup", true},
            {"CS-004", "Computer Networks", "Andrew S. Tanenbaum", true},
            {"OS-005", "Operating Systems: Three Easy Pieces", "Remzi H. Arpaci-Dusseau", true}
        };
        for (const auto &book : sampleBooks)
            catalogue_.addBook(book);
        // Include one clearly labelled demo loan so the return workflow is testable.
        loans_.borrowBook("OS-002", "DEMO-STUDENT-01");
        Book borrowed;
        if (catalogue_.findBook("OS-002", borrowed)) {
            borrowed.available = false;
            catalogue_.updateBook(borrowed);
        }
        searchCoordinator_.refreshFromCatalogue();
        refreshCatalogue();
        refreshLoans();
        refreshSearch();
        setMessage("Demo dataset loaded. The OS-002 loan belongs to DEMO-STUDENT-01.");
    });
    catalogueTable_ = makeTable({"Book ID", "Title", "Author", "Availability"});
    layout->addWidget(catalogueTable_, 1);

    connect(add, &QPushButton::clicked, this, [this] {
        Book book{bookId_->text().trimmed().toStdString(), bookTitle_->text().trimmed().toStdString(), bookAuthor_->text().trimmed().toStdString(), true};
        const auto result = catalogue_.addBook(book);
        if (result != Result::Success) { setMessage(result == Result::AlreadyExists ? "That book ID already exists." : "Enter a book ID, title and author.", true); return; }
        bookId_->clear(); bookTitle_->clear(); bookAuthor_->clear(); searchCoordinator_.refreshFromCatalogue(); refreshCatalogue(); refreshSearch(); setMessage("Book added successfully.");
    });
    connect(update, &QPushButton::clicked, this, [this] {
        Book book{bookId_->text().trimmed().toStdString(), bookTitle_->text().trimmed().toStdString(), bookAuthor_->text().trimmed().toStdString(), true};
        Book old;
        if (!catalogue_.findBook(book.id, old)) { setMessage("Select an existing book or enter its ID to update it.", true); return; }
        book.available = old.available;
        const auto result = catalogue_.updateBook(book);
        if (result != Result::Success) { setMessage("Could not update book. Check the entered fields.", true); return; }
        searchCoordinator_.refreshFromCatalogue(); refreshCatalogue(); refreshSearch(); setMessage("Book updated successfully.");
    });
    connect(remove, &QPushButton::clicked, this, [this] {
        const auto id = bookId_->text().trimmed().toStdString();
        const auto active = loans_.getLoans();
        if (std::any_of(active.begin(), active.end(), [&](const Loan &loan) { return loan.bookId == id && loan.active; })) { setMessage("Return this book before deleting it.", true); return; }
        if (catalogue_.deleteBook(id) != Result::Success) { setMessage("Book not found. Select a row first.", true); return; }
        bookId_->clear(); bookTitle_->clear(); bookAuthor_->clear(); searchCoordinator_.refreshFromCatalogue(); refreshCatalogue(); refreshSearch(); setMessage("Book deleted successfully.");
    });
    connect(catalogueTable_, &QTableWidget::cellClicked, this, [this](int row, int) {
        bookId_->setText(catalogueTable_->item(row, 0)->text());
        bookTitle_->setText(catalogueTable_->item(row, 1)->text());
        bookAuthor_->setText(catalogueTable_->item(row, 2)->text());
    });
    refreshCatalogue();
    return page;
}

QWidget *MainWindow::createCirculationTab()
{
    auto *page = new QWidget;
    auto *layout = new QVBoxLayout(page);
    layout->setContentsMargins(22, 22, 22, 22); layout->setSpacing(14);
    layout->addWidget(heading("Circulation desk"));
    layout->addWidget(muted("Manage active loans and synchronise book availability in the current application session."));
    auto *panel = new QFrame; panel->setObjectName("panel");
    auto *row = new QHBoxLayout(panel);
    borrowBookId_ = new QLineEdit; borrowBookId_->setPlaceholderText("Book ID"); row->addWidget(borrowBookId_);
    borrowerId_ = new QLineEdit; borrowerId_->setPlaceholderText("Student / borrower ID"); row->addWidget(borrowerId_);
    auto *borrow = actionButton("Borrow book", true); auto *returnBook = actionButton("Return book");
    row->addWidget(borrow); row->addWidget(returnBook); layout->addWidget(panel);
    loansTable_ = makeTable({"Book ID", "Borrower", "Status"}); layout->addWidget(loansTable_, 1);
    connect(borrow, &QPushButton::clicked, this, [this] {
        const QString qid = borrowBookId_->text().trimmed(); const QString borrower = borrowerId_->text().trimmed();
        Book book;
        if (!catalogue_.findBook(qid.toStdString(), book)) { setMessage("Book ID does not exist in the catalogue.", true); return; }
        if (!book.available) { setMessage("This book is already borrowed.", true); return; }
        const auto result = loans_.borrowBook(qid.toStdString(), borrower.toStdString());
        if (result != LoanResult::Success) { setMessage("Enter a valid borrower ID; borrow request could not be completed.", true); return; }
        book.available = false;
        catalogue_.updateBook(book);
        searchCoordinator_.refreshFromCatalogue();
        refreshCatalogue();
        refreshLoans();
        refreshSearch();
        setMessage("Book borrowed successfully.");
    });
    connect(returnBook, &QPushButton::clicked, this, [this] {
        const QString qid = borrowBookId_->text().trimmed(); const QString borrower = borrowerId_->text().trimmed();
        if (loans_.returnBook(qid.toStdString(), borrower.toStdString()) != LoanResult::Success) { setMessage("No active loan matches that book and borrower.", true); return; }
        Book book;
        if (catalogue_.findBook(qid.toStdString(), book)) {
            book.available = true;
            catalogue_.updateBook(book);
        }
        searchCoordinator_.refreshFromCatalogue();
        refreshCatalogue();
        refreshLoans();
        refreshSearch();
        setMessage("Book returned successfully.");
    });
    refreshLoans();
    return page;
}

QWidget *MainWindow::createSearchTab()
{
    auto *page = new QWidget;
    auto *layout = new QVBoxLayout(page);
    layout->setContentsMargins(22, 22, 22, 22); layout->setSpacing(14);
    layout->addWidget(heading("Search catalogue"));
    layout->addWidget(muted("Find books by ID, title or author using the Search & Index module and its indexed search service."));
    auto *row = new QHBoxLayout;
    searchQuery_ = new QLineEdit; searchQuery_->setPlaceholderText("Enter a title, author or book ID…");
    auto *search = actionButton("Search", true); row->addWidget(searchQuery_, 1); row->addWidget(search); layout->addLayout(row);
    searchTable_ = makeTable({"Book ID", "Title", "Author", "Availability"}); layout->addWidget(searchTable_, 1);
    const auto submitSearch = [this] {
        if (!searchQuery_ || searchQuery_->text().trimmed().isEmpty()) {
            searchTable_->setRowCount(0);
            setMessage("Enter a book ID, title or author before searching.", true);
            return;
        }
        refreshSearch();
    };
    connect(search, &QPushButton::clicked, this, submitSearch);
    connect(searchQuery_, &QLineEdit::returnPressed, this, submitSearch);
    refreshSearch();
    return page;
}

QWidget *MainWindow::createControlTab()
{
 auto *page=new QWidget;auto *layout=new QVBoxLayout(page);layout->setContentsMargins(22,20,22,20);layout->setSpacing(13);
 layout->addWidget(heading("Process Group Operations"));layout->addWidget(muted("Control a Linux process group, observe signal-based lifecycle operations, and benchmark shutdown performance across different worker counts."));
 auto *panel=new QFrame;panel->setObjectName("panel");auto *box=new QVBoxLayout(panel);box->setContentsMargins(18,16,18,16);box->setSpacing(12);
 auto *row=new QHBoxLayout;row->setSpacing(9);auto *lab=new QLabel("WORKER COUNT");lab->setStyleSheet("color:#60758c;font-size:10px;font-weight:900;");row->addWidget(lab);
 workerCount_=new QSpinBox;workerCount_->setRange(1,64);workerCount_->setValue(4);workerCount_->setMinimumWidth(88);row->addWidget(workerCount_);
 auto *start=actionButton("▶  Start",true);auto *pauseButton=actionButton("Ⅱ  Pause");auto *resumeButton=actionButton("▶  Resume");auto *stopButton=actionButton("■  Stop");row->addWidget(start);row->addWidget(pauseButton);row->addWidget(resumeButton);row->addWidget(stopButton);box->addLayout(row);
 auto *status=new QLabel("●  STOPPED  ·  No active worker group");status->setStyleSheet("background:#eef3f8;color:#52677e;border-radius:7px;padding:10px 12px;font-weight:800;");box->addWidget(status);layout->addWidget(panel);
 auto *chartPanel=new QFrame;chartPanel->setObjectName("panel");auto *cl=new QVBoxLayout(chartPanel);cl->setContentsMargins(18,15,18,14);cl->setSpacing(8);auto *hr=new QHBoxLayout;hr->addWidget(heading("Shutdown Performance Analytics"),1);auto *run=actionButton("Run benchmark  ↗",true);hr->addWidget(run);cl->addLayout(hr);
 cl->addWidget(muted("Measured stop-and-reap duration · worker groups: 1, 2, 4, 8 and 16"));auto *chart=new ShutdownChart;cl->addWidget(chart,1);cl->addWidget(muted("Method: create a process group, send SIGCONT/SIGTERM, wait for each child with waitpid(), and record elapsed time."));layout->addWidget(chartPanel,1);
 connect(start,&QPushButton::clicked,this,[this,status]{if(processGroup_.start(workerCount_->value())){status->setText("●  RUNNING  ·  "+QString::number(workerCount_->value())+" workers in one process group");status->setStyleSheet("background:#e5f5ed;color:#176b45;border-radius:7px;padding:10px 12px;font-weight:800;");setMessage("Process group started.");}else setMessage("Could not start the process group.",true);});
 connect(pauseButton,&QPushButton::clicked,this,[this,status]{if(processGroup_.pause()){status->setText("Ⅱ  PAUSED  ·  SIGSTOP sent to process group");status->setStyleSheet("background:#fff2df;color:#9a5b08;border-radius:7px;padding:10px 12px;font-weight:800;");setMessage("Process group paused.");}else setMessage("Could not pause process group.",true);});
 connect(resumeButton,&QPushButton::clicked,this,[this,status]{if(processGroup_.resume()){status->setText("▶  RUNNING  ·  SIGCONT sent to process group");status->setStyleSheet("background:#e5f5ed;color:#176b45;border-radius:7px;padding:10px 12px;font-weight:800;");setMessage("Process group resumed.");}else setMessage("Could not resume process group.",true);});
 connect(stopButton,&QPushButton::clicked,this,[this,status]{double ms=processGroup_.stop();status->setText("■  STOPPED  ·  Children reaped in "+QString::number(ms,'f',3)+" ms");status->setStyleSheet("background:#eef3f8;color:#52677e;border-radius:7px;padding:10px 12px;font-weight:800;");setMessage("Process group stopped and children reaped.");});
 connect(run,&QPushButton::clicked,this,[this,status,chart,run]{if(processGroup_.running()){setMessage("Stop the active process group before running the benchmark.",true);return;}run->setEnabled(false);run->setText("Running benchmark…");QDir().mkpath("extra-feature");QFile file("extra-feature/process_group_experiment.csv");if(!file.open(QIODevice::WriteOnly|QIODevice::Text)){run->setEnabled(true);run->setText("Run benchmark  ↗");setMessage("Could not create experiment CSV.",true);return;}QTextStream out(&file);out.setRealNumberPrecision(6);out<<"workers,shutdown_time_ms\n";QVector<int>w;QVector<double>t;const int counts[]={1,2,4,8,16};bool ok=true;for(int n:counts){if(!processGroup_.start(n)){processGroup_.stop();ok=false;break;}double ms=processGroup_.stop();w.push_back(n);t.push_back(ms);out<<n<<","<<QString::number(ms,'f',6)<<"\n";}file.close();run->setEnabled(true);run->setText("Run benchmark  ↗");if(!ok){setMessage("Benchmark could not start all worker groups.",true);return;}chart->setData(w,t);status->setText("✓  BENCHMARK COMPLETE  ·  "+QString::number(w.size())+" measurements plotted");status->setStyleSheet("background:#e5f5ed;color:#176b45;border-radius:7px;padding:10px 12px;font-weight:800;");setMessage("Benchmark complete. Chart updated and CSV saved.");});
 return page;
}

void MainWindow::refreshCatalogue()
{
    catalogueTable_->setRowCount(0);
    for (const auto &book : catalogue_.getAllBooks())
        putRow(catalogueTable_, catalogueTable_->rowCount(), {QString::fromStdString(book.id), QString::fromStdString(book.title), QString::fromStdString(book.author), availability(book.available)});
    updateDashboard();
}
void MainWindow::refreshLoans()
{
    loansTable_->setRowCount(0);
    for (const auto &loan : loans_.getLoans())
        putRow(loansTable_, loansTable_->rowCount(), {QString::fromStdString(loan.bookId), QString::fromStdString(loan.borrowerId), loan.active ? "Active" : "Returned"});
    updateDashboard();
}
void MainWindow::refreshSearch()
{
    if (!searchTable_) return;
    searchTable_->setRowCount(0);
    const QString query = searchQuery_ ? searchQuery_->text().trimmed() : QString();
    const auto matches = query.isEmpty()
        ? catalogue_.getAllBooks()
        : searchCoordinator_.search(query.toStdString());
    for (const auto &book : matches) {
        putRow(searchTable_, searchTable_->rowCount(), {QString::fromStdString(book.id), QString::fromStdString(book.title), QString::fromStdString(book.author), availability(book.available)});
    }
}
void MainWindow::updateDashboard()
{
    const auto books = catalogue_.getAllBooks();
    const auto loans = loans_.getLoans();
    const auto available = std::count_if(books.begin(), books.end(), [](const Book &book) { return book.available; });
    const auto active = std::count_if(loans.begin(), loans.end(), [](const Loan &loan) { return loan.active; });
    if (bookCountValue_) bookCountValue_->setText(QString::number(static_cast<qulonglong>(books.size())));
    if (availableCountValue_) availableCountValue_->setText(QString::number(static_cast<qulonglong>(available)));
    if (activeLoansValue_) activeLoansValue_->setText(QString::number(static_cast<qulonglong>(active)));
    if (indexedBooksValue_) indexedBooksValue_->setText(QString::number(static_cast<qulonglong>(books.size())));
}
void MainWindow::setMessage(const QString &message, bool error)
{
    statusBar()->showMessage(message, 5000);
    if (error) QMessageBox::warning(this, "Library Catalogue Server", message);
}
