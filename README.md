# Library Management System

## 📚 Project Overview

A comprehensive library management system developed in C++ as part of the Object-Oriented Programming (POO) course. This application provides complete functionality for managing library operations, including items, readers, loans, and reservations.

## 👥 Authors

- **Joel Martins** - PV28262
- **Hugo Freitas** - PV23018
- **Tiago Xu** - PVXXXXX

## 🎓 Academic Information

- **Course:** Object-Oriented Programming (P.O.O)
- **Institution:** ESTGV
- **Academic Year:** 2024/2025
- **Semester:** 1

## 🎯 Features

### Core Functionality

- **Item Management**: Add, remove, search, and update library items
- **Reader Management**: Register and manage library users with different types (Student, Teacher, Senior)
- **Loan System**: Handle item checkouts with automatic date tracking and fine calculation
- **Reservation System**: Allow users to reserve items that are currently unavailable
- **User Authentication**: Login system for library access control

### Item Types

- **Books**: Including specialized categories:
  - Educational books
  - Science fiction books
  - Scientific books
- **Magazines**: Periodic publications
- **Newspapers**: Daily publications

### Reader Types

- **Student**: Standard student library privileges
- **Teacher**: Enhanced borrowing capabilities
- **Senior**: Senior citizen access with special considerations

## 🏗️ Architecture

### Object-Oriented Design

The project implements key OOP concepts:

- **Inheritance**: Item hierarchy (Book, Magazine, Newspaper) and Reader hierarchy (Student, Teacher, Senior)
- **Polymorphism**: Virtual methods for specialized behavior
- **Encapsulation**: Protected data members with public interfaces
- **Generic Programming**: Template-based generic list implementation (`G_List`)

### Class Structure

```
Library (Main class)
├── Item (Base class for all library items)
│   ├── Book
│   │   ├── Educational
│   │   ├── SciFi
│   │   └── Scientific
│   ├── Magazine
│   └── Newspaper
├── Reader (Base class for library users)
│   ├── Student
│   ├── Teacher
│   └── Senior
├── Loan (Manages borrowing transactions)
├── Reservation (Manages item reservations)
└── Settings (Configuration management)
```

## 📁 Project Structure

```
28262_23018_22693_projeto_poo_24_25/
├── poo_project/                    # Main project directory
│   ├── poo_project.sln            # Visual Studio solution file
│   ├── poo_project.vcxproj        # Visual Studio project file
│   ├── menu.cpp                    # Main menu implementation
│   └── files/
│       ├── header/                 # Header files (.h)
│       │   ├── library.h
│       │   ├── item.h
│       │   ├── book.h
│       │   ├── educational.h
│       │   ├── scifi.h
│       │   ├── scientific.h
│       │   ├── magazine.h
│       │   ├── newspaper.h
│       │   ├── reader.h
│       │   ├── student.h
│       │   ├── teacher.h
│       │   ├── senior.h
│       │   ├── loan.h
│       │   ├── reservation.h
│       │   ├── settings.h
│       │   ├── gen_list.h
│       │   ├── common.h
│       │   └── usefull.h
│       ├── source/                 # Implementation files (.cpp)
│       │   ├── main.cpp
│       │   ├── library.cpp
│       │   ├── item.cpp
│       │   ├── book.cpp
│       │   └── ... (corresponding .cpp files)
│       └── database/               # Data persistence files
│           ├── books.txt
│           ├── loans.txt
│           ├── reades.txt
│           └── settings.txt
└── doxy/                           # Doxygen documentation
    ├── html/
    ├── latex/
    └── xml/
```

## 🛠️ Technologies

- **Language:** C++
- **Build System:** MSBuild (Visual Studio)
- **Platform:** Windows
- **Toolset:** Visual Studio 2022 (v143)
- **Target:** Windows 10 SDK
- **Documentation:** Doxygen

## 🚀 Getting Started

### Prerequisites

- Visual Studio 2022 or later
- Windows 10 SDK
- MSBuild tools

### Building the Project

1. **Clone the repository:**

   ```bash
   git clone https://github.com/joel-portfolio/POO-PROJECT.git
   ```

2. **Open the solution:**
   Open `poo_project/poo_project.sln` in Visual Studio

3. **Build the project:**

   - Using Visual Studio: Press `Ctrl+Shift+B` or select Build → Build Solution
   - Using command line:
     ```cmd
     msbuild poo_project/poo_project.sln /p:Configuration=Release
     ```

4. **Run the application:**
   - Press `F5` in Visual Studio, or
   - Execute the generated `.exe` file from the output directory

### Running from Command Line

```cmd
cd poo_project
msbuild /property:GenerateFullPaths=true /t:build /consoleloggerparameters:NoSummary
```

## 📖 Documentation

The project includes comprehensive Doxygen documentation:

- **HTML Documentation:** Available in `doxy/html/`
- **LaTeX Documentation:** Available in `doxy/latex/`
- **XML Documentation:** Available in `doxy/xml/`

To view the documentation, open `doxy/html/index.html` in your web browser.

## 💾 Data Persistence

The system uses text-based file storage for data persistence:

- `books.txt` - Library items database
- `loans.txt` - Active and historical loans
- `reades.txt` - Registered readers
- `settings.txt` - System configuration and preferences

## 🔧 Key Components

### Generic List (`G_List`)

A template-based generic list implementation that provides dynamic collection management for all entity types.

### Settings System

Configurable parameters for:

- Loan duration limits
- Fine calculation rates (€0.50 per day)
- Item-specific rules

### Date Management (`Date` class)

Handles all date-related operations including:

- Publication dates
- Loan start and end dates
- Automatic fine calculation based on overdue periods

## 📝 Usage Example

The application provides an interactive menu system for:

1. Item management (add, remove, search, update)
2. Reader registration and management
3. Processing loans and returns
4. Managing reservations
5. Viewing reports and statistics

## 🤝 Contributing

This is an academic project. For any questions or suggestions, please contact the authors.

## 📄 License

This project is part of an academic assignment at ESTGV.

## 📧 Contact

- **Joel Martins** - PV28262
- **Repository:** [github.com/joel-portfolio/POO-PROJECT](https://github.com/joel-portfolio/POO-PROJECT)

---

_Project developed for the Object-Oriented Programming course at ESTGV, 2024/2025_
