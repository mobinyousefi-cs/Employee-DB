# Employee Database Management with File System

## Overview

The **Employee Database Management System** is a fully modular C project designed to manage employee records using a persistent binary file. It enables adding, listing, searching, updating, and logically deleting employee records through an interactive command‑line interface.

This project demonstrates professional‑grade C programming practices including:

* Modular architecture (`src/`, `include/`)
* Binary file handling (append, update, logical delete)
* Robust input validation
* Clean separation of concerns
* Fully documented headers following Mobin Yousefi’s template
* Maintainable, scalable design suitable for academic and industry use

---

## Features

### Core Functionalities

* Add new employees
* List all active employees in tabular format
* Search employees by ID
* Update employee information
* Logical deletion of employees
* Case‑insensitive search within employee names

### Technical Features

* File‑based persistent storage (`employees.db`)
* Binary flat‑file backend for portability
* Strong validation for numeric and string inputs
* Modular codebase with clean layering:

  * `employee.*` – data model + print utilities
  * `db.*` – binary storage CRUD
  * `menu.*` – CLI interface
  * `utils.*` – input utilities
  * `main.c` – entry point

---

## Project Structure

```
Employee-DB/
├── Makefile
├── include/
│   ├── employee.h
│   ├── db.h
│   ├── menu.h
│   └── utils.h
├── src/
│   ├── main.c
│   ├── employee.c
│   ├── db.c
│   ├── menu.c
│   └── utils.c
└── employees.db (generated after first run)
```

---

## Build Instructions

### Requirements

* GCC or Clang with C11 support
* Make

### To Build

```bash
make
```

The executable `employee_db` will be created.

### To Run

```bash
./employee_db
```

### To Clean Build Artifacts

```bash
make clean
```

---

## Usage Preview

### Menu Options

```
==========================================================
  Employee Database Management System
==========================================================
[1] Add new employee
[2] List all employees
[3] Find employee by ID
[4] Update employee
[5] Delete employee
[6] Search employees by name
[0] Exit
----------------------------------------------------------
```

### Example: Adding a New Employee

```
-- Add New Employee --
Name: John Doe
Department: Engineering
Role: Backend Developer
Salary: 8500
Year of joining (e.g., 2025): 2023
Month of joining (1-12): 7
Day of joining (1-31): 15

Employee added successfully with ID 1.
```

---

## File Format Details

Employee records are stored in a binary file `employees.db` as serialized `Employee` structures.

* Updates overwrite records in‑place.
* Deletion marks `is_active = 0`.
* Listing and search operations skip inactive records.

This approach allows fast, portable, and simple persistent storage suitable for academic projects.

---

## Extendability

This project can be expanded with:

* CSV import/export
* Sorting options
* JSON storage backend
* Password‑protected admin access
* Networking module for distributed employee management
* GUI front‑end (GTK+, Qt)

If you want to develop any of these, I can generate the full code immediately.

---

## License

This project is released under the **MIT License**.

(c) 2025 Mobin Yousefi (GitHub: github.com/mobinyousefi-cs)
