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
 * advent of code 2026 - day 1
 * https://adventofcode.com/2026/day/1
 *
 * I'm all ready regretting choosing C :/
 * this day was just counting the occurance of elements
 * in the input and multiplying the 3 most common (part 1)
 * and 3 least common (part 2) to get a product. this
 * would have been really easy with a hashmap but unfortuantely
 * i wasn't gonna write a whole hashmap the first day.

 * instead i noticed the elements in the input were only 3 digits, so
 * instead i used an array of 1000 elements and have each product
 * id as the index. then i just had each element be a struct with
 * the id as well, and a count. then i just did a quicksort on the
 * array to sort in increasing order so the first 3 elements are the
 * most common. for part 2, the last 3 elements that don't have count zero
 * are the least common, so for that i just had to first search for the
 * "end", then count 3 back from that.
 */

#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../aoc.h"
#include "../utils/str.h"

/**
 * ContainerRanking - struct representing the count
 *   and id for a container
 */
typedef struct {
  int id;
  int count;
} Container;

/**
 * ranking_cmp - will compare Container
 * of two ContainerRanking structs and sort
 * based on which count is higher.
 */
int ranking_cmp(const void *a, const void *b) {
  int a_count = (*(Container *)a).count;
  int b_count = (*(Container *)b).count;
  return (a_count < b_count) - (a_count > b_count);
}

#define MAX_CONTAINER_ID 1000

/**
 * ranked_containers - parses and ranks Containers from puzzle input lines
 * @input: puzzle input split into lines.
 *
 * will parse a contianer ID from each line in the input,
 * then count the occurance of each container ID and return a
 * list of Containers sorted by highest occurance.
 *
 * Return: a list of containers of size MAX_CONTAINER_ID,
 * sorted by occurance descending. caller must free() the list
 */
static Container *ranked_containers(char **lines) {

  Container *rankings = calloc(MAX_CONTAINER_ID, sizeof(Container));
  if (!rankings) {
    return NULL;
  }

  for (int li = 0; lines[li]; li++) {
    int id = (int)strtol(lines[li], (char **)NULL, 10);
    if (id == 0) {
      continue; // invalid char so just skip
    }
    Container c = rankings[(size_t)id];
    if (c.count == 0)
      c.id = id;
    c.count++;
    rankings[(size_t)id] = c;
  }

  qsort(rankings, MAX_CONTAINER_ID, sizeof(Container), ranking_cmp);

  return rankings;
}

/**
 * part1 - day 1 part 1 solution
 * @input: the puzzle input
 *
 * Return: the product of the 3 container IDs with the
 * highest occurance formatted using answer().
 */
char *part1(const char *input) {
  char **lines = split_lines(input);
  Container *rankings = ranked_containers(lines);

  int product = 1;
  for (size_t i = 0; i < 3; i++) {
    product *= rankings[i].id;
  }

  char *a = answer("%lld", product);
  free(rankings);
  free_lines(lines);
  return a;
}

/**
 * part2 - day 1 part 2 solution
 * @input: the puzzle input
 *
 * Return: the product of the 3 container IDs with the
 * least occurance formatted using answer().
 */
char *part2(const char *input) {
  char **lines = split_lines(input);
  Container *rankings = ranked_containers(lines);

  size_t end;
  for (end = 0; end < MAX_CONTAINER_ID && rankings[end].count > 0; end++)
    ;

  int product = 1;
  for (size_t i = 0; i < 3; i++) {
    product *= rankings[end - i - 1].id;
  }

  char *a = answer("%lld", product);
  free(rankings);
  free_lines(lines);
  return a;
}