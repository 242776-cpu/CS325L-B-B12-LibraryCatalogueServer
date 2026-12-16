#ifndef MODULE1_CATALOGUE_WINDOW_H
#define MODULE1_CATALOGUE_WINDOW_H

#include "../catalogue/Catalogue.h"

#include <QMainWindow>

class QLineEdit;
class QTableWidget;

class CatalogueWindow : public QMainWindow {
public:
    explicit CatalogueWindow(QWidget* parent = nullptr);

private:
    library::catalogue::Catalogue catalogue_;
    QLineEdit* idInput_;
    QLineEdit* titleInput_;
    QLineEdit* authorInput_;
    QTableWidget* table_;

    void addBook();
    void updateBook();
    void deleteBook();
    void refreshTable();
    void loadSelectedRow(int row, int column);
};

#endif
