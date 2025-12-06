/*
 * ===========================================================
 *  Project:    Employee Database Management with File System
 *  File:       main.c
 *  Author:     Mobin Yousefi (GitHub: github.com/mobinyousefi-cs)
 *  Created:    2025-12-06
 *  Updated:    2025-12-06
 *  License:    MIT License (see LICENSE file for details)
 * ===========================================================
 *
 *  Description:
 *      Application entry point. Initializes the interactive
 *      menu loop for managing employee records.
 *
 *  Usage:
 *      ./employee_db
 *
 * ===========================================================
 */

#include <stdio.h>

#include "menu.h"

int main(void)
{
    printf("\nEmployee Database Management with File System\n");
    printf("(c) 2025 Mobin Yousefi - MIT License\n\n");

    menu_run();

    return 0;
}
