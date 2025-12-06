/*
 * ===========================================================
 *  Project:    Employee Database Management with File System
 *  File:       menu.c
 *  Author:     Mobin Yousefi (GitHub: github.com/mobinyousefi-cs)
 *  Created:    2025-12-06
 *  Updated:    2025-12-06
 *  License:    MIT License (see LICENSE file for details)
 * ===========================================================
 *
 *  Description:
 *      Implementation of the interactive command-line menu
 *      for managing employees.
 *
 * ===========================================================
 */

#include "menu.h"

#include "db.h"
#include "employee.h"
#include "utils.h"

#include <stdio.h>
#include <string.h>

static void menu_print_banner(void)
{
    printf("==========================================================\n");
    printf("  Employee Database Management System\n");
    printf("==========================================================\n");
}

static void menu_print_options(void)
{
    printf("\n");
    printf("[1] Add new employee\n");
    printf("[2] List all employees\n");
    printf("[3] Find employee by ID\n");
    printf("[4] Update employee\n");
    printf("[5] Delete employee\n");
    printf("[6] Search employees by name\n");
    printf("[0] Exit\n");
    printf("----------------------------------------------------------\n");
}

static void handle_add_employee(void)
{
    Employee emp;

    memset(&emp, 0, sizeof(emp));

    emp.id = db_next_employee_id();
    emp.is_active = 1;

    printf("\n-- Add New Employee --\n");

    utils_read_string("Name: ", emp.name, sizeof(emp.name));
    utils_read_string("Department: ", emp.department, sizeof(emp.department));
    utils_read_string("Role: ", emp.role, sizeof(emp.role));
    emp.salary = utils_read_double("Salary: ", 0.0, 1e9);

    emp.date_of_joining.year = utils_read_int("Year of joining (e.g., 2025): ", 1900, 3000);
    emp.date_of_joining.month = utils_read_int("Month of joining (1-12): ", 1, 12);
    emp.date_of_joining.day = utils_read_int("Day of joining (1-31): ", 1, 31);

    if (db_add_employee(&emp))
    {
        printf("\nEmployee added successfully with ID %d.\n", emp.id);
    }
    else
    {
        printf("\n[Error] Failed to add employee.\n");
    }

    utils_press_enter_to_continue();
}

static void list_callback(const Employee *emp, void *user_data)
{
    (void)user_data;
    employee_print_table_row(emp, stdout);
}

static void handle_list_employees(void)
{
    printf("\n-- Employee List --\n");

    employee_print_table_header(stdout);

    if (!db_for_each_employee(list_callback, NULL))
    {
        printf("[Error] Failed to read from employee database.\n");
    }

    utils_press_enter_to_continue();
}

static void handle_find_employee(void)
{
    int id;
    Employee emp;

    printf("\n-- Find Employee by ID --\n");
    id = utils_read_int("Enter employee ID: ", 1, 1e9);

    if (db_get_employee_by_id(id, &emp))
    {
        printf("\nEmployee found:\n");
        employee_print(&emp, stdout);
    }
    else
    {
        printf("\nNo active employee found with ID %d.\n", id);
    }

    utils_press_enter_to_continue();
}

static void handle_update_employee(void)
{
    int id;
    Employee emp;

    printf("\n-- Update Employee --\n");
    id = utils_read_int("Enter employee ID to update: ", 1, 1e9);

    if (!db_get_employee_by_id(id, &emp))
    {
        printf("\nNo active employee found with ID %d.\n", id);
        utils_press_enter_to_continue();
        return;
    }

    printf("\nCurrent data:\n");
    employee_print(&emp, stdout);

    printf("\nEnter new values (leave blank to keep current values).\n");

    /* For simplicity we always require non-empty fields here; in a
     * production system we would allow blank to mean "no change". */

    utils_read_string("New name: ", emp.name, sizeof(emp.name));
    utils_read_string("New department: ", emp.department, sizeof(emp.department));
    utils_read_string("New role: ", emp.role, sizeof(emp.role));
    emp.salary = utils_read_double("New salary: ", 0.0, 1e9);

    emp.date_of_joining.year = utils_read_int("New year of joining (e.g., 2025): ", 1900, 3000);
    emp.date_of_joining.month = utils_read_int("New month of joining (1-12): ", 1, 12);
    emp.date_of_joining.day = utils_read_int("New day of joining (1-31): ", 1, 31);

    if (db_update_employee(&emp))
    {
        printf("\nEmployee %d updated successfully.\n", emp.id);
    }
    else
    {
        printf("\n[Error] Failed to update employee.\n");
    }

    utils_press_enter_to_continue();
}

static void handle_delete_employee(void)
{
    int id;

    printf("\n-- Delete Employee --\n");
    id = utils_read_int("Enter employee ID to delete: ", 1, 1e9);

    if (db_delete_employee(id))
    {
        printf("\nEmployee %d marked as inactive (deleted).\n", id);
    }
    else
    {
        printf("\nNo active employee found with ID %d, or deletion failed.\n", id);
    }

    utils_press_enter_to_continue();
}

struct search_ctx
{
    char query[EMPLOYEE_NAME_MAX];
    int  matches;
};

static void search_callback(const Employee *emp, void *user_data)
{
    struct search_ctx *ctx = (struct search_ctx *)user_data;

    if (!ctx)
    {
        return;
    }

    if (utils_str_icontains(emp->name, ctx->query))
    {
        employee_print_table_row(emp, stdout);
        ctx->matches++;
    }
}

static void handle_search_by_name(void)
{
    struct search_ctx ctx;

    memset(&ctx, 0, sizeof(ctx));

    printf("\n-- Search Employees by Name --\n");
    utils_read_string("Enter name fragment to search: ", ctx.query, sizeof(ctx.query));

    employee_print_table_header(stdout);

    if (!db_for_each_employee(search_callback, &ctx))
    {
        printf("[Error] Failed to read from employee database.\n");
    }
    else if (ctx.matches == 0)
    {
        printf("No employees found matching '%s'.\n", ctx.query);
    }

    utils_press_enter_to_continue();
}

void menu_run(void)
{
    int choice;
    int running = 1;

    while (running)
    {
        menu_print_banner();
        menu_print_options();

        choice = utils_read_int("Select an option: ", 0, 6);

        switch (choice)
        {
            case 1:
                handle_add_employee();
                break;
            case 2:
                handle_list_employees();
                break;
            case 3:
                handle_find_employee();
                break;
            case 4:
                handle_update_employee();
                break;
            case 5:
                handle_delete_employee();
                break;
            case 6:
                handle_search_by_name();
                break;
            case 0:
                running = 0;
                printf("\nExiting Employee Database Management System.\n");
                break;
            default:
                printf("\nUnknown option. Please try again.\n");
                break;
        }
    }
}
