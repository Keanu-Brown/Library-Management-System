// LibraryApp/mainwindow.cpp
// Main window implementation.

#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "../LibraryUtils/book.h"
#include "../LibraryUtils/magazine.h"

#include <QMessageBox>
#include <algorithm> // For std::sort

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_fileHandler("library_data.txt") // Specify data file
{
    ui->setupUi(this);
    setupTable();
    loadData(); // Load data when the application starts
    updateLibraryView();

    // Initial state for the dynamic input label
    on_itemTypeComboBox_currentIndexChanged(0);
}

MainWindow::~MainWindow()
{
    // The Storage class destructor will handle deleting all LibraryItem pointers.
    delete ui;
}

void MainWindow::setupTable()
{
    // Display list in a QTableWidget
    ui->libraryTableWidget->setColumnCount(6);
    ui->libraryTableWidget->setHorizontalHeaderLabels({"ID", "Type", "Title", "Author", "Details", "Status"});
    ui->libraryTableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->libraryTableWidget->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->libraryTableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->libraryTableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void MainWindow::loadData()
{
    // Use the custom library to handle operations
    QList<LibraryItem*> items = m_fileHandler.loadItems();
    for (auto* item : items) {
        m_libraryStorage.addItem(item);
    }
}

void MainWindow::saveData()
{
    // Use the custom library to handle operations
    m_fileHandler.saveItems(m_libraryStorage.getAllItems());
}

int MainWindow::generateNewId()
{
    int maxId = 0;
    for (const auto* item : m_libraryStorage.getAllItems()) {
        if (item->getId() > maxId) {
            maxId = item->getId();
        }
    }
    return maxId + 1;
}

void MainWindow::updateLibraryView()
{
    ui->libraryTableWidget->setRowCount(0); // Clear the table
    const auto& items = m_libraryStorage.getAllItems();

    for (const auto* item : items) {
        int row = ui->libraryTableWidget->rowCount();
        ui->libraryTableWidget->insertRow(row);

        ui->libraryTableWidget->setItem(row, 0, new QTableWidgetItem(QString::number(item->getId())));
        ui->libraryTableWidget->setItem(row, 1, new QTableWidgetItem(item->getType()));
        ui->libraryTableWidget->setItem(row, 2, new QTableWidgetItem(item->getTitle()));
        ui->libraryTableWidget->setItem(row, 3, new QTableWidgetItem(item->getAuthor()));

        QString details;
        if (const Book* book = dynamic_cast<const Book*>(item)) {
            details = "Genre: " + book->getGenre();
        } else if (const Magazine* magazine = dynamic_cast<const Magazine*>(item)) {
            details = "Issue: " + QString::number(magazine->getIssueNumber());
        }
        ui->libraryTableWidget->setItem(row, 4, new QTableWidgetItem(details));

        QString status = item->isBorrowed() ? "Borrowed" : "Available";
        QTableWidgetItem* statusItem = new QTableWidgetItem(status);
        statusItem->setForeground(item->isBorrowed() ? Qt::red : Qt::darkGreen);
        ui->libraryTableWidget->setItem(row, 5, statusItem);
    }
}

void MainWindow::on_addItemButton_clicked()
{
    // Input fields to add books/magazines
    QString title = ui->titleLineEdit->text();
    QString author = ui->authorLineEdit->text();
    QString extraInfo = ui->extraInfoLineEdit->text();

    if (title.isEmpty() || author.isEmpty() || extraInfo.isEmpty()) {
        QMessageBox::warning(this, "Input Error", "All fields must be filled.");
        return;
    }

    LibraryItem* newItem = nullptr;
    int newId = generateNewId();

    if (ui->itemTypeComboBox->currentText() == "Book") {
        Book* book = new Book();
        book->setGenre(extraInfo);
        newItem = book;
    } else { // Magazine
        bool ok;
        int issueNumber = extraInfo.toInt(&ok);
        if (!ok) {
            QMessageBox::warning(this, "Input Error", "Issue Number must be a valid integer.");
            return;
        }
        Magazine* magazine = new Magazine();
        magazine->setIssueNumber(issueNumber);
        newItem = magazine;
    }

    newItem->setId(newId);
    newItem->setTitle(title);
    newItem->setAuthor(author);

    m_libraryStorage.addItem(newItem);
    saveData(); // Save new entries
    updateLibraryView();

    // Clear inputs
    ui->titleLineEdit->clear();
    ui->authorLineEdit->clear();
    ui->extraInfoLineEdit->clear();
}

void MainWindow::on_itemTypeComboBox_currentIndexChanged(int index)
{
    if (index == 0) { // Book
        ui->extraInfoLabel->setText("Genre");
        ui->extraInfoLineEdit->setPlaceholderText("e.g., Fantasy");
    } else { // Magazine
        ui->extraInfoLabel->setText("Issue Number");
        ui->extraInfoLineEdit->setPlaceholderText("e.g., 42");
    }
}

void MainWindow::on_searchLineEdit_textChanged(const QString &text)
{
    // Implement searching and filtering
    for (int i = 0; i < ui->libraryTableWidget->rowCount(); ++i) {
        bool match = false;
        for (int j = 2; j <= 3; ++j) { // Search in Title and Author columns
            QTableWidgetItem* item = ui->libraryTableWidget->item(i, j);
            if (item && item->text().contains(text, Qt::CaseInsensitive)) {
                match = true;
                break;
            }
        }
        ui->libraryTableWidget->setRowHidden(i, !match);
    }
}

void MainWindow::on_borrowButton_clicked()
{
    auto selectedItems = ui->libraryTableWidget->selectedItems();
    if (selectedItems.isEmpty()) {
        QMessageBox::information(this, "No Selection", "Please select an item to borrow.");
        return;
    }

    int row = selectedItems.first()->row();
    int id = ui->libraryTableWidget->item(row, 0)->text().toInt();

    for (auto* item : m_libraryStorage.getMutableItems()) {
        if (item->getId() == id) {
            if (item->isBorrowed()) {
                QMessageBox::warning(this, "Already Borrowed", "This item is already borrowed.");
            } else {
                item->setBorrowed(true);
                saveData();
                updateLibraryView();
                QMessageBox::information(this, "Success", "Item borrowed successfully.");
            }
            return;
        }
    }
}

void MainWindow::on_returnButton_clicked()
{
    auto selectedItems = ui->libraryTableWidget->selectedItems();
    if (selectedItems.isEmpty()) {
        QMessageBox::information(this, "No Selection", "Please select an item to return.");
        return;
    }

    int row = selectedItems.first()->row();
    int id = ui->libraryTableWidget->item(row, 0)->text().toInt();

    for (auto* item : m_libraryStorage.getMutableItems()) {
        if (item->getId() == id) {
            if (!item->isBorrowed()) {
                QMessageBox::warning(this, "Not Borrowed", "This item is not currently borrowed.");
            } else {
                item->setBorrowed(false);
                saveData();
                updateLibraryView();
                QMessageBox::information(this, "Success", "Item returned successfully.");
            }
            return;
        }
    }
}

// Implement sorting operations
void MainWindow::on_actionSortByTitle_triggered()
{
    auto& items = m_libraryStorage.getMutableItems();
    std::sort(items.begin(), items.end(), [](LibraryItem* a, LibraryItem* b) {
        return a->getTitle().toLower() < b->getTitle().toLower();
    });
    updateLibraryView();
}

void MainWindow::on_actionSortByID_triggered()
{
    auto& items = m_libraryStorage.getMutableItems();
    std::sort(items.begin(), items.end(), [](LibraryItem* a, LibraryItem* b) {
        return a->getId() < b->getId();
    });
    updateLibraryView();
}
