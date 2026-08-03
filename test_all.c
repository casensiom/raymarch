#include <math.h>
#include <stdbool.h>
#include <stdio.h>

#define VECTOR_IMPLEMENTATION
#define MATRIX_IMPLEMENTATION
#include "matrix.h"

static int g_assert_total = 0;
static int g_assert_failed = 0;

#define TEST_EPS ((VECTOR_TYPE)1e-5)

#define ASSERT_TRUE(cond)                                            \
    do                                                               \
    {                                                                \
        g_assert_total++;                                            \
        if (!(cond))                                                 \
        {                                                            \
            g_assert_failed++;                                       \
            printf("[FAIL] %s:%d: %s\n", __FILE__, __LINE__, #cond); \
        }                                                            \
    } while (0)

#define ASSERT_FLOAT_EQ(a, b, eps) ASSERT_TRUE(fabs((double)((a) - (b))) <= (double)(eps))

static void
assert_vec2_eq(vec2 a, vec2 b, VECTOR_TYPE eps)
{
    ASSERT_FLOAT_EQ(a.x, b.x, eps);
    ASSERT_FLOAT_EQ(a.y, b.y, eps);
}

static void
assert_vec3_eq(vec3 a, vec3 b, VECTOR_TYPE eps)
{
    ASSERT_FLOAT_EQ(a.x, b.x, eps);
    ASSERT_FLOAT_EQ(a.y, b.y, eps);
    ASSERT_FLOAT_EQ(a.z, b.z, eps);
}

static void
assert_vec4_eq(vec4 a, vec4 b, VECTOR_TYPE eps)
{
    ASSERT_FLOAT_EQ(a.x, b.x, eps);
    ASSERT_FLOAT_EQ(a.y, b.y, eps);
    ASSERT_FLOAT_EQ(a.z, b.z, eps);
    ASSERT_FLOAT_EQ(a.w, b.w, eps);
}

static void
test_scalar_helpers(void)
{
    ASSERT_TRUE(ipow(2, 0) == 1);
    ASSERT_TRUE(ipow(2, 10) == 1024);
    ASSERT_TRUE(ipow(-2, 3) == -8);

    ASSERT_FLOAT_EQ(vec_mod((VECTOR_TYPE)7.0, (VECTOR_TYPE)3.0), (VECTOR_TYPE)1.0, TEST_EPS);
    ASSERT_FLOAT_EQ(vec_sqrt((VECTOR_TYPE)9.0), (VECTOR_TYPE)3.0, TEST_EPS);
    ASSERT_FLOAT_EQ(vec_pow((VECTOR_TYPE)2.0, (VECTOR_TYPE)5.0), (VECTOR_TYPE)32.0, TEST_EPS);
    ASSERT_FLOAT_EQ(vec_sin((VECTOR_TYPE)0.0), (VECTOR_TYPE)0.0, TEST_EPS);
    ASSERT_FLOAT_EQ(vec_cos((VECTOR_TYPE)0.0), (VECTOR_TYPE)1.0, TEST_EPS);
    ASSERT_FLOAT_EQ(vec_floor((VECTOR_TYPE)2.9), (VECTOR_TYPE)2.0, TEST_EPS);
    ASSERT_FLOAT_EQ(vec_ceil((VECTOR_TYPE)2.1), (VECTOR_TYPE)3.0, TEST_EPS);
    ASSERT_FLOAT_EQ(vec_min((VECTOR_TYPE)-2.0, (VECTOR_TYPE)5.0), (VECTOR_TYPE)-2.0, TEST_EPS);
    ASSERT_FLOAT_EQ(vec_max((VECTOR_TYPE)-2.0, (VECTOR_TYPE)5.0), (VECTOR_TYPE)5.0, TEST_EPS);
    ASSERT_FLOAT_EQ(vec_lerp((VECTOR_TYPE)10.0, (VECTOR_TYPE)20.0, (VECTOR_TYPE)0.25), (VECTOR_TYPE)12.5, TEST_EPS);
    ASSERT_FLOAT_EQ(vec_clamp((VECTOR_TYPE)-5.0, (VECTOR_TYPE)-2.0, (VECTOR_TYPE)3.0), (VECTOR_TYPE)-2.0, TEST_EPS);
    ASSERT_FLOAT_EQ(vec_clamp((VECTOR_TYPE)7.0, (VECTOR_TYPE)-2.0, (VECTOR_TYPE)3.0), (VECTOR_TYPE)3.0, TEST_EPS);
    ASSERT_FLOAT_EQ(vec_abs((VECTOR_TYPE)-3.5), (VECTOR_TYPE)3.5, TEST_EPS);

    ASSERT_FLOAT_EQ(vec_fract((VECTOR_TYPE)2.9), (VECTOR_TYPE)0.9, TEST_EPS);
    ASSERT_FLOAT_EQ(vec_fract((VECTOR_TYPE)-2.1), (VECTOR_TYPE)0.9, TEST_EPS);
    ASSERT_FLOAT_EQ(vec_exp((VECTOR_TYPE)0.0), (VECTOR_TYPE)1.0, TEST_EPS);
    ASSERT_FLOAT_EQ(vec_exp((VECTOR_TYPE)1.0), (VECTOR_TYPE)2.71828183, (VECTOR_TYPE)1e-4);
    ASSERT_FLOAT_EQ(vec_tanh((VECTOR_TYPE)0.0), (VECTOR_TYPE)0.0, TEST_EPS);
    ASSERT_FLOAT_EQ(vec_tanh((VECTOR_TYPE)10.0), (VECTOR_TYPE)1.0, (VECTOR_TYPE)1e-3);
    ASSERT_FLOAT_EQ(vec_mix((VECTOR_TYPE)10.0, (VECTOR_TYPE)20.0, (VECTOR_TYPE)0.25), (VECTOR_TYPE)12.5, TEST_EPS);
    ASSERT_FLOAT_EQ(vec_smoothstep((VECTOR_TYPE)0.0, (VECTOR_TYPE)1.0, (VECTOR_TYPE)0.5), (VECTOR_TYPE)0.5, TEST_EPS);
    ASSERT_FLOAT_EQ(vec_smoothstep((VECTOR_TYPE)0.0, (VECTOR_TYPE)1.0, (VECTOR_TYPE)-1.0), (VECTOR_TYPE)0.0, TEST_EPS);
    ASSERT_FLOAT_EQ(vec_smoothstep((VECTOR_TYPE)0.0, (VECTOR_TYPE)1.0, (VECTOR_TYPE)2.0), (VECTOR_TYPE)1.0, TEST_EPS);
}

static void
test_swizzle(void)
{
    vec4 v = {.x = (VECTOR_TYPE)1, .y = (VECTOR_TYPE)2, .z = (VECTOR_TYPE)3, .w = (VECTOR_TYPE)4};

    VECTOR_TYPE s = VECTOR_GET(v, z);
    ASSERT_FLOAT_EQ(s, (VECTOR_TYPE)3, TEST_EPS);

    vec2 ab = VECTOR_GET(v, w, x);
    assert_vec2_eq(ab, (vec2){.x = (VECTOR_TYPE)4, .y = (VECTOR_TYPE)1}, TEST_EPS);

    vec3 abc = VECTOR_GET(v, z, y, x);
    assert_vec3_eq(abc, (vec3){.x = (VECTOR_TYPE)3, .y = (VECTOR_TYPE)2, .z = (VECTOR_TYPE)1}, TEST_EPS);

    vec4 abcd = VECTOR_GET(v, x, x, y, z);
    assert_vec4_eq(abcd, (vec4){.x = (VECTOR_TYPE)1, .y = (VECTOR_TYPE)1, .z = (VECTOR_TYPE)2, .w = (VECTOR_TYPE)3}, TEST_EPS);
}

static void
test_vec2_methods(void)
{
    vec2 a = {.x = (VECTOR_TYPE)2.0, .y = (VECTOR_TYPE)-3.0};
    vec2 b = {.x = (VECTOR_TYPE)4.0, .y = (VECTOR_TYPE)6.0};

    assert_vec2_eq(vec2_add(a, b), (vec2){.x = 6.0, .y = 3.0}, TEST_EPS);
    assert_vec2_eq(vec2_sub(a, b), (vec2){.x = -2.0, .y = -9.0}, TEST_EPS);
    assert_vec2_eq(vec2_mul(a, b), (vec2){.x = 8.0, .y = -18.0}, TEST_EPS);
    assert_vec2_eq(vec2_div(a, b), (vec2){.x = 0.5, .y = -0.5}, TEST_EPS);
    assert_vec2_eq(vec2_mod((vec2){.x = 7.0, .y = -7.0}, (vec2){.x = 3.0, .y = 3.0}), (vec2){.x = 1.0, .y = -1.0}, TEST_EPS);
    assert_vec2_eq(vec2_sqrt((vec2){.x = 4.0, .y = 9.0}), (vec2){.x = 2.0, .y = 3.0}, TEST_EPS);
    assert_vec2_eq(vec2_pow((vec2){.x = 2.0, .y = 3.0}, (vec2){.x = 3.0, .y = 2.0}), (vec2){.x = 8.0, .y = 9.0}, TEST_EPS);
    assert_vec2_eq(vec2_sin((vec2){.x = 0.0, .y = 0.0}), (vec2){.x = 0.0, .y = 0.0}, TEST_EPS);
    assert_vec2_eq(vec2_cos((vec2){.x = 0.0, .y = 0.0}), (vec2){.x = 1.0, .y = 1.0}, TEST_EPS);
    assert_vec2_eq(vec2_min(a, b), (vec2){.x = 2.0, .y = -3.0}, TEST_EPS);
    assert_vec2_eq(vec2_max(a, b), (vec2){.x = 4.0, .y = 6.0}, TEST_EPS);
    assert_vec2_eq(vec2_lerp((vec2){.x = 0.0, .y = 10.0}, (vec2){.x = 10.0, .y = 20.0}, (vec2){.x = 0.25, .y = 0.5}),
                   (vec2){.x = 2.5, .y = 15.0}, TEST_EPS);
    assert_vec2_eq(vec2_floor((vec2){.x = 2.9, .y = -2.1}), (vec2){.x = 2.0, .y = -3.0}, TEST_EPS);
    assert_vec2_eq(vec2_ceil((vec2){.x = 2.1, .y = -2.9}), (vec2){.x = 3.0, .y = -2.0}, TEST_EPS);
    assert_vec2_eq(vec2_clamp((vec2){.x = -5.0, .y = 5.0}, (vec2){.x = -2.0, .y = -1.0}, (vec2){.x = 2.0, .y = 3.0}),
                   (vec2){.x = -2.0, .y = 3.0}, TEST_EPS);
    assert_vec2_eq(vec2_abs((vec2){.x = -3.0, .y = 4.0}), (vec2){.x = 3.0, .y = 4.0}, TEST_EPS);
    assert_vec2_eq(vec2_exp((vec2){.x = 0.0, .y = 1.0}), (vec2){.x = 1.0, .y = (VECTOR_TYPE)2.71828183}, (VECTOR_TYPE)1e-4);
    assert_vec2_eq(vec2_tanh((vec2){.x = 0.0, .y = 10.0}), (vec2){.x = 0.0, .y = 1.0}, (VECTOR_TYPE)1e-3);

    assert_vec2_eq(vec2_init((VECTOR_TYPE)3.0), (vec2){.x = 3.0, .y = 3.0}, TEST_EPS);
    assert_vec2_eq(vec2_make((VECTOR_TYPE)1.0, (VECTOR_TYPE)2.0), (vec2){.x = 1.0, .y = 2.0}, TEST_EPS);
    assert_vec2_eq(vec2_fract((vec2){.x = 2.9, .y = -2.1}), (vec2){.x = 0.9, .y = 0.9}, TEST_EPS);
    assert_vec2_eq(vec2_mix((vec2){.x = 0.0, .y = 10.0}, (vec2){.x = 10.0, .y = 20.0}, (VECTOR_TYPE)0.25),
                   (vec2){.x = 2.5, .y = 12.5}, TEST_EPS);
    assert_vec2_eq(vec2_smoothstep((vec2){.x = 0.0, .y = 0.0}, (vec2){.x = 1.0, .y = 1.0}, (vec2){.x = 0.5, .y = 0.25}),
                   (vec2){.x = 0.5, .y = 0.15625}, TEST_EPS);
    assert_vec2_eq(vec2_reflect((vec2){.x = 1.0, .y = -1.0}, (vec2){.x = 0.0, .y = 1.0}), (vec2){.x = 1.0, .y = 1.0}, TEST_EPS);

    ASSERT_FLOAT_EQ(vec2_dot((vec2){.x = 1.0, .y = 2.0}, (vec2){.x = 3.0, .y = 4.0}), (VECTOR_TYPE)11.0, TEST_EPS);
    ASSERT_FLOAT_EQ(vec2_sqrlen((vec2){.x = 3.0, .y = 4.0}), (VECTOR_TYPE)25.0, TEST_EPS);
    ASSERT_FLOAT_EQ(vec2_len((vec2){.x = 3.0, .y = 4.0}), (VECTOR_TYPE)5.0, TEST_EPS);

    assert_vec2_eq(vec2_norm((vec2){.x = 3.0, .y = 4.0}), (vec2){.x = 0.6, .y = 0.8}, (VECTOR_TYPE)1e-4);
    assert_vec2_eq(vec2_norm_ex((vec2){.x = 0.0, .y = 0.0}, (VECTOR_TYPE)1e-6, (vec2){.x = 9.0, .y = 9.0}), (vec2){.x = 9.0, .y = 9.0},
                   TEST_EPS);

    ASSERT_TRUE(vec2_eq((vec2){.x = 1.0, .y = 2.0}, (vec2){.x = 1.0, .y = 2.0}));
    ASSERT_TRUE(!vec2_eq((vec2){.x = 1.0, .y = 2.0}, (vec2){.x = 1.0 + 1e-6, .y = 2.0}));
    ASSERT_TRUE(vec2_eq_ex((vec2){.x = 1.0, .y = 2.0}, (vec2){.x = 1.001, .y = 1.999}, (VECTOR_TYPE)0.01));
}

static void
test_vec3_methods(void)
{
    vec3 a = {.x = (VECTOR_TYPE)2.0, .y = (VECTOR_TYPE)-3.0, .z = (VECTOR_TYPE)4.0};
    vec3 b = {.x = (VECTOR_TYPE)4.0, .y = (VECTOR_TYPE)6.0, .z = (VECTOR_TYPE)-8.0};

    assert_vec3_eq(vec3_add(a, b), (vec3){.x = 6.0, .y = 3.0, .z = -4.0}, TEST_EPS);
    assert_vec3_eq(vec3_sub(a, b), (vec3){.x = -2.0, .y = -9.0, .z = 12.0}, TEST_EPS);
    assert_vec3_eq(vec3_mul(a, b), (vec3){.x = 8.0, .y = -18.0, .z = -32.0}, TEST_EPS);
    assert_vec3_eq(vec3_div(a, b), (vec3){.x = 0.5, .y = -0.5, .z = -0.5}, TEST_EPS);
    assert_vec3_eq(vec3_mod((vec3){.x = 7.0, .y = -7.0, .z = 8.0}, (vec3){.x = 3.0, .y = 3.0, .z = 5.0}),
                   (vec3){.x = 1.0, .y = -1.0, .z = 3.0}, TEST_EPS);
    assert_vec3_eq(vec3_sqrt((vec3){.x = 4.0, .y = 9.0, .z = 16.0}), (vec3){.x = 2.0, .y = 3.0, .z = 4.0}, TEST_EPS);
    assert_vec3_eq(vec3_pow((vec3){.x = 2.0, .y = 3.0, .z = 4.0}, (vec3){.x = 3.0, .y = 2.0, .z = 2.0}),
                   (vec3){.x = 8.0, .y = 9.0, .z = 16.0}, TEST_EPS);
    assert_vec3_eq(vec3_sin((vec3){.x = 0.0, .y = 0.0, .z = 0.0}), (vec3){.x = 0.0, .y = 0.0, .z = 0.0}, TEST_EPS);
    assert_vec3_eq(vec3_cos((vec3){.x = 0.0, .y = 0.0, .z = 0.0}), (vec3){.x = 1.0, .y = 1.0, .z = 1.0}, TEST_EPS);
    assert_vec3_eq(vec3_min(a, b), (vec3){.x = 2.0, .y = -3.0, .z = -8.0}, TEST_EPS);
    assert_vec3_eq(vec3_max(a, b), (vec3){.x = 4.0, .y = 6.0, .z = 4.0}, TEST_EPS);
    assert_vec3_eq(
        vec3_lerp((vec3){.x = 0.0, .y = 10.0, .z = 20.0}, (vec3){.x = 10.0, .y = 20.0, .z = 40.0}, (vec3){.x = 0.25, .y = 0.5, .z = 0.75}),
        (vec3){.x = 2.5, .y = 15.0, .z = 35.0}, TEST_EPS);
    assert_vec3_eq(vec3_floor((vec3){.x = 2.9, .y = -2.1, .z = 4.8}), (vec3){.x = 2.0, .y = -3.0, .z = 4.0}, TEST_EPS);
    assert_vec3_eq(vec3_ceil((vec3){.x = 2.1, .y = -2.9, .z = 4.1}), (vec3){.x = 3.0, .y = -2.0, .z = 5.0}, TEST_EPS);
    assert_vec3_eq(
        vec3_clamp((vec3){.x = -5.0, .y = 5.0, .z = 10.0}, (vec3){.x = -2.0, .y = -1.0, .z = -4.0}, (vec3){.x = 2.0, .y = 3.0, .z = 7.0}),
        (vec3){.x = -2.0, .y = 3.0, .z = 7.0}, TEST_EPS);
    assert_vec3_eq(vec3_abs((vec3){.x = -2.0, .y = 3.0, .z = -4.0}), (vec3){.x = 2.0, .y = 3.0, .z = 4.0}, TEST_EPS);
    assert_vec3_eq(vec3_exp((vec3){.x = 0.0, .y = 1.0, .z = -1.0}),
                   (vec3){.x = 1.0, .y = (VECTOR_TYPE)2.71828183, .z = (VECTOR_TYPE)0.36787944}, (VECTOR_TYPE)1e-4);
    assert_vec3_eq(vec3_tanh((vec3){.x = 0.0, .y = 10.0, .z = -10.0}), (vec3){.x = 0.0, .y = 1.0, .z = -1.0}, (VECTOR_TYPE)1e-3);

    assert_vec3_eq(vec3_init((VECTOR_TYPE)3.0), (vec3){.x = 3.0, .y = 3.0, .z = 3.0}, TEST_EPS);
    assert_vec3_eq(vec3_make((VECTOR_TYPE)1.0, (VECTOR_TYPE)2.0, (VECTOR_TYPE)3.0), (vec3){.x = 1.0, .y = 2.0, .z = 3.0}, TEST_EPS);
    assert_vec3_eq(vec3_fract((vec3){.x = 2.9, .y = -2.1, .z = 4.7}), (vec3){.x = 0.9, .y = 0.9, .z = 0.7}, TEST_EPS);
    assert_vec3_eq(vec3_mix((vec3){.x = 0.0, .y = 10.0, .z = 20.0}, (vec3){.x = 10.0, .y = 20.0, .z = 40.0}, (VECTOR_TYPE)0.25),
                   (vec3){.x = 2.5, .y = 12.5, .z = 25.0}, TEST_EPS);
    assert_vec3_eq(vec3_smoothstep((vec3){.x = 0.0, .y = 0.0, .z = 0.0}, (vec3){.x = 1.0, .y = 1.0, .z = 1.0},
                                   (vec3){.x = 0.5, .y = 0.25, .z = 0.75}),
                   (vec3){.x = 0.5, .y = 0.15625, .z = 0.84375}, TEST_EPS);
    assert_vec3_eq(vec3_reflect((vec3){.x = 1.0, .y = -1.0, .z = 0.0}, (vec3){.x = 0.0, .y = 1.0, .z = 0.0}),
                   (vec3){.x = 1.0, .y = 1.0, .z = 0.0}, TEST_EPS);

    ASSERT_FLOAT_EQ(vec3_dot((vec3){.x = 1.0, .y = 2.0, .z = 3.0}, (vec3){.x = 3.0, .y = 4.0, .z = 5.0}), (VECTOR_TYPE)26.0, TEST_EPS);
    ASSERT_FLOAT_EQ(vec3_sqrlen((vec3){.x = 2.0, .y = 3.0, .z = 6.0}), (VECTOR_TYPE)49.0, TEST_EPS);
    ASSERT_FLOAT_EQ(vec3_len((vec3){.x = 2.0, .y = 3.0, .z = 6.0}), (VECTOR_TYPE)7.0, TEST_EPS);

    assert_vec3_eq(vec3_norm((vec3){.x = 2.0, .y = 3.0, .z = 6.0}), (vec3){.x = 2.0 / 7.0, .y = 3.0 / 7.0, .z = 6.0 / 7.0},
                   (VECTOR_TYPE)1e-4);
    assert_vec3_eq(vec3_norm_ex((vec3){.x = 0.0, .y = 0.0, .z = 0.0}, (VECTOR_TYPE)1e-6, (vec3){.x = 9.0, .y = 9.0, .z = 9.0}),
                   (vec3){.x = 9.0, .y = 9.0, .z = 9.0}, TEST_EPS);

    assert_vec3_eq(vec3_cross((vec3){.x = 1.0, .y = 0.0, .z = 0.0}, (vec3){.x = 0.0, .y = 1.0, .z = 0.0}),
                   (vec3){.x = 0.0, .y = 0.0, .z = 1.0}, TEST_EPS);
    assert_vec3_eq(vec3_cross((vec3){.x = 0.0, .y = 1.0, .z = 0.0}, (vec3){.x = 1.0, .y = 0.0, .z = 0.0}),
                   (vec3){.x = 0.0, .y = 0.0, .z = -1.0}, TEST_EPS);

    vec3 c = vec3_cross((vec3){.x = 2.0, .y = 3.0, .z = 4.0}, (vec3){.x = 5.0, .y = 6.0, .z = 7.0});
    ASSERT_FLOAT_EQ(vec3_dot(c, (vec3){.x = 2.0, .y = 3.0, .z = 4.0}), (VECTOR_TYPE)0.0, (VECTOR_TYPE)1e-4);
    ASSERT_FLOAT_EQ(vec3_dot(c, (vec3){.x = 5.0, .y = 6.0, .z = 7.0}), (VECTOR_TYPE)0.0, (VECTOR_TYPE)1e-4);

    ASSERT_TRUE(vec3_eq((vec3){.x = 1.0, .y = 2.0, .z = 3.0}, (vec3){.x = 1.0, .y = 2.0, .z = 3.0}));
    ASSERT_TRUE(!vec3_eq((vec3){.x = 1.0, .y = 2.0, .z = 3.0}, (vec3){.x = 1.0, .y = 2.0 + 1e-6, .z = 3.0}));
    ASSERT_TRUE(vec3_eq_ex((vec3){.x = 1.0, .y = 2.0, .z = 3.0}, (vec3){.x = 1.001, .y = 1.999, .z = 3.002}, (VECTOR_TYPE)0.01));
}

static void
test_vec4_methods(void)
{
    vec4 a = {.x = (VECTOR_TYPE)2.0, .y = (VECTOR_TYPE)-3.0, .z = (VECTOR_TYPE)4.0, .w = (VECTOR_TYPE)-5.0};
    vec4 b = {.x = (VECTOR_TYPE)4.0, .y = (VECTOR_TYPE)6.0, .z = (VECTOR_TYPE)-8.0, .w = (VECTOR_TYPE)10.0};

    assert_vec4_eq(vec4_add(a, b), (vec4){.x = 6.0, .y = 3.0, .z = -4.0, .w = 5.0}, TEST_EPS);
    assert_vec4_eq(vec4_sub(a, b), (vec4){.x = -2.0, .y = -9.0, .z = 12.0, .w = -15.0}, TEST_EPS);
    assert_vec4_eq(vec4_mul(a, b), (vec4){.x = 8.0, .y = -18.0, .z = -32.0, .w = -50.0}, TEST_EPS);
    assert_vec4_eq(vec4_div(a, b), (vec4){.x = 0.5, .y = -0.5, .z = -0.5, .w = -0.5}, TEST_EPS);
    assert_vec4_eq(vec4_mod((vec4){.x = 7.0, .y = -7.0, .z = 8.0, .w = -8.0}, (vec4){.x = 3.0, .y = 3.0, .z = 5.0, .w = 3.0}),
                   (vec4){.x = 1.0, .y = -1.0, .z = 3.0, .w = -2.0}, TEST_EPS);
    assert_vec4_eq(vec4_sqrt((vec4){.x = 4.0, .y = 9.0, .z = 16.0, .w = 25.0}), (vec4){.x = 2.0, .y = 3.0, .z = 4.0, .w = 5.0}, TEST_EPS);
    assert_vec4_eq(vec4_pow((vec4){.x = 2.0, .y = 3.0, .z = 4.0, .w = 5.0}, (vec4){.x = 3.0, .y = 2.0, .z = 2.0, .w = 2.0}),
                   (vec4){.x = 8.0, .y = 9.0, .z = 16.0, .w = 25.0}, TEST_EPS);
    assert_vec4_eq(vec4_sin((vec4){.x = 0.0, .y = 0.0, .z = 0.0, .w = 0.0}), (vec4){.x = 0.0, .y = 0.0, .z = 0.0, .w = 0.0}, TEST_EPS);
    assert_vec4_eq(vec4_cos((vec4){.x = 0.0, .y = 0.0, .z = 0.0, .w = 0.0}), (vec4){.x = 1.0, .y = 1.0, .z = 1.0, .w = 1.0}, TEST_EPS);
    assert_vec4_eq(vec4_min(a, b), (vec4){.x = 2.0, .y = -3.0, .z = -8.0, .w = -5.0}, TEST_EPS);
    assert_vec4_eq(vec4_max(a, b), (vec4){.x = 4.0, .y = 6.0, .z = 4.0, .w = 10.0}, TEST_EPS);
    assert_vec4_eq(vec4_lerp((vec4){.x = 0.0, .y = 10.0, .z = 20.0, .w = 30.0}, (vec4){.x = 10.0, .y = 20.0, .z = 40.0, .w = 50.0},
                             (vec4){.x = 0.25, .y = 0.5, .z = 0.75, .w = 0.1}),
                   (vec4){.x = 2.5, .y = 15.0, .z = 35.0, .w = 32.0}, TEST_EPS);
    assert_vec4_eq(vec4_floor((vec4){.x = 2.9, .y = -2.1, .z = 4.8, .w = -4.2}), (vec4){.x = 2.0, .y = -3.0, .z = 4.0, .w = -5.0},
                   TEST_EPS);
    assert_vec4_eq(vec4_ceil((vec4){.x = 2.1, .y = -2.9, .z = 4.1, .w = -4.8}), (vec4){.x = 3.0, .y = -2.0, .z = 5.0, .w = -4.0}, TEST_EPS);
    assert_vec4_eq(vec4_clamp((vec4){.x = -5.0, .y = 5.0, .z = 10.0, .w = -10.0}, (vec4){.x = -2.0, .y = -1.0, .z = -4.0, .w = -8.0},
                              (vec4){.x = 2.0, .y = 3.0, .z = 7.0, .w = -1.0}),
                   (vec4){.x = -2.0, .y = 3.0, .z = 7.0, .w = -8.0}, TEST_EPS);
    assert_vec4_eq(vec4_abs((vec4){.x = -1.0, .y = 2.0, .z = -3.0, .w = 4.0}), (vec4){.x = 1.0, .y = 2.0, .z = 3.0, .w = 4.0}, TEST_EPS);
    assert_vec4_eq(vec4_exp((vec4){.x = 0.0, .y = 1.0, .z = -1.0, .w = 2.0}),
                   (vec4){.x = 1.0, .y = (VECTOR_TYPE)2.71828183, .z = (VECTOR_TYPE)0.36787944, .w = (VECTOR_TYPE)7.38905610},
                   (VECTOR_TYPE)1e-4);
    assert_vec4_eq(vec4_tanh((vec4){.x = 0.0, .y = 10.0, .z = -10.0, .w = 0.5}),
                   (vec4){.x = 0.0, .y = 1.0, .z = -1.0, .w = (VECTOR_TYPE)0.46211716}, (VECTOR_TYPE)1e-3);

    assert_vec4_eq(vec4_init((VECTOR_TYPE)3.0), (vec4){.x = 3.0, .y = 3.0, .z = 3.0, .w = 3.0}, TEST_EPS);
    assert_vec4_eq(vec4_make((VECTOR_TYPE)1.0, (VECTOR_TYPE)2.0, (VECTOR_TYPE)3.0, (VECTOR_TYPE)4.0),
                   (vec4){.x = 1.0, .y = 2.0, .z = 3.0, .w = 4.0}, TEST_EPS);
    assert_vec4_eq(vec4_fract((vec4){.x = 2.9, .y = -2.1, .z = 4.7, .w = -3.3}),
                   (vec4){.x = 0.9, .y = 0.9, .z = 0.7, .w = 0.7}, TEST_EPS);
    assert_vec4_eq(vec4_mix((vec4){.x = 0.0, .y = 10.0, .z = 20.0, .w = 30.0}, (vec4){.x = 10.0, .y = 20.0, .z = 40.0, .w = 50.0},
                            (VECTOR_TYPE)0.25),
                   (vec4){.x = 2.5, .y = 12.5, .z = 25.0, .w = 35.0}, TEST_EPS);
    assert_vec4_eq(vec4_smoothstep((vec4){.x = 0.0, .y = 0.0, .z = 0.0, .w = 0.0}, (vec4){.x = 1.0, .y = 1.0, .z = 1.0, .w = 1.0},
                                   (vec4){.x = 0.5, .y = 0.25, .z = 0.75, .w = 0.5}),
                   (vec4){.x = 0.5, .y = 0.15625, .z = 0.84375, .w = 0.5}, TEST_EPS);
    assert_vec4_eq(vec4_reflect((vec4){.x = 1.0, .y = -1.0, .z = 0.0, .w = 0.0}, (vec4){.x = 0.0, .y = 1.0, .z = 0.0, .w = 0.0}),
                   (vec4){.x = 1.0, .y = 1.0, .z = 0.0, .w = 0.0}, TEST_EPS);

    ASSERT_FLOAT_EQ(vec4_dot((vec4){.x = 1.0, .y = 2.0, .z = 3.0, .w = 4.0}, (vec4){.x = 3.0, .y = 4.0, .z = 5.0, .w = 6.0}),
                    (VECTOR_TYPE)50.0, TEST_EPS);
    ASSERT_FLOAT_EQ(vec4_sqrlen((vec4){.x = 1.0, .y = 2.0, .z = 2.0, .w = 4.0}), (VECTOR_TYPE)25.0, TEST_EPS);
    ASSERT_FLOAT_EQ(vec4_len((vec4){.x = 1.0, .y = 2.0, .z = 2.0, .w = 4.0}), (VECTOR_TYPE)5.0, TEST_EPS);

    assert_vec4_eq(vec4_norm((vec4){.x = 1.0, .y = 2.0, .z = 2.0, .w = 4.0}), (vec4){.x = 0.2, .y = 0.4, .z = 0.4, .w = 0.8},
                   (VECTOR_TYPE)1e-4);
    assert_vec4_eq(
        vec4_norm_ex((vec4){.x = 0.0, .y = 0.0, .z = 0.0, .w = 0.0}, (VECTOR_TYPE)1e-6, (vec4){.x = 9.0, .y = 9.0, .z = 9.0, .w = 9.0}),
        (vec4){.x = 9.0, .y = 9.0, .z = 9.0, .w = 9.0}, TEST_EPS);

    ASSERT_TRUE(vec4_eq((vec4){.x = 1.0, .y = 2.0, .z = 3.0, .w = 4.0}, (vec4){.x = 1.0, .y = 2.0, .z = 3.0, .w = 4.0}));
    ASSERT_TRUE(!vec4_eq((vec4){.x = 1.0, .y = 2.0, .z = 3.0, .w = 4.0}, (vec4){.x = 1.0, .y = 2.0, .z = 3.0, .w = 4.0 + 1e-6}));
    ASSERT_TRUE(vec4_eq_ex((vec4){.x = 1.0, .y = 2.0, .z = 3.0, .w = 4.0}, (vec4){.x = 1.001, .y = 1.999, .z = 3.002, .w = 4.005},
                           (VECTOR_TYPE)0.01));
}

static void
assert_mat2_eq(mat2 a, mat2 b, VECTOR_TYPE eps)
{
    ASSERT_FLOAT_EQ(a._11, b._11, eps);
    ASSERT_FLOAT_EQ(a._12, b._12, eps);
    ASSERT_FLOAT_EQ(a._21, b._21, eps);
    ASSERT_FLOAT_EQ(a._22, b._22, eps);
}

static void
assert_mat3_eq(mat3 a, mat3 b, VECTOR_TYPE eps)
{
    ASSERT_FLOAT_EQ(a._11, b._11, eps);
    ASSERT_FLOAT_EQ(a._12, b._12, eps);
    ASSERT_FLOAT_EQ(a._13, b._13, eps);
    ASSERT_FLOAT_EQ(a._21, b._21, eps);
    ASSERT_FLOAT_EQ(a._22, b._22, eps);
    ASSERT_FLOAT_EQ(a._23, b._23, eps);
    ASSERT_FLOAT_EQ(a._31, b._31, eps);
    ASSERT_FLOAT_EQ(a._32, b._32, eps);
    ASSERT_FLOAT_EQ(a._33, b._33, eps);
}

static void
test_mat2_methods(void)
{
    mat2 z = mat2_zero();
    assert_mat2_eq(z, (mat2){._11 = 0.0, ._12 = 0.0, ._21 = 0.0, ._22 = 0.0}, TEST_EPS);

    mat2 id = mat2_id();
    assert_mat2_eq(id, (mat2){._11 = 1.0, ._12 = 0.0, ._21 = 0.0, ._22 = 1.0}, TEST_EPS);

    mat2 from_v4 = mat2_from_vec4((vec4){.x = 1.0, .y = 2.0, .z = 3.0, .w = 4.0});
    assert_mat2_eq(from_v4, (mat2){._11 = 1.0, ._12 = 2.0, ._21 = 3.0, ._22 = 4.0}, TEST_EPS);

    mat2 a = (mat2){._11 = 1.0, ._12 = 2.0, ._21 = 3.0, ._22 = 4.0};
    mat2 b = (mat2){._11 = 5.0, ._12 = 6.0, ._21 = 7.0, ._22 = 8.0};
    assert_mat2_eq(mat2_mul(a, b), (mat2){._11 = 19.0, ._12 = 22.0, ._21 = 43.0, ._22 = 50.0}, TEST_EPS);
    assert_mat2_eq(mat2_mul(id, a), a, TEST_EPS);
    assert_mat2_eq(mat2_mul(a, id), a, TEST_EPS);

    vec2 v = {.x = 2.0, .y = -1.0};
    assert_vec2_eq(mat2_mul_vec2(id, v), v, TEST_EPS);
    assert_vec2_eq(mat2_mul_vec2((mat2){._11 = 0.0, ._12 = -1.0, ._21 = 1.0, ._22 = 0.0}, (vec2){.x = 1.0, .y = 0.0}),
                   (vec2){.x = 0.0, .y = 1.0}, TEST_EPS);
}

static void
test_mat3_methods(void)
{
    mat3 z = mat3_zero();
    assert_mat3_eq(z, (mat3){._11 = 0.0, ._12 = 0.0, ._13 = 0.0, ._21 = 0.0, ._22 = 0.0, ._23 = 0.0, ._31 = 0.0, ._32 = 0.0, ._33 = 0.0},
                   TEST_EPS);

    mat3 id = mat3_id();
    assert_mat3_eq(id, (mat3){._11 = 1.0, ._12 = 0.0, ._13 = 0.0, ._21 = 0.0, ._22 = 1.0, ._23 = 0.0, ._31 = 0.0, ._32 = 0.0, ._33 = 1.0},
                   TEST_EPS);

    mat3 a = (mat3){._11 = 1.0, ._12 = 2.0, ._13 = 3.0, ._21 = 4.0, ._22 = 5.0, ._23 = 6.0, ._31 = 7.0, ._32 = 8.0, ._33 = 9.0};
    mat3 b = (mat3){._11 = 9.0, ._12 = 8.0, ._13 = 7.0, ._21 = 6.0, ._22 = 5.0, ._23 = 4.0, ._31 = 3.0, ._32 = 2.0, ._33 = 1.0};
    assert_mat3_eq(
        mat3_mul(a, b),
        (mat3){._11 = 30.0, ._12 = 24.0, ._13 = 18.0, ._21 = 84.0, ._22 = 69.0, ._23 = 54.0, ._31 = 138.0, ._32 = 114.0, ._33 = 90.0},
        TEST_EPS);
    assert_mat3_eq(mat3_mul(id, a), a, TEST_EPS);
    assert_mat3_eq(mat3_mul(a, id), a, TEST_EPS);

    vec3 v = {.x = 3.0, .y = -2.0, .z = 5.0};
    assert_vec3_eq(mat3_mul_vec3(id, v), v, TEST_EPS);

    mat3 perm = (mat3){._11 = 0.0, ._12 = 1.0, ._13 = 0.0, ._21 = 0.0, ._22 = 0.0, ._23 = 1.0, ._31 = 1.0, ._32 = 0.0, ._33 = 0.0};
    assert_vec3_eq(mat3_mul_vec3(perm, (vec3){.x = 1.0, .y = 2.0, .z = 3.0}), (vec3){.x = 2.0, .y = 3.0, .z = 1.0}, TEST_EPS);
}

int main(void)
{
    test_scalar_helpers();
    test_swizzle();
    test_vec2_methods();
    test_vec3_methods();
    test_vec4_methods();
    test_mat2_methods();
    test_mat3_methods();

    const int passed = g_assert_total - g_assert_failed;
    printf("\n[RESULT] %d/%d asserts passed\n", passed, g_assert_total);
    return g_assert_failed == 0 ? 0 : 1;
}
