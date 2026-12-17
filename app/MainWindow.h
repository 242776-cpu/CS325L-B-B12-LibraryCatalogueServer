#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "catalogue/Catalogue.h"
#include "circulation/LoanManager.h"
#include "integration/SearchCoordinator.h"
#include "ProcessGroupController.h"

class QLineEdit;
class QLabel;
class QTabWidget;
class QTableWidget;
class QSpinBox;

class MainWindow final : public QMainWindow
{
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    QWidget *createCatalogueTab();
    QWidget *createCirculationTab();
    QWidget *createSearchTab();
    QWidget *createControlTab();
    void refreshCatalogue();
    void refreshLoans();
    void refreshSearch();
    void setMessage(const QString &message, bool error = false);
    void updateDashboard();

    library::catalogue::Catalogue catalogue_;
    library::circulation::LoanManager loans_;
    library::search::SearchCoordinator searchCoordinator_;
    QLineEdit *bookId_ = nullptr;
    QLineEdit *bookTitle_ = nullptr;
    QLineEdit *bookAuthor_ = nullptr;
    QTableWidget *catalogueTable_ = nullptr;
    QLineEdit *borrowBookId_ = nullptr;
    QLineEdit *borrowerId_ = nullptr;
    QTableWidget *loansTable_ = nullptr;
    QLineEdit *searchQuery_ = nullptr;
    QTableWidget *searchTable_ = nullptr;
    QLabel *systemBadge_ = nullptr;
    QLabel *bookCountValue_ = nullptr;
    QLabel *availableCountValue_ = nullptr;
    QLabel *activeLoansValue_ = nullptr;
    QLabel *indexedBooksValue_ = nullptr;
    QTabWidget *tabs_ = nullptr;
    ProcessGroupController processGroup_;
    QSpinBox *workerCount_ = nullptr;
};

#endif
