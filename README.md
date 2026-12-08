# Library Management System (LMS)

A modular C++11 and Qt Widgets desktop application designed to manage a library catalog of books and magazines. The application separates its graphical user interface from its core domain logic using a multi-project Qt `subdirs` architecture, featuring polymorphic item modeling, a generic template-based storage container, real-time filtering, sorting, and flat-file persistence.

---

## Technical Overview

The system provides librarians and users with a clean tabbed desktop interface (`QMainWindow`) to register new library media, inspect catalog availability, filter entries dynamically, and manage borrowing lifecycles. Under the hood, the GUI executable links against a reusable static library (`LibraryUtils`) that encapsulates object-oriented data models, memory management, and file serialization.

### Core Architecture & Features

- **Multi-Subproject Qt Workspace**: Decouples the presentation layer (`LibraryApp`) from business logic and data utilities (`LibraryUtils` compiled as a static library).
- **Polymorphic Catalog Modeling**: Supports distinct media types (`Book` and `Magazine`) inheriting from an abstract `LibraryItem` base class, dynamically adapting input forms and table details to each item type.
- **Generic Memory-Safe Storage**: Uses a custom `Storage<T>` template wrapper around `QList<T>` with automatic heap cleanup (`qDeleteAll`) upon destruction.
- **Circulation & Lifecycle Management**: Tracks `Available` vs. `Borrowed` states with visual color indicators, validation guards against duplicate borrowing or returning, and immediate disk synchronization.
- **Real-Time Search & Sorting**: Case-insensitive live filtering across titles and authors, alongside menu actions to sort the catalog alphabetically by Title or numerically by ID.
- **Persistent Flat-File Storage**: Serializes and deserializes catalog records to `library_data.txt` using semicolon-delimited text streams (`QFile` and `QTextStream`).

---

## Architecture & Project Structure

```text
LibraryManagementSystem/
├── LibraryManagementSystem.pro   # Top-level Qt subdirs workspace configuration
├── LibraryApp/                   # GUI executable subproject
│   ├── LibraryApp.pro            # Application build & static library linking config
│   ├── main.cpp                  # QApplication entry point
│   ├── mainwindow.h              # MainWindow class declarations & slots
│   ├── mainwindow.cpp            # UI logic, event handlers & table synchronization
│   └── mainwindow.ui             # Qt Designer form layout
└── LibraryUtils/                 # Core domain & utility static library
    ├── LibraryUtils.pro          # Static library build configuration (staticlib)
    ├── libraryitem.h             # Abstract base class with pure virtual methods
    ├── book.h                    # Derived Book class (adds Genre attribute)
    ├── magazine.h                # Derived Magazine class (adds Issue Number attribute)
    ├── storage.h                 # Generic Storage<T> template container
    ├── filehandler.h             # FileHandler interface for persistence
    ├── filehandler.cpp           # Semicolon-delimited file I/O implementation
    ├── libraryutils.h            # Library utility declarations
    └── libraryutils.cpp          # Library utility definitions
```

---

## Object-Oriented Design & Data Structures

### 1. Inheritance & Polymorphism (`LibraryItem`)
- **`LibraryItem` (`libraryitem.h`)**: Defines shared encapsulated attributes (`m_id`, `m_title`, `m_author`, `m_isBorrowed`), a virtual destructor, and pure virtual functions (`displayInfo() const = 0` and `getType() const = 0`).
- **`Book` (`book.h`)**: Extends `LibraryItem` with `m_genre` (`QString`) and overrides `getType()` to return `"Book"`.
- **`Magazine` (`magazine.h`)**: Extends `LibraryItem` with `m_issueNumber` (`int`) and overrides `getType()` to return `"Magazine"`.
- **Runtime Type Resolution**: `MainWindow::updateLibraryView()` uses `dynamic_cast` to render type-specific metadata (`Genre: ...` vs. `Issue: ...`) in the catalog table.

### 2. Generic Storage Container (`Storage<T>`)
- **`Storage<LibraryItem*>` (`storage.h`)**: Wraps `QList<T>` to provide a clean interface for adding (`addItem`), removing (`removeItem`), searching (`findByTitle`), read-only inspection (`getAllItems`), and mutable access (`getMutableItems`) for in-place `std::sort` operations.

### 3. Data Persistence Format (`FileHandler`)
Records are stored in `library_data.txt` using one semicolon-delimited line per item:
```text
Type;ID;Title;Author;IsBorrowed;ExtraAttribute
```
Example:
```text
Book;1;The Way of Kings;Brandon Sanderson;0;Epic Fantasy
Magazine;2;National Geographic;Editorial Team;1;142
```

---

## Getting Started

### Prerequisites

- **C++ Compiler**: A C++11 (or newer) compatible compiler (`g++`, `clang++`, or MSVC).
- **Qt Framework**: Qt 5 or Qt 6 (`core`, `gui`, and `widgets` modules) with `qmake`.

### Building & Running via Qt Creator

1. Open `LibraryManagementSystem.pro` in **Qt Creator**.
2. Select your desktop build kit (e.g., Desktop Qt MinGW / GCC / MSVC).
3. Click **Build > Build All** to compile `LibraryUtils` first and link it into `LibraryApp`.
4. Click **Run** to launch the desktop application.

### Building & Running via Command Line (`qmake`)

1. **Generate Makefiles and compile**:
   ```bash
   qmake LibraryManagementSystem.pro
   make
   ```
   *(On Windows with MSVC or MinGW, use `nmake` or `mingw32-make` instead of `make`.)*

2. **Run the application**:
   ```bash
   ./LibraryApp/LibraryApp
   ```