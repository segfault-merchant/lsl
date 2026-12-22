// Define test utility macros
#ifndef TUTIL_H
#define TUTIL_H

#define TEST(name) {"/" #name, test_##name, NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL}

#define PARAMETERISED_TEST(name, vars)                                                             \
  {"/" #name, test_##name, NULL, NULL, MUNIT_TEST_OPTION_NONE, vars}

#define TEST_NULL() {NULL, NULL, NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL}

// #define TEST_SUITE(name, tests) \
//     static const MunitSuite suite = { \
//         "/" #name, \
//         tests, \
//         NULL, \
//         1, \
//         MUNIT_SUITE_OPTION_NONE \
//     }

#endif
