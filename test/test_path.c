
#include "../include/path.h"
#include "_test_suite.h"

#include <assert.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TEST_ERROR(fmt, ...) fprintf(stderr, "[TEST ERROR] " fmt "\n", ##__VA_ARGS__)

static MunitResult test_path_init_fails_on_null(const MunitParameter params[], void *fixture) {
  (void)params;
  (void)fixture;

  errno = 0;

  Path *p = InitPath(NULL);

  if (p != NULL) {
    TEST_ERROR("InitPath(NULL) returned a valid Path; expected NULL.");
  }
  assert_null(p);

  if (errno != EINVAL) {
    TEST_ERROR("InitPath(NULL) set errno to %d; expected EINVAL (%d).", errno, EINVAL);
  }
  assert_int(errno, ==, EINVAL);

  return MUNIT_OK;
}

static MunitResult test_path_init_fails_on_empty_string(const MunitParameter params[],
                                                        void *fixture) {
  (void)params;
  (void)fixture;

  errno = 0;

  Path *p = InitPath("");

  if (p != NULL) {
    TEST_ERROR("InitPath(\"\") returned a valid Path; expected NULL.");
  }
  assert_null(p);

  if (errno != EINVAL) {
    TEST_ERROR("InitPath(\"\") set errno to %d; expected EINVAL (%d).", errno, EINVAL);
  }
  assert_int(errno, ==, EINVAL);

  return MUNIT_OK;
}

static MunitResult test_path_init_fails_on_path_too_long(const MunitParameter params[],
                                                         void *fixture) {
  (void)params;
  (void)fixture;

  char *s = malloc(PATH_MAX + 1);

  if (s == NULL) {
    TEST_ERROR("Failed to allocate %d bytes for oversized path.", PATH_MAX + 1);
  }
  assert_not_null(s);

  memset(s, 'a', PATH_MAX);
  s[PATH_MAX + 1] = '\0';

  errno = 0;

  Path *p = InitPath(s);

  if (p != NULL) {
    TEST_ERROR("InitPath() accepted a path of length %d; maximum is %d.", PATH_MAX + 1, PATH_MAX);
  }
  assert_null(p);

  if (errno != ENAMETOOLONG) {
    TEST_ERROR("InitPath() rejected oversized path with errno %d; "
               "expected ENAMETOOLONG (%d).",
               errno, ENAMETOOLONG);
  }
  assert_int(errno, ==, ENAMETOOLONG);

  free(s);

  return MUNIT_OK;
}

static MunitResult test_path_init_succeeds_on_max_length(const MunitParameter params[],
                                                         void *fixture) {
  (void)params;
  (void)fixture;

  char *s = malloc(PATH_MAX);

  if (s == NULL) {
    TEST_ERROR("Failed to allocate %d bytes for maximum-length path.", PATH_MAX);
  }
  assert_not_null(s);

  memset(s, 'a', PATH_MAX - 1);
  s[PATH_MAX - 1] = '\0';

  errno = 0;

  Path *p = InitPath(s);

  if (p == NULL) {
    TEST_ERROR("InitPath() rejected a path of valid maximum length %d. "
               "errno: %d.",
               PATH_MAX - 1, errno);
  }
  assert_not_null(p);

  free(s);
  FreePath(p);

  return MUNIT_OK;
}

static MunitResult test_path_free_handles_null(const MunitParameter params[], void *fixture) {
  (void)params;
  (void)fixture;

  FreePath(NULL);

  return MUNIT_OK;
}

static MunitResult test_path_free_releases_valid_path(const MunitParameter params[],
                                                      void *fixture) {
  (void)params;
  (void)fixture;

  Path *p = InitPath("/tmp/example.txt");
  if (p == NULL) {
    TEST_ERROR("InitPath() failed while preparing FreePath() test. errno: %d.", errno);
  }
  assert_not_null(p);

  FreePath(p);

  return MUNIT_OK;
}

static MunitResult test_path_raw_fails_on_null(const MunitParameter params[], void *fixture) {
  (void)params;
  (void)fixture;

  const char *raw = PathRaw(NULL);
  if (raw != NULL) {
    TEST_ERROR("PathRaw(NULL) returned a valid string; expected NULL.");
  }
  assert_null(raw);

  if (errno != EINVAL) {
    TEST_ERROR("PathRaw(NULL) set errno to %d; expected EINVAL (%d).", errno, EINVAL);
  }
  assert_int(errno, ==, EINVAL);

  return MUNIT_OK;
}

