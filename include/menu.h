/*
 * ===========================================================
 *  Project:    Employee Database Management with File System
 *  File:       menu.h
 *  Author:     Mobin Yousefi (GitHub: github.com/mobinyousefi-cs)
 *  Created:    2025-12-06
 *  Updated:    2025-12-06
 *  License:    MIT License (see LICENSE file for details)
 * ===========================================================
 *
 *  Description:
 *      Interactive text-based menu interface for the Employee
 *      Database Management application.
 *
 *  Usage:
 *      #include "menu.h"
 *      int main(void) {
 *          menu_run();
 *          return 0;
 *      }
 *
 *  Notes:
 *      - The menu delegates persistence to the db module and
 *        user input handling to the utils module.
 *
 * ===========================================================
 */

#ifndef MENU_H
#define MENU_H

void menu_run(void);

#endif /* MENU_H */
