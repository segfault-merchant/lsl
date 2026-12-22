#include <stdio.h>

#include "../include/util.h"
#include "_test_suite.h"

static char *string = "sub-string.";
static char *valid_sub_str[] = {".", "sub-string.", "string.", ""};
static char *invalid_sub_str[] = {"sub"};

static MunitParameterEnum valid_params[] = {
    {"substr", valid_sub_str},
    {NULL, NULL},
};

static MunitParameterEnum invalid_params[] = {
    {"substr", invalid_sub_str},
    {NULL, NULL},
};

static MunitResult test_string_endswith_true(const MunitParameter params[], void *fixture) {
  (void)fixture;

  const char *substr = munit_parameters_get(params, "substr");

  assert_int(ends_with(string, substr), ==, 1);

  return MUNIT_OK;
}

static MunitResult test_string_endswith_false(const MunitParameter params[], void *fixture) {
  (void)fixture;

  const char *substr = munit_parameters_get(params, "substr");

  assert_int(ends_with(string, substr), ==, 0);

  return MUNIT_OK;
}

/*
 * Register test cases.
 */
static MunitTest tests[] = {
    PARAMETERISED_TEST(string_endswith_true, valid_params),
    PARAMETERISED_TEST(string_endswith_false, invalid_params),
    TEST_NULL(),
};

TEST_SUITE(util, tests);
