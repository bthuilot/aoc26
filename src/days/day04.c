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
 * advent of code 2026 - day 4
 * https://adventofcode.com/2026/day/4
 *
 * this day involved calculating the 'cost'
 * of a pattern that could repeat to match the "barcode" input
 *
 * to find the pattern i started by taking a substring
 * of the barcode of length 1 (from the start) and checking
 * if repeating it would match, if not i increase the length by
 * 1 and start again.
 *
 * for wildcards ('?'), i handled it in two ways:
 * if while matching the pattern the barcode had a '?'
 * i considered it a match and did nothing, but if the
 * pattern had '?' but the barcode had an actual letter,
 * i swapped the wildcard in the pattern for the barcode's
 * letter and continued. this way for the pattern '?' with
 * barcode 'rv', the first check of '?' == 'r' would set the
 * pattern to 'r'. since the pattern then repeats the next
 * check would test 'r' == 'v' and fail since the wildcard
 * was used to match the r previously.
 */

#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "../aoc.h"
#include "../utils/str.h"


/**
 * validate_inst - validates an instruction will print a barcode
 * @input: the barcode and instruction
 *
 * Return: a boolean indicating if the instruction will print
 * the given barcode
 */
static bool validate_inst(char *barcode, char *inst) {
  size_t inst_len = strlen(inst);
  for (int i = 0; barcode[i] != '\0'; i++) {
    size_t inst_i = i % inst_len;
    if (barcode[i] == '?') {
      continue;
    } else if (inst[inst_i] == '?') {
      inst[inst_i] = barcode[i];
    } else if (inst[inst_i] != barcode[i]) {
      return false;
    }
  }
  return true;
}

/**
 * min_barcode_cost - returns minimum cost of barcode
 * @input: a barcode string
 *
 * Return: returns the minimum cost to print the barcode
 */
static int min_barcode_cost(char *barcode) {
  int cost = 1;
  for (; barcode[cost] != '\0'; cost++) {
    char *inst = (char *)malloc((cost + 1) * sizeof(*barcode));
    memcpy(inst, barcode, cost);
    inst[cost] = '\0';

    bool valid = validate_inst(barcode, inst);
    free(inst);
    if (valid) {
      break;
    }
  }

  return cost;
}

/**
 * part1 - day 4 part 1 solution
 * @input: the puzzle input
 *
 * Return: the product of the 3 container IDs with the
 * highest occurance formatted using answer().
 */
char *part1(const char *input) {
  char **lines = split_lines(input);
  int total_cost = 0;
  for (int li = 0; lines[li]; li++) {
    char *barcode = lines[li];
    int min_cost = min_barcode_cost(barcode);
    total_cost += min_cost;
  }


  char *a = answer("%lld", total_cost);
  free_lines(lines);
  return a;
}


/**
 * remove_newlines - returns true if c is not a newline
 * @input: a char to test
 *
 * Return: boolean indicating if 'c' is a newline.
 */
static bool remove_newlines(char c) {
  return c != '\n';
}

/**
 * part2 - day 1 part 2 solution
 * @input: the puzzle input
 *
 * Return: the product of the 3 container IDs with the
 * least occurance formatted using answer().
 */
char *part2(const char *input) {
  char *single_line = filter_string_chars(input, remove_newlines);
  int min_cost = min_barcode_cost(single_line);

  char *a = answer("%lld", min_cost);
  free(single_line);
  return a;
}