/*
 * ===========================================================
 *  Project:    Employee Database Management with File System
 *  File:       db.c
 *  Author:     Mobin Yousefi (GitHub: github.com/mobinyousefi-cs)
 *  Created:    2025-12-06
 *  Updated:    2025-12-06
 *  License:    MIT License (see LICENSE file for details)
 * ===========================================================
 *
 *  Description:
 *      Implementation of a simple file-backed employee
 *      database using a binary flat-file format.
 *
 * ===========================================================
 */

#include "db.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static FILE *db_open(const char *mode)
{
    FILE *fp = fopen(EMP_DB_FILE, mode);

    if (!fp && (strchr(mode, 'w') || strchr(mode, 'a') || strchr(mode, '+')))
    {
        /* Attempt to create the database file if it does not exist */
        fp = fopen(EMP_DB_FILE, "w+b");
    }

    return fp;
}

bool db_add_employee(const Employee *emp)
{
    FILE *fp;

    if (!emp)
    {
        return false;
    }

    fp = db_open("ab");
    if (!fp)
    {
        return false;
    }

    if (fwrite(emp, sizeof(Employee), 1, fp) != 1)
    {
        fclose(fp);
        return false;
    }

    fclose(fp);
    return true;
}

bool db_get_employee_by_id(int id, Employee *out_emp)
{
    FILE *fp = db_open("rb");
    Employee tmp;

    if (!fp)
    {
        return false;
    }

    while (fread(&tmp, sizeof(Employee), 1, fp) == 1)
    {
        if (tmp.id == id && tmp.is_active)
        {
            if (out_emp)
            {
                *out_emp = tmp;
            }
            fclose(fp);
            return true;
        }
    }

    fclose(fp);
    return false;
}

bool db_update_employee(const Employee *emp)
{
    FILE *fp;
    Employee tmp;

    if (!emp)
    {
        return false;
    }

    fp = db_open("r+b");
    if (!fp)
    {
        return false;
    }

    while (fread(&tmp, sizeof(Employee), 1, fp) == 1)
    {
        if (tmp.id == emp->id && tmp.is_active)
        {
            /* Seek back one record and overwrite */
            if (fseek(fp, -(long)sizeof(Employee), SEEK_CUR) != 0)
            {
                fclose(fp);
                return false;
            }

            if (fwrite(emp, sizeof(Employee), 1, fp) != 1)
            {
                fclose(fp);
                return false;
            }

            fclose(fp);
            return true;
        }
    }

    fclose(fp);
    return false;
}

bool db_delete_employee(int id)
{
    FILE *fp = db_open("r+b");
    Employee tmp;

    if (!fp)
    {
        return false;
    }

    while (fread(&tmp, sizeof(Employee), 1, fp) == 1)
    {
        if (tmp.id == id && tmp.is_active)
        {
            tmp.is_active = 0;

            if (fseek(fp, -(long)sizeof(Employee), SEEK_CUR) != 0)
            {
                fclose(fp);
                return false;
            }

            if (fwrite(&tmp, sizeof(Employee), 1, fp) != 1)
            {
                fclose(fp);
                return false;
            }

            fclose(fp);
            return true;
        }
    }

    fclose(fp);
    return false;
}

bool db_for_each_employee(EmployeeCallback callback, void *user_data)
{
    FILE *fp = db_open("rb");
    Employee tmp;

    if (!fp)
    {
        return false;
    }

    while (fread(&tmp, sizeof(Employee), 1, fp) == 1)
    {
        if (!tmp.is_active)
        {
            continue;
        }

        if (callback)
        {
            callback(&tmp, user_data);
        }
    }

    fclose(fp);
    return true;
}

int db_next_employee_id(void)
{
    FILE *fp = db_open("rb");
    Employee tmp;
    int max_id = 0;

    if (!fp)
    {
        return 1; /* First identifier */
    }

    while (fread(&tmp, sizeof(Employee), 1, fp) == 1)
    {
        if (tmp.id > max_id)
        {
            max_id = tmp.id;
        }
    }

    fclose(fp);

    return max_id + 1;
}
