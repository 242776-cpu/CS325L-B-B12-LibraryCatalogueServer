#include "MainWindow.h"

#include <QAbstractItemView>
#include <QFrame>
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
#include <algorithm>

using library::catalogue::Book;
using library::catalogue::Result;
using library::circulation::Loan;
using library::circulation::LoanResult;

namespace {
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
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    return table;
}
void putRow(QTableWidget *table, int row, const QStringList &values)
{
    table->insertRow(row);
    for (int column = 0; column < values.size(); ++column)
        table->setItem(row, column, new QTableWidgetItem(values[column]));
}
QString availability(bool available) { return available ? "Available" : "Borrowed"; }
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), searchCoordinator_(catalogue_), tabs_(nullptr)
{
    setWindowTitle("Library Catalogue Server | OS Lab Project B12");
    resize(1180, 760);
    setMinimumSize(920, 620);

    auto *central = new QWidget;
    auto *root = new QVBoxLayout(central);
    root->setContentsMargins(24, 20, 24, 16);
    root->setSpacing(16);
    auto *top = new QHBoxLayout;
    auto *brand = new QVBoxLayout;
    auto *title = new QLabel("LIBRARY CATALOGUE SERVER");
    title->setObjectName("appTitle");
    brand->addWidget(title);
    brand->addWidget(muted("Operating Systems Lab  |  Project B12  |  Section BSCSev-V-B"));
    top->addLayout(brand);
    top->addStretch();
    systemBadge_ = new QLabel("LOCAL MODULES CONNECTED");
    systemBadge_->setObjectName("statusBadge");
    top->addWidget(systemBadge_, 0, Qt::AlignVCenter);
    root->addLayout(top);

    tabs_ = new QTabWidget(this);
    tabs_->addTab(createCatalogueTab(), "Catalogue");
    tabs_->addTab(createCirculationTab(), "Circulation");
    tabs_->addTab(createSearchTab(), "Search & Index");
    tabs_->addTab(createControlTab(), "Module Control Panel");
    root->addWidget(tabs_, 1);
    setCentralWidget(central);
    statusBar()->showMessage("Ready — catalogue, circulation and local search are connected.");

    setStyleSheet(R"CSS(
        QMainWindow, QWidget { background: #f4f6fa; color: #172033; font-family: "Ubuntu", "Arial"; font-size: 13px; }
        QTabWidget::pane { border: 1px solid #dce2ec; background: #ffffff; border-radius: 10px; top: -1px; }
        QTabBar::tab { background: #e9edf4; color: #596579; padding: 12px 20px; margin-right: 5px; border-top-left-radius: 7px; border-top-right-radius: 7px; }
        QTabBar::tab:selected { background: #ffffff; color: #173f78; font-weight: 700; }
        QLabel#appTitle { color: #173f78; font-size: 22px; font-weight: 800; letter-spacing: 1px; }
        QLabel#sectionHeading { color: #1c2c46; font-size: 17px; font-weight: 700; }
        QLabel#mutedText { color: #718096; }
        QLabel#statusBadge { background: #e4f5e9; color: #176b35; border: 1px solid #a8dbb7; border-radius: 12px; padding: 8px 12px; font-size: 10px; font-weight: 800; }
        QFrame#panel { background: #ffffff; border: 1px solid #e0e6ef; border-radius: 10px; }
        QPushButton { background: #e9eef6; color: #26364f; border: 1px solid #d4dce8; border-radius: 6px; padding: 8px 14px; font-weight: 600; }
        QPushButton:hover { background: #dce6f3; }
        QPushButton[primary="true"] { background: #174b87; color: white; border: 1px solid #174b87; }
        QPushButton[primary="true"]:hover { background: #2162a8; }
        QLineEdit { background: white; border: 1px solid #d4dce8; border-radius: 6px; padding: 10px; }
        QTableWidget { background: white; border: 1px solid #e0e6ef; border-radius: 8px; gridline-color: #edf0f5; }
        QHeaderView::section { background: #edf2f8; color: #42516a; padding: 9px; border: none; font-weight: 700; }
        QStatusBar { background: #e9edf4; color: #5a6678; }
    )CSS");
}

QWidget *MainWindow::createCatalogueTab()
{
    auto *page = new QWidget;
    auto *layout = new QVBoxLayout(page);
    layout->setContentsMargins(22, 22, 22, 22);
    layout->setSpacing(14);
    layout->addWidget(heading("Catalogue management"));
    layout->addWidget(muted("Create, update and remove book records. The Catalogue module owns authoritative book data."));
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
    panelLayout->addWidget(muted("Select a row to load its details into the form. Book IDs must be unique."));
    layout->addWidget(panel);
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
    layout->addWidget(muted("Borrow and return books using the shared in-process LoanManager. Borrowing also updates catalogue availability."));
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
        book.available = false; catalogue_.updateBook(book); refreshCatalogue(); refreshLoans(); refreshSearch(); setMessage("Book borrowed successfully.");
    });
    connect(returnBook, &QPushButton::clicked, this, [this] {
        const QString qid = borrowBookId_->text().trimmed(); const QString borrower = borrowerId_->text().trimmed();
        if (loans_.returnBook(qid.toStdString(), borrower.toStdString()) != LoanResult::Success) { setMessage("No active loan matches that book and borrower.", true); return; }
        Book book; if (catalogue_.findBook(qid.toStdString(), book)) { book.available = true; catalogue_.updateBook(book); }
        refreshCatalogue(); refreshLoans(); refreshSearch(); setMessage("Book returned successfully.");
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
    layout->addWidget(muted("Search the authoritative catalogue by book ID, title or author. Module 3 supplies the thread-safe index, bounded asynchronous search service and LRU result cache."));
    auto *row = new QHBoxLayout;
    searchQuery_ = new QLineEdit; searchQuery_->setPlaceholderText("Enter a title, author or book ID…");
    auto *search = actionButton("Search", true); row->addWidget(searchQuery_, 1); row->addWidget(search); layout->addLayout(row);
    searchTable_ = makeTable({"Book ID", "Title", "Author", "Availability"}); layout->addWidget(searchTable_, 1);
    connect(search, &QPushButton::clicked, this, [this] { refreshSearch(); });
    connect(searchQuery_, &QLineEdit::returnPressed, this, [this] { refreshSearch(); });
    refreshSearch();
    return page;
}

QWidget *MainWindow::createControlTab()
{
    auto *page = new QWidget;
    auto *layout = new QVBoxLayout(page);
    layout->setContentsMargins(22, 22, 22, 22); layout->setSpacing(14);
    layout->addWidget(heading("Module Control Panel"));
    layout->addWidget(muted("Module ownership and current integration status. OS process-group Start/Pause/Resume/Stop supervision is not implemented in this update."));
    const QStringList entries = {
        "Catalogue Server — Mubashir Ali (242740) — CRUD connected in main GUI; worker/process experiments available.",
        "Circulation — M. Ammar Kalim (242776) — borrow/return connected in main GUI; process, thread, semaphore and scheduling experiments available.",
        "Search & Index — Abdullah Nasir (242779) — index, asynchronous search service and LRU cache connected to catalogue data; cross-process FIFO event reception remains pending."
    };
    for (const auto &entry : entries) {
        auto *card = new QFrame; card->setObjectName("panel");
        auto *box = new QVBoxLayout(card); box->setContentsMargins(18, 16, 18, 16);
        auto *label = new QLabel(entry); label->setWordWrap(true); box->addWidget(label); layout->addWidget(card);
    }
    layout->addStretch();
    return page;
}

void MainWindow::refreshCatalogue()
{
    catalogueTable_->setRowCount(0);
    for (const auto &book : catalogue_.getAllBooks())
        putRow(catalogueTable_, catalogueTable_->rowCount(), {QString::fromStdString(book.id), QString::fromStdString(book.title), QString::fromStdString(book.author), availability(book.available)});
}
void MainWindow::refreshLoans()
{
    loansTable_->setRowCount(0);
    for (const auto &loan : loans_.getLoans())
        putRow(loansTable_, loansTable_->rowCount(), {QString::fromStdString(loan.bookId), QString::fromStdString(loan.borrowerId), loan.active ? "Active" : "Returned"});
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
void MainWindow::setMessage(const QString &message, bool error)
{
    statusBar()->showMessage(message, 5000);
    if (error) QMessageBox::warning(this, "Library Catalogue Server", message);
}
