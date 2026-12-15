#ifndef TEST_SUITES_H
#define TEST_SUITES_H

#define MUNIT_ENABLE_ASSERT_ALIASES
#include "munit/munit.h"

#define TEST_ERROR(fmt, ...) fprintf(stderr, "[TEST ERROR] " fmt "\n", ##__VA_ARGS__)

#define TEST(name) {"/" #name, test_##name, NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL}

#define PARAMETERISED_TEST(name, params)                                                           \
  {"/" #name, test_##name, NULL, NULL, MUNIT_TEST_OPTION_NONE, params}

#define TEST_NULL() {NULL, NULL, NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL}

#define TEST_SUITE(name, tests)                                                                    \
  MunitSuite name##_suite = {"/" #name, tests, NULL, 1, MUNIT_SUITE_OPTION_NONE}

extern MunitSuite path_suite;

#endif
