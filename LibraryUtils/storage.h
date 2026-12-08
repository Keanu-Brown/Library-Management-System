// LibraryUtils/storage.h
// Requirement 4: Generic template class for storage.

#ifndef STORAGE_H
#define STORAGE_H

#include <QList>
#include <QString>
#include "libraryitem.h" // Needed for the search function's logic

template <typename T>
class Storage {
public:
    // Destructor to clean up dynamically allocated items.
    ~Storage() {
        qDeleteAll(m_items);
    }

    void addItem(T item) {
        m_items.append(item);
    }

    void removeItem(T item) {
        m_items.removeAll(item);
        delete item; // Free the memory
    }

    // A simple search that returns a list of matching items.
    QList<T> findByTitle(const QString& title) const {
        QList<T> results;
        for (T item : m_items) {
            if (item->getTitle().contains(title, Qt::CaseInsensitive)) {
                results.append(item);
            }
        }
        return results;
    }

    const QList<T>& getAllItems() const {
        return m_items;
    }

    // Allows modification of the internal list, e.g., for sorting.
    QList<T>& getMutableItems() {
        return m_items;
    }

private:
    // Using QList to store items.
    QList<T> m_items;
};

#endif // STORAGE_H
