// Copyright (c) Microsoft. All rights reserved.
// Licensed under the MIT license. See LICENSE file in the project root for full license information.

#include <cstdint>
#include <cstdio>
#include <cstring>

#include "test_helper.h"

#include "macro_utils/macro_utils.h"

#include "mu_define_enum_class_strings_test.h"

#define TEST_ENUM_CLASS_VALUES \
    test_a, \
    test_b, \
    test_c

#define TEST_ENUM_CLASS_2_VALUES \
    test2_a, \
    test2_b

namespace test_namespace
{
    enum class test_enum_class
    {
        TEST_ENUM_CLASS_VALUES
    };

    enum class test_enum_class_2 : uint64_t
    {
        TEST_ENUM_CLASS_2_VALUES
    };
}

using TEST_ENUM_CLASS = test_namespace::test_enum_class;
using TEST_ENUM_CLASS_2 = test_namespace::test_enum_class_2;

MU_DEFINE_ENUM_CLASS_STRINGS(TEST_ENUM_CLASS, TEST_ENUM_CLASS_VALUES)

MU_DEFINE_ENUM_CLASS_STRINGS(TEST_ENUM_CLASS_2, TEST_ENUM_CLASS_2_VALUES)

int run_mu_define_enum_class_strings_tests(void)
{
    const char* TEST_ENUM_CLASS_test_a = MU_ENUM_TO_STRING(TEST_ENUM_CLASS, TEST_ENUM_CLASS::test_a);
    POOR_MANS_ASSERT(TEST_ENUM_CLASS_test_a != NULL);
    POOR_MANS_ASSERT(strcmp("TEST_ENUM_CLASS::test_a", TEST_ENUM_CLASS_test_a) == 0);

    const char* TEST_ENUM_CLASS_test_b = MU_ENUM_TO_STRING(TEST_ENUM_CLASS, TEST_ENUM_CLASS::test_b);
    POOR_MANS_ASSERT(TEST_ENUM_CLASS_test_b != NULL);
    POOR_MANS_ASSERT(strcmp("TEST_ENUM_CLASS::test_b", TEST_ENUM_CLASS_test_b) == 0);

    // the full namespace::enum::value name is the same value as the alias name
    const char* TEST_ENUM_CLASS_test_c = MU_ENUM_TO_STRING(TEST_ENUM_CLASS, test_namespace::test_enum_class::test_c);
    POOR_MANS_ASSERT(TEST_ENUM_CLASS_test_c != NULL);
    POOR_MANS_ASSERT(strcmp("TEST_ENUM_CLASS::test_c", TEST_ENUM_CLASS_test_c) == 0);

    const char* TEST_ENUM_CLASS_unknown = MU_ENUM_TO_STRING(TEST_ENUM_CLASS, static_cast<TEST_ENUM_CLASS>(42));
    POOR_MANS_ASSERT(TEST_ENUM_CLASS_unknown != NULL);
    POOR_MANS_ASSERT(strcmp("UNKNOWN", TEST_ENUM_CLASS_unknown) == 0);

    // 0x100000000 cut to 32 bits would be 0, the value of test2_a
    const char* TEST_ENUM_CLASS_2_unknown = MU_ENUM_TO_STRING(TEST_ENUM_CLASS_2, static_cast<TEST_ENUM_CLASS_2>(0x100000000));
    POOR_MANS_ASSERT(TEST_ENUM_CLASS_2_unknown != NULL);
    POOR_MANS_ASSERT(strcmp("UNKNOWN", TEST_ENUM_CLASS_2_unknown) == 0);

    char TEST_ENUM_CLASS_test_b_formatted[32];
    (void)snprintf(TEST_ENUM_CLASS_test_b_formatted, sizeof(TEST_ENUM_CLASS_test_b_formatted), "%" PRI_MU_ENUM "", MU_ENUM_VALUE(TEST_ENUM_CLASS, TEST_ENUM_CLASS::test_b));
    POOR_MANS_ASSERT(strcmp("TEST_ENUM_CLASS::test_b (1)", TEST_ENUM_CLASS_test_b_formatted) == 0);

    return 0;
}
