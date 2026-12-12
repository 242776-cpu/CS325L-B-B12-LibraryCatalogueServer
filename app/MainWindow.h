#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>

class QTabWidget;
class QWidget;

class MainWindow final : public QMainWindow
{
public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    QWidget *createCatalogueTab();
    QWidget *createCirculationTab();
    QWidget *createSearchTab();
    QWidget *createControlTab();
    QWidget *createModuleCard(const QString &title,
                              const QString &owner,
                              const QString &description,
                              const QString &status);

    QTabWidget *tabs_;
};

#endif // MAINWINDOW_H
