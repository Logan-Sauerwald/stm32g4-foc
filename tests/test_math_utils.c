#include "foc/math_utils.h"
#include "unity.h"

void setUp(void)
{
}

void tearDown(void)
{
}

static void test_clampf_value_inside_range_is_unchanged(void)
{
    TEST_ASSERT_EQUAL_FLOAT(0.5f, foc_clampf(0.5f, 0.0f, 1.0f));
}

static void test_clampf_value_below_range_returns_lo(void)
{
    TEST_ASSERT_EQUAL_FLOAT(0.0f, foc_clampf(-3.0f, 0.0f, 1.0f));
}

static void test_clampf_value_above_range_returns_hi(void)
{
    TEST_ASSERT_EQUAL_FLOAT(1.0f, foc_clampf(7.0f, 0.0f, 1.0f));
}

static void test_clampf_value_on_boundaries_is_unchanged(void)
{
    TEST_ASSERT_EQUAL_FLOAT(0.0f, foc_clampf(0.0f, 0.0f, 1.0f));
    TEST_ASSERT_EQUAL_FLOAT(1.0f, foc_clampf(1.0f, 0.0f, 1.0f));
}

static void test_clampf_negative_range(void)
{
    TEST_ASSERT_EQUAL_FLOAT(-2.0f, foc_clampf(-5.0f, -2.0f, -1.0f));
    TEST_ASSERT_EQUAL_FLOAT(-1.0f, foc_clampf(0.0f, -2.0f, -1.0f));
}

static void test_clampf_equal_bounds_returns_that_bound(void)
{
    TEST_ASSERT_EQUAL_FLOAT(0.3f, foc_clampf(5.0f, 0.3f, 0.3f));
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_clampf_value_inside_range_is_unchanged);
    RUN_TEST(test_clampf_value_below_range_returns_lo);
    RUN_TEST(test_clampf_value_above_range_returns_hi);
    RUN_TEST(test_clampf_value_on_boundaries_is_unchanged);
    RUN_TEST(test_clampf_negative_range);
    RUN_TEST(test_clampf_equal_bounds_returns_that_bound);
    return UNITY_END();
}
