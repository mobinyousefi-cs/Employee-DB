/*
 * ===========================================================
 *  Project:    Employee Database Management with File System
 *  File:       employee.c
 *  Author:     Mobin Yousefi (GitHub: github.com/mobinyousefi-cs)
 *  Created:    2025-12-06
 *  Updated:    2025-12-06
 *  License:    MIT License (see LICENSE file for details)
 * ===========================================================
 *
 *  Description:
 *      Implementation of pretty-print helpers for Employee
 *      records.
 *
 *  Usage:
 *      #include "employee.h"
 *
 * ===========================================================
 */

#include "employee.h"

#include <stdio.h>

static void print_date(const Date *d, FILE *stream)
{
    if (!d)
    {
        fprintf(stream, "N/A");
        return;
    }

    fprintf(stream, "%04d-%02d-%02d", d->year, d->month, d->day);
}

void employee_print(const Employee *emp, FILE *stream)
{
    if (!emp)
    {
        fprintf(stream, "<null employee>\n");
        return;
    }

    fprintf(stream, "Employee ID   : %d\n", emp->id);
    fprintf(stream, "Name          : %s\n", emp->name);
    fprintf(stream, "Department    : %s\n", emp->department);
    fprintf(stream, "Role          : %s\n", emp->role);
    fprintf(stream, "Salary        : %.2f\n", emp->salary);
    fprintf(stream, "Date joined   : ");
    print_date(&emp->date_of_joining, stream);
    fprintf(stream, "\n");
    fprintf(stream, "Status        : %s\n", emp->is_active ? "Active" : "Inactive");
}

void employee_print_table_header(FILE *stream)
{
    fprintf(stream,
            "%-5s | %-20s | %-15s | %-15s | %-10s | %-10s | %-8s\n",
            "ID", "Name", "Department", "Role", "Salary", "Joined", "Status");
    fprintf(stream,
            "-----+----------------------+-----------------+-----------------+------------+------------+----------\n");
}

void employee_print_table_row(const Employee *emp, FILE *stream)
{
    char date_buf[11];

    if (!emp)
    {
        return;
    }

    /* Format date as YYYY-MM-DD */
    snprintf(date_buf, sizeof(date_buf), "%04d-%02d-%02d",
             emp->date_of_joining.year,
             emp->date_of_joining.month,
             emp->date_of_joining.day);

    fprintf(stream,
            "%-5d | %-20s | %-15s | %-15s | %10.2f | %-10s | %-8s\n",
            emp->id,
            emp->name,
            emp->department,
            emp->role,
            emp->salary,
            date_buf,
            emp->is_active ? "Active" : "Inactive");
}
