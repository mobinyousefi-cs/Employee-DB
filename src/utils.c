/*
 * ===========================================================
 *  Project:    Employee Database Management with File System
 *  File:       utils.c
 *  Author:     Mobin Yousefi (GitHub: github.com/mobinyousefi-cs)
 *  Created:    2025-12-06
 *  Updated:    2025-12-06
 *  License:    MIT License (see LICENSE file for details)
 * ===========================================================
 *
 *  Description:
 *      Implementation of console input helpers and basic
 *      case-insensitive string utilities.
 *
 * ===========================================================
 */

#include "utils.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INPUT_BUFFER_SIZE 256

void utils_clear_input_buffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        /* discard */
    }
}

static void read_line(char *buffer, size_t buffer_size)
{
    if (!fgets(buffer, (int)buffer_size, stdin))
    {
        /* On error, ensure there is at least a terminator */
        if (buffer_size > 0)
        {
            buffer[0] = '\0';
        }
        return;
    }

    /* Strip trailing newline if present */
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n')
    {
        buffer[len - 1] = '\0';
    }
}

int utils_read_int(const char *prompt, int min_value, int max_value)
{
    char buf[INPUT_BUFFER_SIZE];
    char *endptr = NULL;
    long value;

    for (;;)
    {
        printf("%s", prompt);
        fflush(stdout);

        read_line(buf, sizeof(buf));

        if (buf[0] == '\0')
        {
            printf("Invalid input. Please enter a number.\n");
            continue;
        }

        value = strtol(buf, &endptr, 10);
        if (*endptr != '\0')
        {
            printf("Invalid input. Please enter a valid integer.\n");
            continue;
        }

        if (value < min_value || value > max_value)
        {
            printf("Value must be between %d and %d.\n", min_value, max_value);
            continue;
        }

        return (int)value;
    }
}

double utils_read_double(const char *prompt, double min_value, double max_value)
{
    char buf[INPUT_BUFFER_SIZE];
    char *endptr = NULL;
    double value;

    for (;;)
    {
        printf("%s", prompt);
        fflush(stdout);

        read_line(buf, sizeof(buf));

        if (buf[0] == '\0')
        {
            printf("Invalid input. Please enter a number.\n");
            continue;
        }

        value = strtod(buf, &endptr);
        if (*endptr != '\0')
        {
            printf("Invalid input. Please enter a valid number.\n");
            continue;
        }

        if (value < min_value || value > max_value)
        {
            printf("Value must be between %.2f and %.2f.\n", min_value, max_value);
            continue;
        }

        return value;
    }
}

void utils_read_string(const char *prompt, char *buffer, size_t buffer_size)
{
    if (!buffer || buffer_size == 0)
    {
        return;
    }

    for (;;)
    {
        printf("%s", prompt);
        fflush(stdout);

        read_line(buffer, buffer_size);

        if (buffer[0] == '\0')
        {
            printf("Input cannot be empty. Please try again.\n");
            continue;
        }

        break;
    }
}

void utils_press_enter_to_continue(void)
{
    printf("\nPress ENTER to continue...");
    fflush(stdout);

    /* Consume rest of line if there is any */
    utils_clear_input_buffer();
}

bool utils_str_icontains(const char *haystack, const char *needle)
{
    size_t i, j;

    if (!haystack || !needle)
    {
        return false;
    }

    if (*needle == '\0')
    {
        return true; /* Empty needle trivially matches */
    }

    size_t hlen = strlen(haystack);
    size_t nlen = strlen(needle);

    if (nlen > hlen)
    {
        return false;
    }

    for (i = 0; i <= hlen - nlen; ++i)
    {
        bool match = true;

        for (j = 0; j < nlen; ++j)
        {
            char hc = (char)tolower((unsigned char)haystack[i + j]);
            char nc = (char)tolower((unsigned char)needle[j]);

            if (hc != nc)
            {
                match = false;
                break;
            }
        }

        if (match)
        {
            return true;
        }
    }

    return false;
}
