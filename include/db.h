/*
 * ===========================================================
 *  Project:    Employee Database Management with File System
 *  File:       db.h
 *  Author:     Mobin Yousefi (GitHub: github.com/mobinyousefi-cs)
 *  Created:    2025-12-06
 *  Updated:    2025-12-06
 *  License:    MIT License (see LICENSE file for details)
 * ===========================================================
 *
 *  Description:
 *      Public API for the employee database layer, responsible
 *      for persisting Employee records to disk via a binary
 *      file and supporting CRUD-style operations.
 *
 *  Usage:
 *      #include "db.h"
 *
 *  Notes:
 *      - The database is implemented as an append-friendly
 *        binary file to keep the implementation simple and
 *        portable across platforms.
 *
 * ===========================================================
 */

#ifndef DB_H
#define DB_H

#include <stdbool.h>

#include "employee.h"

#define EMP_DB_FILE "employees.db"

typedef void (*EmployeeCallback)(const Employee *emp, void *user_data);

/* CRUD operations */
bool db_add_employee(const Employee *emp);
bool db_get_employee_by_id(int id, Employee *out_emp);
bool db_update_employee(const Employee *emp);
bool db_delete_employee(int id);

/* Iteration over all active employees */
bool db_for_each_employee(EmployeeCallback callback, void *user_data);

/* Utility: compute the next available employee ID */
int db_next_employee_id(void);

#endif /* DB_H */
