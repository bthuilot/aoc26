/*
 * Copyright (C) 2026 Bryce Thuilot <bryce@thuilot.io>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the FSF, either version 3 of the License, or (at your option) any later
 * version. See the LICENSE file in the root of this repository for full
 * license text or visit: <https://www.gnu.org/licenses/gpl-3.0.html>.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

char **split_lines(const char *input) {
  int count = 1;
  size_t input_len = strlen(input);
  for (size_t i = 0; i < input_len; i++) {
    if (input[i] == '\n' && i < input_len - 1)
      count++;
  }

  char **result = (char **)malloc(sizeof(*result) * (count + 1));
  result[count] = NULL;

  int line_num = 0, last_i = 0;
  for (size_t i = 0; i < input_len; i++) {
    if (input[i] != '\n' && i != input_len - 1) {
      continue;
    }

    size_t len = i - last_i;
    if (i == input_len - 1 && input[i] != '\n')
      len++;

    if (len <= 0)
      continue;
    char *line = (char *)malloc(sizeof(char *) * len + 1);
    line[len] = '\0';

    strncpy(line, input + last_i, len);
    result[line_num] = line;

    last_i = i + 1;
    line_num++;
  }

  return result;
}


char *filter_string_chars(const char *str, bool (*filter)(char)) {
  size_t str_len = strlen(str);
  char *result = (char *)malloc(sizeof(*str) * str_len);
  size_t result_i = 0;
  for (size_t i = 0; str[i] != '\0'; i++) {
    if (filter(str[i])) {
      result[result_i] = str[i];
      result_i++;
    }
  }
  result[result_i] = '\0';
  return result;
}

void free_lines(char **lines) {
  if (!lines)
    return;
  for (size_t i = 0; lines[i]; i++)
    free(lines[i]);
  free(lines);
}