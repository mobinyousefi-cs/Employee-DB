/*
 * ===========================================================
 *  Project:    Employee Database Management with File System
 *  File:       utils.h
 *  Author:     Mobin Yousefi (GitHub: github.com/mobinyousefi-cs)
 *  Created:    2025-12-06
 *  Updated:    2025-12-06
 *  License:    MIT License (see LICENSE file for details)
 * ===========================================================
 *
 *  Description:
 *      Utility helpers for robust console input and common
 *      string operations.
 *
 *  Usage:
 *      #include "utils.h"
 *
 * ===========================================================
 */

#ifndef UTILS_H
#define UTILS_H

#include <stddef.h>
#include <stdbool.h>

int    utils_read_int(const char *prompt, int min_value, int max_value);
double utils_read_double(const char *prompt, double min_value, double max_value);
void   utils_read_string(const char *prompt, char *buffer, size_t buffer_size);
void   utils_press_enter_to_continue(void);
void   utils_clear_input_buffer(void);

bool   utils_str_icontains(const char *haystack, const char *needle);

#endif /* UTILS_H */