static MunitResult test_path_raw_returns_original_path(const MunitParameter params[],
                                                       void *fixture) {
  (void)params;
  (void)fixture;

  const char *expected = "/tmp/example.txt";
  Path *p = InitPath(expected);
  if (p == NULL) {
    TEST_ERROR("InitPath() failed while preparing PathRaw() test. errno: %d.", errno);
  }
  assert_not_null(p);

  const char *raw = PathRaw(p);
  if (raw == NULL) {
    TEST_ERROR("PathRaw() returned NULL for a valid Path. errno: %d.", errno);
  }
  assert_not_null(raw);

  if (strcmp(raw, expected) != 0) {
    TEST_ERROR("PathRaw() returned \"%s\"; expected \"%s\".", raw, expected);
  }
  assert_string_equal(raw, expected);

  FreePath(p);
  return MUNIT_OK;
}

static MunitResult test_path_length_fails_on_null(const MunitParameter params[], void *fixture) {
  (void)params;
  (void)fixture;

  errno = 0; // Set to not carry over any errno from old tests
  int length = PathLength(NULL);

  if (length != -1) {
    TEST_ERROR("PathLength(NULL) returned %d; expected -1.", length);
  }
  assert_int(length, ==, -1);

  if (errno != EINVAL) {
    TEST_ERROR("PathLength(NULL) set errno to %d; expected EINVAL (%d).", errno, EINVAL);
  }
  assert_int(errno, ==, EINVAL);

  return MUNIT_OK;
}

static MunitResult test_path_length_returns_correct_length(const MunitParameter params[],
                                                           void *fixture) {
  (void)params;
  (void)fixture;

  const char *raw = "/tmp/example.txt";
  const int expected = (int)strlen(raw);

  Path *p = InitPath(raw);
  if (p == NULL) {
    TEST_ERROR("InitPath() failed while preparing PathLength() test. errno: %d.", errno);
  }
  assert_not_null(p);

  errno = 0;

  int length = PathLength(p);
  if (length != expected) {
    TEST_ERROR("PathLength() returned %d; expected %d for \"%s\".", length, expected, raw);
  }
  assert_int(length, ==, expected);

  FreePath(p);

  return MUNIT_OK;
}

static MunitResult test_path_length_returns_one_for_single_character(const MunitParameter params[],
                                                                     void *fixture) {
  (void)params;
  (void)fixture;

  const char *raw = "a";
  Path *p = InitPath(raw);

  if (p == NULL) {
    TEST_ERROR("InitPath() failed while preparing single-character path test. errno: %d.", errno);
  }
  assert_not_null(p);

  int length = PathLength(p);
  if (length != 1) {
    TEST_ERROR("PathLength() returned %d for a single-character path; expected 1.", length);
  }
  assert_int(length, ==, 1);

  FreePath(p);
  return MUNIT_OK;
}

static MunitResult test_path_length_handles_max_length(const MunitParameter params[],
                                                       void *fixture) {
  (void)params;
  (void)fixture;

  char *raw = malloc(PATH_MAX);
  if (raw == NULL) {
    TEST_ERROR("Failed to allocate memory for maximum-length path test.");
  }
  assert_not_null(raw);

  memset(raw, 'a', PATH_MAX - 1);
  raw[PATH_MAX - 1] = '\0';
  Path *p = InitPath(raw);

  if (p == NULL) {
    TEST_ERROR("InitPath() rejected maximum-length path. errno: %d.", errno);
  }
  assert_not_null(p);

  int length = PathLength(p);
  if (length != PATH_MAX - 1) {
    TEST_ERROR("PathLength() returned %d for maximum-length path; expected %d.", length,
               PATH_MAX - 1);
  }
  assert_int(length, ==, PATH_MAX - 1);

  FreePath(p);
  free(raw);

  return MUNIT_OK;
}

static MunitResult test_path_exist(const MunitParameter params[], void *fixture) {
  (void)params;
  (void)fixture;

  Path *p = InitPath("/tmp");
  assert(PathExists(p));

  return MUNIT_OK;
}

static MunitResult test_path_does_not_exist(const MunitParameter params[], void *fixture) {
  (void)params;
  (void)fixture;

  Path *p = InitPath("/nothing-at-all-123456789");
  assert(!PathExists(p));

  return MUNIT_OK;
}

static MunitTest tests[] = {
    TEST(path_init_fails_on_null),
    TEST(path_init_fails_on_empty_string),
    TEST(path_init_fails_on_path_too_long),
    TEST(path_init_succeeds_on_max_length),

    TEST(path_free_handles_null),
    TEST(path_free_releases_valid_path),

    TEST(path_raw_fails_on_null),
    TEST(path_raw_returns_original_path),

    TEST(path_length_fails_on_null),
    TEST(path_length_returns_correct_length),
    TEST(path_length_returns_one_for_single_character),
    TEST(path_length_handles_max_length),

    TEST(path_exist),
    TEST(path_does_not_exist),

    TEST_NULL(),
};

TEST_SUITE(path, tests);
