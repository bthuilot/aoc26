/*
 * Copyright (C) 2026 Bryce Thuilot <bryce@thuilot.io>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the FSF, either version 3 of the License, or (at your option) any later
 * version. See the LICENSE file in the root of this repository for full
 * license text or visit: <https://www.gnu.org/licenses/gpl-3.0.html>.
 */

/*
 * advent of code 2026 - day 3
 * https://adventofcode.com/2026/day/3
 *
 * i took a pretty simple approach when solving this one.
 * i simply iterated through the matrix and any time i found
 * a '#' character, i checked for '#' characters to the right,
 * below and diagonly of distance X from 1 till out of bounds.
 *
 * for part two, instead of the just X, i also added a Y step from
 * 0 till the edge (essentially a "slope").
 */

#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../aoc.h"
#include "../utils/str.h"

/**
 * part1 - day 3 part 1 solution
 * @input: the puzzle input
 *
 * Return: the count of squares in the puzzle input
 * formatted using answer().
 */
char *part1(const char *input) {
  char **lines = split_lines(input);
  int squares = 0;
  for (int y = 0; lines[y]; y++) {
    char *line = lines[y];
    for (int x = 0; line[x] != '\0'; x++) {
      if (line[x] != '#')
        continue;
      for (int step = 1; lines[y + step] && line[x + step] != '\0'; step++) {
        if (line[x + step] == '#' && lines[y + step][x] == '#' &&
            lines[y + step][x + step] == '#')
          squares++;
      }
    }
  }
  char *a = answer("%lld", squares);
  free_lines(lines);
  return a;
}

/**
 * part2 - day 3 part 2 solution
 * @input: the puzzle input
 *
 * Return: the count of all squares, including rotated,
 * formatted using answer().
 */
char *part2(const char *input) {
  char **lines = split_lines(input);
  int line_count = 0;
  for (; lines[line_count]; line_count++)
    ;
  int squares = 0;
  for (int y = 0; lines[y]; y++) {
    char *line = lines[y];
    int line_len = strlen(line);
    for (int x = 0; line[x] != '\0'; x++) {
      if (line[x] != '#')
        continue;
      for (int step_y = 0; y + step_y < line_len; step_y++) {
        for (int step_x = 1; line[x + step_x] != '\0'; step_x++) {
          if ((y + step_x >= line_count) || (y + step_x + step_y >= line_count))
            continue;
          if (x + step_x >= line_len || x - step_y < 0 ||
              x + step_x - step_y < 0)
            continue;
          char p1 = lines[y + step_y][x + step_x];
          char p2 = lines[y + step_x][x - step_y];
          char p3 = lines[y + step_y + step_x][x + step_x - step_y];
          if (p1 == '#' && p2 == '#' && p3 == '#')
            squares++;
        }
      }
    }
  }
  char *a = answer("%lld", squares);
  free_lines(lines);
  return a;
}