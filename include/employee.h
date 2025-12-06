/*
 * ===========================================================
 *  Project:    Employee Database Management with File System
 *  File:       employee.h
 *  Author:     Mobin Yousefi (GitHub: github.com/mobinyousefi-cs)
 *  Created:    2025-12-06
 *  Updated:    2025-12-06
 *  License:    MIT License (see LICENSE file for details)
 * ===========================================================
 *
 *  Description:
 *      Declarations for the Employee data model, including
 *      basic structures and pretty-print helper functions.
 *
 *  Usage:
 *      #include "employee.h"
 *
 *  Notes:
 *      - Employee records are persisted in a binary file by
 *        the database layer defined in db.h/db.c.
 *
 * ===========================================================
 */

#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include <stdio.h>
#include <stdbool.h>

#define EMPLOYEE_NAME_MAX 64
#define EMPLOYEE_DEPT_MAX 64
#define EMPLOYEE_ROLE_MAX 64

typedef struct
{
    int year;   /* e.g., 2025 */
    int month;  /* 1-12 */
    int day;    /* 1-31 */
} Date;

typedef struct
{
    int id;                                     /* Unique employee identifier */
    char name[EMPLOYEE_NAME_MAX];               /* Full name */
    char department[EMPLOYEE_DEPT_MAX];         /* Department name */
    char role[EMPLOYEE_ROLE_MAX];               /* Job title / role */
    double salary;                              /* Monthly salary */
    Date date_of_joining;                       /* Hire date */
    int is_active;                              /* 1 = active, 0 = logically deleted */
} Employee;

/* Pretty-print helpers */
void employee_print(const Employee *emp, FILE *stream);
void employee_print_table_header(FILE *stream);
void employee_print_table_row(const Employee *emp, FILE *stream);

#endif /* EMPLOYEE_H */
