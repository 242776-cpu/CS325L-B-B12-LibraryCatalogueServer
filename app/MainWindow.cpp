#include "MainWindow.h"

#include <QAbstractItemView>
#include <QFrame>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QStatusBar>
#include <QTabWidget>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>

namespace {
QLabel *heading(const QString &text)
{
    auto *label = new QLabel(text);
    label->setObjectName("sectionHeading");
    return label;
}

QLabel *muted(const QString &text)
{
    auto *label = new QLabel(text);
    label->setObjectName("mutedText");
    label->setWordWrap(true);
    return label;
}

QPushButton *actionButton(const QString &text, bool primary = false)
{
    auto *button = new QPushButton(text);
    button->setProperty("primary", primary);
    button->setMinimumHeight(36);
    return button;
}
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), tabs_(new QTabWidget(this))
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
    auto *subtitle = muted("Operating Systems Lab  |  Project B12  |  Section BSCSev-V-B");
    brand->addWidget(title);
    brand->addWidget(subtitle);
    top->addLayout(brand);
    top->addStretch();

    auto *systemBadge = new QLabel("FOUNDATION BUILD  ·  BACKEND INTEGRATION PENDING");
    systemBadge->setObjectName("statusBadge");
    top->addWidget(systemBadge, 0, Qt::AlignVCenter);

    root->addLayout(top);
    tabs_->addTab(createCatalogueTab(), "Catalogue");
    tabs_->addTab(createCirculationTab(), "Circulation");
    tabs_->addTab(createSearchTab(), "Search & Index");
    tabs_->addTab(createControlTab(), "Module Control Panel");
    root->addWidget(tabs_, 1);

    setCentralWidget(central);
    statusBar()->showMessage("Foundation build — backend operations are not connected yet.");

    setStyleSheet(R"CSS(
        QMainWindow, QWidget { background: #f4f6fa; color: #172033; font-family: "Ubuntu", "Arial"; font-size: 13px; }
        QTabWidget::pane { border: 1px solid #dce2ec; background: #ffffff; border-radius: 10px; top: -1px; }
        QTabBar::tab { background: #e9edf4; color: #596579; padding: 12px 20px; margin-right: 5px; border-top-left-radius: 7px; border-top-right-radius: 7px; }
        QTabBar::tab:selected { background: #ffffff; color: #173f78; font-weight: 700; }
        QLabel#appTitle { color: #173f78; font-size: 22px; font-weight: 800; letter-spacing: 1px; }
        QLabel#sectionHeading { color: #1c2c46; font-size: 17px; font-weight: 700; }
        QLabel#mutedText { color: #718096; }
        QLabel#statusBadge { background: #fff4db; color: #8a5a00; border: 1px solid #f2d28d; border-radius: 12px; padding: 8px 12px; font-size: 10px; font-weight: 800; }
        QFrame#panel { background: #ffffff; border: 1px solid #e0e6ef; border-radius: 10px; }
        QPushButton { background: #e9eef6; color: #26364f; border: 1px solid #d4dce8; border-radius: 6px; padding: 8px 14px; font-weight: 600; }
        QPushButton:hover { background: #dce6f3; }
        QPushButton[primary="true"] { background: #174b87; color: white; border: 1px solid #174b87; }
        QPushButton[primary="true"]:hover { background: #2162a8; }
        QPushButton:disabled { color: #9aa5b5; background: #f1f3f7; }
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
    layout->addWidget(muted("Create, update and remove catalogue records. The Catalogue Server owns authoritative book records."));

    auto *form = new QFrame;
    form->setObjectName("panel");
    auto *formLayout = new QVBoxLayout(form);
    auto *row = new QHBoxLayout;
    auto *bookId = new QLineEdit;
    bookId->setPlaceholderText("Book ID");
    row->addWidget(bookId, 1);
    auto *title = new QLineEdit;
    title->setPlaceholderText("Book title");
    row->addWidget(title, 2);
    auto *author = new QLineEdit;
    author->setPlaceholderText("Author");
    row->addWidget(author, 2);
    auto *add = actionButton("Add book", true); add->setEnabled(false); row->addWidget(add);
    auto *update = actionButton("Update"); update->setEnabled(false); row->addWidget(update);
    auto *remove = actionButton("Delete"); remove->setEnabled(false); row->addWidget(remove);
    formLayout->addLayout(row);
    formLayout->addWidget(muted("Catalogue worker integration is pending. Controls remain disabled until the backend is implemented."));
    layout->addWidget(form);

    auto *table = new QTableWidget(0, 4);
    table->setHorizontalHeaderLabels({"Book ID", "Title", "Author", "Availability"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    layout->addWidget(table, 1);
    return page;
}

QWidget *MainWindow::createCirculationTab()
{
    auto *page = new QWidget;
    auto *layout = new QVBoxLayout(page);
    layout->setContentsMargins(22, 22, 22, 22);
    layout->setSpacing(14);
    layout->addWidget(heading("Circulation desk"));
    layout->addWidget(muted("Manage borrowing, returns and current loan status. Availability must be validated by the Catalogue Server."));

    auto *panel = new QFrame; panel->setObjectName("panel");
    auto *panelLayout = new QVBoxLayout(panel);
    auto *row = new QHBoxLayout;
    auto *book = new QLineEdit; book->setPlaceholderText("Book ID"); row->addWidget(book);
    auto *student = new QLineEdit; student->setPlaceholderText("Student / borrower ID"); row->addWidget(student);
    auto *borrow = actionButton("Borrow book", true); borrow->setEnabled(false); row->addWidget(borrow);
    auto *returnBook = actionButton("Return book"); returnBook->setEnabled(false); row->addWidget(returnBook);
    panelLayout->addLayout(row);
    panelLayout->addWidget(muted("Circulation worker integration is pending. Transaction controls remain disabled until IPC and loan validation are implemented."));
    layout->addWidget(panel);

    auto *table = new QTableWidget(0, 4);
    table->setHorizontalHeaderLabels({"Loan ID", "Book ID", "Borrower", "Status"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    layout->addWidget(table, 1);
    return page;
}

QWidget *MainWindow::createSearchTab()
{
    auto *page = new QWidget;
    auto *layout = new QVBoxLayout(page);
    layout->setContentsMargins(22, 22, 22, 22);
    layout->setSpacing(14);
    layout->addWidget(heading("Search catalogue"));
    layout->addWidget(muted("Search books by title, author or ID through the Search & Index worker."));
    auto *searchRow = new QHBoxLayout;
    auto *query = new QLineEdit; query->setPlaceholderText("Enter a title, author or book ID…");
    auto *search = actionButton("Search", true); search->setEnabled(false);
    searchRow->addWidget(query, 1); searchRow->addWidget(search);
    layout->addLayout(searchRow);
    auto *results = new QTableWidget(0, 4);
    results->setHorizontalHeaderLabels({"Book ID", "Title", "Author", "Availability"});
    results->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    results->setEditTriggers(QAbstractItemView::NoEditTriggers);
    layout->addWidget(results, 1);
    layout->addWidget(muted("Search worker integration, empty-query validation and cache measurements are pending."));
    return page;
}

QWidget *MainWindow::createModuleCard(const QString &title,
                                      const QString &owner,
                                      const QString &description,
                                      const QString &status)
{
    auto *card = new QFrame; card->setObjectName("panel");
    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(18, 16, 18, 16);
    auto *name = new QLabel(title); name->setObjectName("sectionHeading");
    layout->addWidget(name);
    layout->addWidget(muted(owner));
    layout->addWidget(muted(description));
    auto *state = new QLabel(status); state->setStyleSheet("color:#946200;font-weight:700;");
    layout->addWidget(state);
    auto *buttons = new QHBoxLayout;
    for (const QString &label : {"Start", "Pause", "Resume", "Stop"}) {
        auto *button = actionButton(label);
        button->setEnabled(false);
        buttons->addWidget(button);
    }
    layout->addLayout(buttons);
    return card;
}

QWidget *MainWindow::createControlTab()
{
    auto *page = new QWidget;
    auto *layout = new QVBoxLayout(page);
    layout->setContentsMargins(22, 22, 22, 22);
    layout->setSpacing(14);
    layout->addWidget(heading("Module Control Panel"));
    layout->addWidget(muted("Group feature: process-group lifecycle control. Start, pause, resume and stop will be enabled after process-group supervision is implemented."));
    layout->addWidget(createModuleCard("Catalogue Server", "Owner: Mubashir Ali (242740)", "Book-management worker process group", "STATUS: NOT STARTED"));
    layout->addWidget(createModuleCard("Circulation", "Owner: M. Ammar Kalim (242776)", "Borrow and return worker process group", "STATUS: NOT STARTED"));
    layout->addWidget(createModuleCard("Search & Index", "Owner: Abdullah Nasir (242779)", "Search and indexing worker process group", "STATUS: NOT STARTED"));
    layout->addStretch();
    return page;
}
