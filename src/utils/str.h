/*
 * Copyright (C) 2026 Bryce Thuilot <bryce@thuilot.io>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the FSF, either version 3 of the License, or (at your option) any later
 * version. See the LICENSE file in the root of this repository for full
 * license text or visit: <https://www.gnu.org/licenses/gpl-3.0.html>.
 */

#include <stdbool.h>

/**
 * split_lines - splits the input into lines
 * @input: the input to the puzzle.
 *
 * will split the input on new lines and return an array
 * of strings. allocates a new string array and new strings
 * for each element of the array. the caller should free using
 * free_lines().
 *
 * Return: a string array containing each line of the input.
 *         the caller should free the result using free_lines().
 */
char **split_lines(const char *input);

/**
 * free_lines - frees the split lines from split_lines().
 * @input: the result of calling split_lines().
 */
void free_lines(char **lines);


char *filter_string_chars(const char *str, bool (*filter)(char));