// LibraryUtils/book.h
// Derived class Book.

#ifndef BOOK_H
#define BOOK_H

#include "libraryitem.h"

class Book : public LibraryItem {
public:
    void setGenre(const QString& genre) { m_genre = genre; }
    QString getGenre() const { return m_genre; }

    // Overriding the virtual function.
    QString displayInfo() const override {
        return QString("ID: %1, Title: %2, Author: %3, Genre: %4, Status: %5")
            .arg(m_id)
            .arg(m_title)
            .arg(m_author)
            .arg(m_genre)
            .arg(isBorrowed() ? "Borrowed" : "Available");
    }

    QString getType() const override {
        return "Book";
    }

private:
    QString m_genre;
};

#endif // BOOK_H
