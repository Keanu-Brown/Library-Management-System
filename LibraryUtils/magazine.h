// LibraryUtils/magazine.h
// Derived class Magazine.

#ifndef MAGAZINE_H
#define MAGAZINE_H

#include "libraryitem.h"

class Magazine : public LibraryItem {
public:
    void setIssueNumber(int issueNumber) { m_issueNumber = issueNumber; }
    int getIssueNumber() const { return m_issueNumber; }

    // Overriding the virtual function.
    QString displayInfo() const override {
        return QString("ID: %1, Title: %2, Author: %3, Issue: %4, Status: %5")
            .arg(m_id)
            .arg(m_title)
            .arg(m_author)
            .arg(m_issueNumber)
            .arg(isBorrowed() ? "Borrowed" : "Available");
    }

    QString getType() const override {
        return "Magazine";
    }

private:
    int m_issueNumber;
};

#endif // MAGAZINE_H
