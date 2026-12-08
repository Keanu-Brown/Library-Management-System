// LibraryUtils/libraryitem.h
// Base class LibraryItem with virtual functions for polymorphism.

#ifndef LIBRARYITEM_H
#define LIBRARYITEM_H

#include <QString>

class LibraryItem {
public:
    // Using a virtual destructor is crucial for a base class in a polymorphic hierarchy.
    virtual ~LibraryItem() {}

    // Encapsulation with getters and setters.
    void setTitle(const QString& title) { m_title = title; }
    QString getTitle() const { return m_title; }

    void setAuthor(const QString& author) { m_author = author; }
    QString getAuthor() const { return m_author; }

    void setId(int id) { m_id = id; }
    int getId() const { return m_id; }

    void setBorrowed(bool borrowed) { m_isBorrowed = borrowed; }
    bool isBorrowed() const { return m_isBorrowed; }

    // Polymorphism with a virtual function.
    // This will be overridden by derived classes to display specific info.
    virtual QString displayInfo() const = 0;

    // Helper virtual function to identify the type for saving/loading.
    virtual QString getType() const = 0;

protected:
    // Member variables are private/protected.
    QString m_title;
    QString m_author;
    int m_id;
    bool m_isBorrowed = false;
};

#endif // LIBRARYITEM_H
