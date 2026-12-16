#include "CatalogueWindow.h"

#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>

CatalogueWindow::CatalogueWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("Library Catalogue - Module 1");
    resize(760, 520);

    auto* central = new QWidget(this);
    auto* root = new QVBoxLayout(central);
    auto* form = new QHBoxLayout();

    idInput_ = new QLineEdit(central);
    titleInput_ = new QLineEdit(central);
    authorInput_ = new QLineEdit(central);
    idInput_->setPlaceholderText("Book ID");
    titleInput_->setPlaceholderText("Book title");
    authorInput_->setPlaceholderText("Author");

    form->addWidget(idInput_);
    form->addWidget(titleInput_);
    form->addWidget(authorInput_);
    root->addLayout(form);

    auto* actions = new QHBoxLayout();
    auto* add = new QPushButton("Add Book", central);
    auto* update = new QPushButton("Update Selected", central);
    auto* remove = new QPushButton("Delete Selected", central);
    actions->addWidget(add);
    actions->addWidget(update);
    actions->addWidget(remove);
    root->addLayout(actions);

    table_ = new QTableWidget(0, 4, central);
    table_->setHorizontalHeaderLabels({"ID", "Title", "Author", "Availability"});
    table_->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table_->setSelectionBehavior(QAbstractItemView::SelectRows);
    table_->setSelectionMode(QAbstractItemView::SingleSelection);
    root->addWidget(table_);

    setCentralWidget(central);
    connect(add, &QPushButton::clicked, this, [this] { addBook(); });
    connect(update, &QPushButton::clicked, this, [this] { updateBook(); });
    connect(remove, &QPushButton::clicked, this, [this] { deleteBook(); });
    connect(table_, &QTableWidget::cellClicked, this,
            [this](int row, int column) { loadSelectedRow(row, column); });
}

void CatalogueWindow::addBook() {
    const library::catalogue::Book book{
        idInput_->text().trimmed().toStdString(),
        titleInput_->text().trimmed().toStdString(),
        authorInput_->text().trimmed().toStdString(),
        true
    };
    const auto result = catalogue_.addBook(book);
    if (result != library::catalogue::Result::Success) {
        QMessageBox::warning(this, "Cannot add book",
                             result == library::catalogue::Result::AlreadyExists
                                 ? "That book ID already exists."
                                 : "Enter an ID, title, and author.");
        return;
    }
    refreshTable();
}

void CatalogueWindow::updateBook() {
    const library::catalogue::Book book{
        idInput_->text().trimmed().toStdString(),
        titleInput_->text().trimmed().toStdString(),
        authorInput_->text().trimmed().toStdString(),
        true
    };
    const auto result = catalogue_.updateBook(book);
    if (result != library::catalogue::Result::Success) {
        QMessageBox::warning(this, "Cannot update book",
                             "Select an existing book and enter all fields.");
        return;
    }
    refreshTable();
}

void CatalogueWindow::deleteBook() {
    const QString id = idInput_->text().trimmed();
    if (id.isEmpty()) {
        QMessageBox::information(this, "Select a book",
                                 "Select a row first, or enter its Book ID.");
        return;
    }
    if (catalogue_.deleteBook(id.toStdString()) !=
        library::catalogue::Result::Success) {
        QMessageBox::warning(this, "Not found", "That book ID was not found.");
        return;
    }
    idInput_->clear();
    titleInput_->clear();
    authorInput_->clear();
    refreshTable();
}

void CatalogueWindow::refreshTable() {
    const auto books = catalogue_.getAllBooks();
    table_->setRowCount(static_cast<int>(books.size()));
    for (int row = 0; row < static_cast<int>(books.size()); ++row) {
        const auto& book = books[static_cast<std::size_t>(row)];
        table_->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(book.id)));
        table_->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(book.title)));
        table_->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(book.author)));
        table_->setItem(row, 3, new QTableWidgetItem(book.available ? "Available" : "Borrowed"));
    }
}

void CatalogueWindow::loadSelectedRow(int row, int) {
    if (!table_->item(row, 0)) return;
    idInput_->setText(table_->item(row, 0)->text());
    titleInput_->setText(table_->item(row, 1)->text());
    authorInput_->setText(table_->item(row, 2)->text());
}
