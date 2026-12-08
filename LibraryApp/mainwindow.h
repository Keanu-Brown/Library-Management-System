// LibraryApp/mainwindow.h
// Main window design header.

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "../LibraryUtils/storage.h" // Use of generic storage
#include "../LibraryUtils/libraryitem.h"
#include "../LibraryUtils/filehandler.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_addItemButton_clicked();
    void on_itemTypeComboBox_currentIndexChanged(int index);
    void on_searchLineEdit_textChanged(const QString &text);
    void on_borrowButton_clicked();
    void on_returnButton_clicked();
    void on_actionSortByTitle_triggered();
    void on_actionSortByID_triggered();


private:
    void setupTable();
    void updateLibraryView();
    void loadData();
    void saveData();
    int generateNewId();

    Ui::MainWindow *ui;

    // Demonstrate use of the generic Storage class
    Storage<LibraryItem*> m_libraryStorage;

    // Use of the custom library utility for file handling
    FileHandler m_fileHandler;
};
#endif // MAINWINDOW_H
