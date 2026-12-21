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
 * advent of code 2026 - day 2
 * https://adventofcode.com/2026/day/2
 *
 * this one was bit easier for C today.
 * the first part was simply calculating the "distance"
 * between each "waypoint". i recorded the current waypoint,
 * and iterate through the input where each index is the next
 * waypoint to travel to. when the current is before the next
 * in the ordering "roygbv", then the distance is just how many
 * characters are inbetween. if not, its the how many characters
 * until the current reaches 'v' + the amount of characters from
 * 'r' until the next.
 *
 * for part 2, you had to maximize the distance, which would mean
 * sorting the input characters where 'r's are sorted first then
 * 'v's, 'b's, 'g's, 'y's, and finally 'o's. once sorted, perform
 * the same calculation as part 1
 */

#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../aoc.h"
#include "../utils/str.h"

#define WAYPOINT_COUNT 6

int parse_waypoint(char waypoint) {
  switch (waypoint) {
  case 'r':
    return 0;
  case 'o':
    return 1;
  case 'y':
    return 2;
  case 'g':
    return 3;
  case 'b':
    return 4;
  case 'v':
    return 5;
  }
  return -1;
}

int waypoint_rank(char waypoint) {
  switch (waypoint) {
  case 'r':
    return 0;
  case 'o':
    return 5;
  case 'y':
    return 4;
  case 'g':
    return 3;
  case 'b':
    return 2;
  case 'v':
    return 1;
  }
  return -1;
}

int calculate_distance(const char *program) {
  int distance = 0, cur_waypoint = parse_waypoint('r');
  for (size_t i = 0; i < strlen(program); i++) {
    int next_waypoint = parse_waypoint(program[i]);
    distance += (next_waypoint > cur_waypoint)
                    ? next_waypoint - cur_waypoint
                    : (WAYPOINT_COUNT - cur_waypoint) + next_waypoint;
    cur_waypoint = next_waypoint;
  }
  return distance;
}

/**
 * part1 - day 2 part 1 solution
 * @input: the puzzle input
 *
 * Return: the distance the robot will go
 * for the input program.
 */
char *part1(const char *input) {
  int distance = calculate_distance(input);
  return answer("%lld", distance);
}

int cmp_waypoint(const void *a, const void *b) {
  int x = waypoint_rank(*(const unsigned char *)a);
  int y = waypoint_rank(*(const unsigned char *)b);
  return (x > y) - (x < y);
}

/**
 * part2 - day 2 part 2 solution
 * @input: the puzzle input
 *
 * Return: the distance the robot will go
 * for the input program, where its rearragned to
 * to give maximum distance.
 */
char *part2(const char *input) {
  size_t len = strlen(input);
  char *program = malloc(len + 1);
  if (!program)
    return answer("unable to malloc");
  memcpy(program, input, len + 1);

  qsort(program, len, sizeof(char), cmp_waypoint);

  int distance = calculate_distance(program);
  free(program);
  return answer("%lld", distance);
}