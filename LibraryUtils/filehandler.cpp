// LibraryUtils/filehandler.cpp
// Implementation of file I/O.

#include "filehandler.h"
#include "book.h"
#include "magazine.h"
#include <QFile>
#include <QTextStream>
#include <QDebug>

FileHandler::FileHandler(const QString& filename) : m_filename(filename) {}

QList<LibraryItem*> FileHandler::loadItems() {
    QList<LibraryItem*> items;
    QFile file(m_filename);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Could not open file for reading:" << m_filename;
        return items;
    }

    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine();
        QStringList parts = line.split(';');
        if (parts.size() < 5) continue; // Skip malformed lines

        QString type = parts[0];
        LibraryItem* item = nullptr;

        if (type == "Book" && parts.size() >= 6) {
            Book* book = new Book();
            book->setId(parts[1].toInt());
            book->setTitle(parts[2]);
            book->setAuthor(parts[3]);
            book->setBorrowed(parts[4].toInt() == 1);
            book->setGenre(parts[5]);
            item = book;
        } else if (type == "Magazine" && parts.size() >= 6) {
            Magazine* magazine = new Magazine();
            magazine->setId(parts[1].toInt());
            magazine->setTitle(parts[2]);
            magazine->setAuthor(parts[3]);
            magazine->setBorrowed(parts[4].toInt() == 1);
            magazine->setIssueNumber(parts[5].toInt());
            item = magazine;
        }

        if (item) {
            items.append(item);
        }
    }

    file.close();
    return items;
}

bool FileHandler::saveItems(const QList<LibraryItem*>& items) {
    QFile file(m_filename);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qWarning() << "Could not open file for writing:" << m_filename;
        return false;
    }

    QTextStream out(&file);
    for (const auto& item : items) {
        out << item->getType() << ";";
        out << item->getId() << ";";
        out << item->getTitle() << ";";
        out << item->getAuthor() << ";";
        out << (item->isBorrowed() ? "1" : "0") << ";";

        if (Book* book = dynamic_cast<Book*>(item)) {
            out << book->getGenre();
        } else if (Magazine* magazine = dynamic_cast<Magazine*>(item)) {
            out << magazine->getIssueNumber();
        }
        out << "\n";
    }

    file.close();
    return true;
}
