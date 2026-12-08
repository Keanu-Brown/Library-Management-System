// LibraryUtils/filehandler.h
// Part of the custom library for data persistence.

#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include <QString>
#include <QList>
#include "libraryitem.h"

class FileHandler {
public:
    FileHandler(const QString& filename);

    // Load all items from the file.
    QList<LibraryItem*> loadItems();

    // Save all items to the file.
    bool saveItems(const QList<LibraryItem*>& items);

private:
    QString m_filename;
};

#endif // FILEHANDLER_H
