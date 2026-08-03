// clang-format off

#include <math.h>
#include <stdbool.h>

#ifndef _VECTOR_H_
#define _VECTOR_H_

#ifndef VECTOR_TYPE
#define VECTOR_TYPE float
#endif
#define VECTOR_EPS ((VECTOR_TYPE)1e-5)

#ifndef VEC_EXPORT
#define VEC_EXPORT static inline
#endif
#define VEC_PRIVATE static inline

typedef union {
    struct { VECTOR_TYPE x, y; };
    VECTOR_TYPE c[2];
} vec2;

typedef union {
    struct { VECTOR_TYPE x, y, z; };
    struct { vec2 xy; VECTOR_TYPE __pad1; };
    struct { VECTOR_TYPE __pad2; vec2 yz; };
    VECTOR_TYPE c[3];
} vec3;

typedef union {
    struct { VECTOR_TYPE x, y, z, w; };
    struct { vec2 xy; vec2 zw; };
    struct { VECTOR_TYPE __pad1; vec2 yz; VECTOR_TYPE __pad2; };
    struct { vec3 xyz; VECTOR_TYPE __pad3; };
    struct { VECTOR_TYPE __pad4; vec3 yzw; };
    VECTOR_TYPE c[4];
} vec4;

#define VECTOR_PICK_NAME(_1,_2,_3,_4,NAME,...) NAME
#define VECTOR_GET(v, ...)           VECTOR_PICK_NAME(__VA_ARGS__, VECTOR_GET_V4, VECTOR_GET_V3, VECTOR_GET_V2, VECTOR_GET_V1)(v, __VA_ARGS__)
#define VECTOR_GET_V1(v, a)          (float)((v).a)
#define VECTOR_GET_V2(v, a, b)       (vec2){ .x = (v).a, .y = (v).b }
#define VECTOR_GET_V3(v, a, b, c)    (vec3){ .x = (v).a, .y = (v).b, .z = (v).c }
#define VECTOR_GET_V4(v, a, b, c, d) (vec4){ .x = (v).a, .y = (v).b, .z = (v).c, .w = (v).d }

// Examples:
// vec3 v = (vec3){ .x = 1.0f, .y = 2.0f, .z = 3.0f };
// vec3 r1 = VECTOR_GET(v, z, y, x);    // like v.zyx in GLSL
// vec2 r2 = VECTOR_GET(v, y, x);       // like v.yx
// vec4 r4 = VECTOR_GET(v, x, x, y, z); // repetitions also works

VEC_PRIVATE VECTOR_TYPE vec_mod(VECTOR_TYPE a, VECTOR_TYPE b);
VEC_PRIVATE VECTOR_TYPE vec_sqrt(VECTOR_TYPE a);
VEC_PRIVATE VECTOR_TYPE vec_pow(VECTOR_TYPE base, VECTOR_TYPE exp);
VEC_PRIVATE VECTOR_TYPE vec_sin(VECTOR_TYPE a);
VEC_PRIVATE VECTOR_TYPE vec_cos(VECTOR_TYPE a);
VEC_PRIVATE VECTOR_TYPE vec_floor(VECTOR_TYPE a);
VEC_PRIVATE VECTOR_TYPE vec_ceil(VECTOR_TYPE a);
VEC_PRIVATE VECTOR_TYPE vec_fract(VECTOR_TYPE a);
VEC_PRIVATE VECTOR_TYPE vec_min(VECTOR_TYPE a, VECTOR_TYPE b);
VEC_PRIVATE VECTOR_TYPE vec_max(VECTOR_TYPE a, VECTOR_TYPE b);
VEC_PRIVATE VECTOR_TYPE vec_lerp(VECTOR_TYPE a, VECTOR_TYPE b, VECTOR_TYPE t);
VEC_PRIVATE VECTOR_TYPE vec_clamp(VECTOR_TYPE v, VECTOR_TYPE a, VECTOR_TYPE b);
VEC_PRIVATE VECTOR_TYPE vec_abs(VECTOR_TYPE a);
VEC_PRIVATE VECTOR_TYPE vec_exp(VECTOR_TYPE a);
VEC_PRIVATE VECTOR_TYPE vec_tanh(VECTOR_TYPE a);
VEC_PRIVATE VECTOR_TYPE vec_mix(VECTOR_TYPE a, VECTOR_TYPE b, VECTOR_TYPE f);
VEC_PRIVATE VECTOR_TYPE vec_smoothstep(VECTOR_TYPE edge0, VECTOR_TYPE edge1, VECTOR_TYPE x);

VEC_EXPORT vec2 vec2_make(VECTOR_TYPE a, VECTOR_TYPE b);
VEC_EXPORT vec2 vec2_init(VECTOR_TYPE a);
VEC_EXPORT vec2 vec2_add(vec2 a, vec2 b);
VEC_EXPORT vec2 vec2_sub(vec2 a, vec2 b);
VEC_EXPORT vec2 vec2_mul(vec2 a, vec2 b);
VEC_EXPORT vec2 vec2_div(vec2 a, vec2 b);
VEC_EXPORT vec2 vec2_mod(vec2 a, vec2 b);
VEC_EXPORT vec2 vec2_sqrt(vec2 a);
VEC_EXPORT vec2 vec2_pow(vec2 base, vec2 exp);
VEC_EXPORT vec2 vec2_sin(vec2 a);
VEC_EXPORT vec2 vec2_cos(vec2 a);
VEC_EXPORT vec2 vec2_min(vec2 a, vec2 b);
VEC_EXPORT vec2 vec2_max(vec2 a, vec2 b);
VEC_EXPORT vec2 vec2_lerp(vec2 a, vec2 b, vec2 t);
VEC_EXPORT vec2 vec2_floor(vec2 a);
VEC_EXPORT vec2 vec2_ceil(vec2 a);
VEC_EXPORT vec2 vec2_fract(vec2 a);
VEC_EXPORT vec2 vec2_clamp(vec2 x, vec2 a, vec2 b);
VEC_EXPORT vec2 vec2_abs(vec2 a);
VEC_EXPORT vec2 vec2_exp(vec2 a);
VEC_EXPORT vec2 vec2_tanh(vec2 a);
VEC_EXPORT vec2 vec2_mix(vec2 a, vec2 b, VECTOR_TYPE f);
VEC_EXPORT vec2 vec2_smoothstep(vec2 a, vec2 b, vec2 f);
VEC_EXPORT VECTOR_TYPE vec2_sqrlen(vec2 a);
VEC_EXPORT VECTOR_TYPE vec2_len(vec2 a);
VEC_EXPORT VECTOR_TYPE vec2_dot(vec2 a, vec2 b);
VEC_EXPORT vec2 vec2_norm(vec2 a);
VEC_EXPORT vec2 vec2_norm_ex(vec2 a, VECTOR_TYPE eps, vec2 fallback);
VEC_EXPORT bool vec2_eq(vec2 a, vec2 b);
VEC_EXPORT bool vec2_eq_ex(vec2 a, vec2 b, VECTOR_TYPE eps);
VEC_EXPORT vec2 vec2_reflect(vec2 I, vec2 N);

VEC_EXPORT vec3 vec3_make(VECTOR_TYPE a, VECTOR_TYPE b, VECTOR_TYPE c);
VEC_EXPORT vec3 vec3_init(VECTOR_TYPE a);
VEC_EXPORT vec3 vec3_add(vec3 a, vec3 b);
VEC_EXPORT vec3 vec3_sub(vec3 a, vec3 b);
VEC_EXPORT vec3 vec3_mul(vec3 a, vec3 b);
VEC_EXPORT vec3 vec3_div(vec3 a, vec3 b);
VEC_EXPORT vec3 vec3_mod(vec3 a, vec3 b);
VEC_EXPORT vec3 vec3_sqrt(vec3 a);
VEC_EXPORT vec3 vec3_pow(vec3 base, vec3 exp);
VEC_EXPORT vec3 vec3_sin(vec3 a);
VEC_EXPORT vec3 vec3_cos(vec3 a);
VEC_EXPORT vec3 vec3_min(vec3 a, vec3 b);
VEC_EXPORT vec3 vec3_max(vec3 a, vec3 b);
VEC_EXPORT vec3 vec3_lerp(vec3 a, vec3 b, vec3 t);
VEC_EXPORT vec3 vec3_floor(vec3 a);
VEC_EXPORT vec3 vec3_ceil(vec3 a);
VEC_EXPORT vec3 vec3_fract(vec3 a);
VEC_EXPORT vec3 vec3_clamp(vec3 x, vec3 a, vec3 b);
VEC_EXPORT vec3 vec3_abs(vec3 a);
VEC_EXPORT vec3 vec3_exp(vec3 a);
VEC_EXPORT vec3 vec3_tanh(vec3 a);
VEC_EXPORT vec3 vec3_mix(vec3 a, vec3 b, VECTOR_TYPE f);
VEC_EXPORT vec3 ve3_smoothstep(vec3 a, vec3 b, vec3 f);
VEC_EXPORT VECTOR_TYPE vec3_sqrlen(vec3 a);
VEC_EXPORT VECTOR_TYPE vec3_len(vec3 a);
VEC_EXPORT VECTOR_TYPE vec3_dot(vec3 a, vec3 b);
VEC_EXPORT vec3 vec3_norm(vec3 a);
VEC_EXPORT vec3 vec3_norm_ex(vec3 a, VECTOR_TYPE eps, vec3 fallback);
VEC_EXPORT bool vec3_eq(vec3 a, vec3 b);
VEC_EXPORT bool vec3_eq_ex(vec3 a, vec3 b, VECTOR_TYPE eps);
VEC_EXPORT vec3 vec3_cross(vec3 a, vec3 b);
VEC_EXPORT vec3 vec3_reflect(vec3 I, vec3 N);

VEC_EXPORT vec4 vec4_make(VECTOR_TYPE a, VECTOR_TYPE b, VECTOR_TYPE c, VECTOR_TYPE d);
VEC_EXPORT vec4 vec4_init(VECTOR_TYPE a);
VEC_EXPORT vec4 vec4_add(vec4 a, vec4 b);
VEC_EXPORT vec4 vec4_sub(vec4 a, vec4 b);
VEC_EXPORT vec4 vec4_mul(vec4 a, vec4 b);
VEC_EXPORT vec4 vec4_div(vec4 a, vec4 b);
VEC_EXPORT vec4 vec4_mod(vec4 a, vec4 b);
VEC_EXPORT vec4 vec4_sqrt(vec4 a);
VEC_EXPORT vec4 vec4_pow(vec4 base, vec4 exp);
VEC_EXPORT vec4 vec4_sin(vec4 a);
VEC_EXPORT vec4 vec4_cos(vec4 a);
VEC_EXPORT vec4 vec4_min(vec4 a, vec4 b);
VEC_EXPORT vec4 vec4_max(vec4 a, vec4 b);
VEC_EXPORT vec4 vec4_lerp(vec4 a, vec4 b, vec4 t);
VEC_EXPORT vec4 vec4_floor(vec4 a);
VEC_EXPORT vec4 vec4_ceil(vec4 a);
VEC_EXPORT vec4 vec4_fract(vec4 a);
VEC_EXPORT vec4 vec4_clamp(vec4 x, vec4 a, vec4 b);
VEC_EXPORT vec4 vec4_abs(vec4 a);
VEC_EXPORT vec4 vec4_exp(vec4 a);
VEC_EXPORT vec4 vec4_tanh(vec4 a);
VEC_EXPORT vec4 vec4_mix(vec4 a, vec4 b, VECTOR_TYPE f);
VEC_EXPORT vec4 vec4_smoothstep(vec4 a, vec4 b, vec4 f);
VEC_EXPORT VECTOR_TYPE vec4_sqrlen(vec4 a);
VEC_EXPORT VECTOR_TYPE vec4_len(vec4 a);
VEC_EXPORT VECTOR_TYPE vec4_dot(vec4 a, vec4 b);
VEC_EXPORT vec4 vec4_norm(vec4 a);
VEC_EXPORT vec4 vec4_norm_ex(vec4 a, VECTOR_TYPE eps, vec4 fallback);
VEC_EXPORT bool vec4_eq(vec4 a, vec4 b);
VEC_EXPORT bool vec4_eq_ex(vec4 a, vec4 b, VECTOR_TYPE eps);
VEC_EXPORT vec4 vec4_reflect(vec4 I, vec4 N);

#ifdef VECTOR_IMPLEMENTATION

VEC_PRIVATE long long ipow(long long base, long long exp)
{
    long long result = 1;
    for (;;)
    {
        if (exp & 1)
            result *= base;
        exp >>= 1;
        if (!exp)
            break;
        base *= base;
    }

    return result;
}

VEC_PRIVATE VECTOR_TYPE vec_mod(VECTOR_TYPE a, VECTOR_TYPE b) {
    return _Generic((a),
        float: fmodf(a, b),
        double: fmod(a, b),
        long double: fmodl(a, b),
        default: (VECTOR_TYPE)((long long)a % (long long)b)
    );
}

VEC_PRIVATE VECTOR_TYPE vec_sqrt(VECTOR_TYPE a) { 
    return _Generic((a), 
        float: sqrtf(a), 
        double: sqrt(a), 
        long double: sqrtl(a),
        default: (VECTOR_TYPE)sqrt((double)a)
    );
}

VEC_PRIVATE VECTOR_TYPE vec_pow(VECTOR_TYPE base, VECTOR_TYPE exp) {
    return _Generic((base),
        float: powf(base, exp),
        double: pow(base, exp),
        long double: powl(base, exp),
        default: ipow((long long)base, (long long)exp)
    );
}

VEC_PRIVATE VECTOR_TYPE vec_sin(VECTOR_TYPE a) { 
    return _Generic((a), 
        float: sinf(a), 
        double: sin(a), 
        long double: sinl(a),
        default: (VECTOR_TYPE)sin((double)a)
    );
}

VEC_PRIVATE VECTOR_TYPE vec_cos(VECTOR_TYPE a) { 
    return _Generic((a), 
        float: cosf(a), 
        double: cos(a), 
        long double: cosl(a),
        default: (VECTOR_TYPE)cos((double)a)
    );
}

VEC_PRIVATE VECTOR_TYPE vec_floor(VECTOR_TYPE a) { 
    return _Generic((a), 
        float: floorf(a), 
        double: floor(a), 
        long double: floorl(a),
        default: a
    );
}

VEC_PRIVATE VECTOR_TYPE vec_ceil(VECTOR_TYPE a) { 
    return _Generic((a), 
        float: ceilf(a), 
        double: ceil(a), 
        long double: ceill(a),
        default: a
    );
}

VEC_PRIVATE VECTOR_TYPE vec_fract(VECTOR_TYPE a) { 
    return _Generic((a), 
        float: a - floorf(a), 
        double: a - floor(a), 
        long double: a - floorl(a),
        default: a
    );
}

VEC_PRIVATE VECTOR_TYPE vec_exp(VECTOR_TYPE a) {
    return _Generic((a), 
        float: expf(a), 
        double: exp(a), 
        long double: expl(a),
        default: a
    );
}

VEC_PRIVATE VECTOR_TYPE vec_tanh(VECTOR_TYPE a) {
    return _Generic((a), 
        float: tanhf(a), 
        double: tanh(a), 
        long double: tanhl(a),
        default: a
    );
}

VEC_PRIVATE VECTOR_TYPE vec_min(VECTOR_TYPE a, VECTOR_TYPE b) { return a < b ? a : b; }
VEC_PRIVATE VECTOR_TYPE vec_max(VECTOR_TYPE a, VECTOR_TYPE b) { return a > b ? a : b; }
VEC_PRIVATE VECTOR_TYPE vec_lerp(VECTOR_TYPE a, VECTOR_TYPE b, VECTOR_TYPE t) { return a + (b - a) * t; }
VEC_PRIVATE VECTOR_TYPE vec_clamp(VECTOR_TYPE v, VECTOR_TYPE a, VECTOR_TYPE b) {  return (v < a) ? a : ((v > b) ? b : v); }
VEC_PRIVATE VECTOR_TYPE vec_abs(VECTOR_TYPE a) { return a < 0 ? -a : a; }
VEC_PRIVATE VECTOR_TYPE vec_mix(VECTOR_TYPE a, VECTOR_TYPE b, VECTOR_TYPE f) { return (a + (b - a) * f); }
VEC_PRIVATE VECTOR_TYPE vec_smoothstep(VECTOR_TYPE edge0, VECTOR_TYPE edge1, VECTOR_TYPE x) {
    float t = vec_clamp((x - edge0) / (edge1 - edge0), 0, 1);
    return t * t * (3.0 - 2.0 * t);
}


VEC_EXPORT vec2 vec2_make(VECTOR_TYPE a, VECTOR_TYPE b) { return (vec2){ .x = a, .y = b}; }
VEC_EXPORT vec2 vec2_init(VECTOR_TYPE a) { return (vec2){           .x = a,                        .y = a}; }
VEC_EXPORT vec2 vec2_add(vec2 a, vec2 b) { return (vec2){           .x = a.x + b.x,                .y = a.y + b.y}; }
VEC_EXPORT vec2 vec2_sub(vec2 a, vec2 b) { return (vec2){           .x = a.x - b.x,                .y = a.y - b.y}; }
VEC_EXPORT vec2 vec2_mul(vec2 a, vec2 b) { return (vec2){           .x = a.x * b.x,                .y = a.y * b.y}; }
VEC_EXPORT vec2 vec2_div(vec2 a, vec2 b) { return (vec2){           .x = a.x / b.x,                .y = a.y / b.y}; }
VEC_EXPORT vec2 vec2_mod(vec2 a, vec2 b) { return (vec2){           .x = vec_mod(a.x, b.x),        .y = vec_mod(a.y, b.y) }; }
VEC_EXPORT vec2 vec2_sqrt(vec2 a) { return (vec2){                  .x = vec_sqrt(a.x),            .y = vec_sqrt(a.y) }; }
VEC_EXPORT vec2 vec2_pow(vec2 a, vec2 b) { return (vec2){           .x = vec_pow(a.x, b.x),        .y = vec_pow(a.y, b.y) }; }
VEC_EXPORT vec2 vec2_sin(vec2 a) { return (vec2){                   .x = vec_sin(a.x),             .y = vec_sin(a.y) }; }
VEC_EXPORT vec2 vec2_cos(vec2 a) { return (vec2){                   .x = vec_cos(a.x),             .y = vec_cos(a.y) }; }
VEC_EXPORT vec2 vec2_min(vec2 a, vec2 b) { return (vec2){           .x = vec_min(a.x, b.x),        .y = vec_min(a.y, b.y) }; }
VEC_EXPORT vec2 vec2_max(vec2 a, vec2 b) { return (vec2){           .x = vec_max(a.x, b.x),        .y = vec_max(a.y, b.y) }; }
VEC_EXPORT vec2 vec2_lerp(vec2 a, vec2 b, vec2 t) { return (vec2){  .x = vec_lerp(a.x, b.x, t.x),  .y = vec_lerp(a.y, b.y, t.y) }; }
VEC_EXPORT vec2 vec2_floor(vec2 a) { return (vec2){                 .x = vec_floor(a.x),           .y = vec_floor(a.y) }; }
VEC_EXPORT vec2 vec2_ceil(vec2 a) { return (vec2){                  .x = vec_ceil(a.x),            .y = vec_ceil(a.y) }; }
VEC_EXPORT vec2 vec2_fract(vec2 a) { return (vec2){                 .x = vec_fract(a.x),           .y = vec_fract(a.y)}; }
VEC_EXPORT vec2 vec2_clamp(vec2 v, vec2 a, vec2 b) { return (vec2){ .x = vec_clamp(v.x, a.x, b.x), .y = vec_clamp(v.y, a.y, b.y) }; }
VEC_EXPORT vec2 vec2_abs(vec2 a) { return (vec2){                   .x = vec_abs(a.x),             .y = vec_abs(a.y) }; }
VEC_EXPORT vec2 vec2_exp(vec2 a) { return (vec2){                   .x = vec_exp(a.x),             .y = vec_exp(a.y) }; }
VEC_EXPORT vec2 vec2_tanh(vec2 a) { return (vec2){                  .x = vec_tanh(a.x),            .y = vec_tanh(a.y) }; }
VEC_EXPORT vec2 vec2_mix(vec2 a, vec2 b, VECTOR_TYPE f) { return (vec2){.x = vec_mix(a.x, b.x, f), .y = vec_mix(a.y, b.y, f) }; }
VEC_EXPORT vec2 vec2_smoothstep(vec2 a, vec2 b, vec2 f) { return (vec2){.x = vec_smoothstep(a.x, b.x, f.x), .y = vec_smoothstep(a.y, b.y, f.y) }; }
VEC_EXPORT VECTOR_TYPE vec2_sqrlen(vec2 a) { return vec2_dot(a, a); }
VEC_EXPORT VECTOR_TYPE vec2_len(vec2 a) { return vec_sqrt(vec2_sqrlen(a)); }
VEC_EXPORT VECTOR_TYPE vec2_dot(vec2 a, vec2 b) { return a.x*b.x + a.y*b.y; }
VEC_EXPORT bool vec2_eq(vec2 a, vec2 b) {  return (vec2_eq_ex(a, b, 0)); }
VEC_EXPORT bool vec2_eq_ex(vec2 a, vec2 b, VECTOR_TYPE eps) {  return (vec_abs(b.x - a.x) <= eps && vec_abs(b.y - a.y) <= eps); }
VEC_EXPORT vec2 vec2_norm(vec2 a) { return vec2_norm_ex(a, VECTOR_EPS, (vec2){0} ); }
VEC_EXPORT vec2 vec2_norm_ex(vec2 a, VECTOR_TYPE eps, vec2 fallback) { 
    float l = vec2_len(a);
    if (vec_abs(l) <= eps) return fallback;
    return vec2_div(a, (vec2){.x=l, .y=l});
}
VEC_EXPORT vec2 vec2_reflect(vec2 I, vec2 N) { return vec2_sub(I, vec2_mul(vec2_init(2.0 * vec2_dot(N, I)), N)); }

VEC_EXPORT vec3 vec3_make(VECTOR_TYPE a, VECTOR_TYPE b, VECTOR_TYPE c) { return (vec3){ .x = a, .y = b, .z = c }; }
VEC_EXPORT vec3 vec3_init(VECTOR_TYPE a) { return (vec3){           .x = a,                        .y = a,                        .z = a }; }
VEC_EXPORT vec3 vec3_add(vec3 a, vec3 b) { return (vec3){           .x = a.x + b.x,                .y = a.y + b.y,                .z = a.z + b.z }; }
VEC_EXPORT vec3 vec3_sub(vec3 a, vec3 b) { return (vec3){           .x = a.x - b.x,                .y = a.y - b.y,                .z = a.z - b.z }; }
VEC_EXPORT vec3 vec3_mul(vec3 a, vec3 b) { return (vec3){           .x = a.x * b.x,                .y = a.y * b.y,                .z = a.z * b.z }; }
VEC_EXPORT vec3 vec3_div(vec3 a, vec3 b) { return (vec3){           .x = a.x / b.x,                .y = a.y / b.y,                .z = a.z / b.z }; }
VEC_EXPORT vec3 vec3_mod(vec3 a, vec3 b) { return (vec3){           .x = vec_mod(a.x, b.x),        .y = vec_mod(a.y, b.y),        .z = vec_mod(a.z, b.z) }; }
VEC_EXPORT vec3 vec3_sqrt(vec3 a) { return (vec3){                  .x = vec_sqrt(a.x),            .y = vec_sqrt(a.y),            .z = vec_sqrt(a.z) }; }
VEC_EXPORT vec3 vec3_pow(vec3 a, vec3 b) { return (vec3){           .x = vec_pow(a.x, b.x),        .y = vec_pow(a.y, b.y),        .z = vec_pow(a.z, b.z) }; }
VEC_EXPORT vec3 vec3_sin(vec3 a) { return (vec3){                   .x = vec_sin(a.x),             .y = vec_sin(a.y),             .z = vec_sin(a.z) }; }
VEC_EXPORT vec3 vec3_cos(vec3 a) { return (vec3){                   .x = vec_cos(a.x),             .y = vec_cos(a.y),             .z = vec_cos(a.z) }; }
VEC_EXPORT vec3 vec3_min(vec3 a, vec3 b) { return (vec3){           .x = vec_min(a.x, b.x),        .y = vec_min(a.y, b.y),        .z = vec_min(a.z, b.z) }; }
VEC_EXPORT vec3 vec3_max(vec3 a, vec3 b) { return (vec3){           .x = vec_max(a.x, b.x),        .y = vec_max(a.y, b.y),        .z = vec_max(a.z, b.z) }; }
VEC_EXPORT vec3 vec3_lerp(vec3 a, vec3 b, vec3 t) { return (vec3){  .x = vec_lerp(a.x, b.x, t.x),  .y = vec_lerp(a.y, b.y, t.y),  .z = vec_lerp(a.z, b.z, t.z) }; }
VEC_EXPORT vec3 vec3_floor(vec3 a) { return (vec3){                 .x = vec_floor(a.x),           .y = vec_floor(a.y),           .z = vec_floor(a.z) }; }
VEC_EXPORT vec3 vec3_ceil(vec3 a) { return (vec3){                  .x = vec_ceil(a.x),            .y = vec_ceil(a.y),            .z = vec_ceil(a.z) }; }
VEC_EXPORT vec3 vec3_fract(vec3 a) { return (vec3){                 .x = vec_fract(a.x),           .y = vec_fract(a.y),           .z = vec_fract(a.z)}; }
VEC_EXPORT vec3 vec3_clamp(vec3 v, vec3 a, vec3 b) { return (vec3){ .x = vec_clamp(v.x, a.x, b.x), .y = vec_clamp(v.y, a.y, b.y), .z = vec_clamp(v.z, a.z, b.z) }; }
VEC_EXPORT vec3 vec3_abs(vec3 a){ return (vec3){                    .x = vec_abs(a.x),             .y = vec_abs(a.y),             .z = vec_abs(a.z) }; }
VEC_EXPORT vec3 vec3_exp(vec3 a){ return (vec3){                    .x = vec_exp(a.x),             .y = vec_exp(a.y),             .z = vec_exp(a.z) }; }
VEC_EXPORT vec3 vec3_tanh(vec3 a){ return (vec3){                   .x = vec_tanh(a.x),            .y = vec_tanh(a.y),            .z = vec_tanh(a.z) }; }
VEC_EXPORT vec3 vec3_mix(vec3 a, vec3 b, VECTOR_TYPE f) { return (vec3){.x = vec_mix(a.x, b.x, f), .y = vec_mix(a.y, b.y, f),     .z = vec_mix(a.z, b.z, f) }; }
VEC_EXPORT vec3 vec3_smoothstep(vec3 a, vec3 b, vec3 f) { return (vec3){.x = vec_smoothstep(a.x, b.x, f.x), .y = vec_smoothstep(a.y, b.y, f.y),     .z = vec_smoothstep(a.z, b.z, f.z) }; }
VEC_EXPORT VECTOR_TYPE vec3_sqrlen(vec3 a) { return vec3_dot(a, a); }
VEC_EXPORT VECTOR_TYPE vec3_len(vec3 a) { return vec_sqrt(vec3_sqrlen(a)); }
VEC_EXPORT VECTOR_TYPE vec3_dot(vec3 a, vec3 b) { return a.x*b.x + a.y*b.y + a.z*b.z; }
VEC_EXPORT bool vec3_eq(vec3 a, vec3 b) {  return (vec3_eq_ex(a, b, 0)); }
VEC_EXPORT bool vec3_eq_ex(vec3 a, vec3 b, VECTOR_TYPE eps) {  return (vec_abs(b.x - a.x) <= eps && vec_abs(b.y - a.y) <= eps && vec_abs(b.z - a.z) <= eps); }
VEC_EXPORT vec3 vec3_norm(vec3 a) { return vec3_norm_ex(a, VECTOR_EPS, (vec3){0} ); }
VEC_EXPORT vec3 vec3_norm_ex(vec3 a, VECTOR_TYPE eps, vec3 fallback) { 
    float l = vec3_len(a);
    if (vec_abs(l) <= eps) return fallback;
    return vec3_div(a, (vec3){.x=l, .y=l, .z=l});
}
VEC_EXPORT vec3 vec3_reflect(vec3 I, vec3 N) { return vec3_sub(I, vec3_mul(vec3_init(2.0 * vec3_dot(N, I)), N)); }
VEC_EXPORT vec3 vec3_cross(vec3 a, vec3 b) { 
    return (vec3){.x = a.y * b.z - a.z * b.y,
        .y = a.z * b.x - a.x * b.z,
        .z = a.x * b.y - a.y * b.x
    };
}


VEC_EXPORT vec4 vec4_make(VECTOR_TYPE a, VECTOR_TYPE b, VECTOR_TYPE c, VECTOR_TYPE d) { return (vec4){ .x = a, .y = b, .z = c, .w = d }; }
VEC_EXPORT vec4 vec4_init(VECTOR_TYPE a) { return (vec4){ .x = a, .y = a, .z = a, .w = a }; }
VEC_EXPORT vec4 vec4_add(vec4 a, vec4 b) { return (vec4){           .x = a.x + b.x,                .y = a.y + b.y,                .z = a.z + b.z,                .w = a.w + b.w}; }
VEC_EXPORT vec4 vec4_sub(vec4 a, vec4 b) { return (vec4){           .x = a.x - b.x,                .y = a.y - b.y,                .z = a.z - b.z,                .w = a.w - b.w}; }
VEC_EXPORT vec4 vec4_mul(vec4 a, vec4 b) { return (vec4){           .x = a.x * b.x,                .y = a.y * b.y,                .z = a.z * b.z,                .w = a.w * b.w}; }
VEC_EXPORT vec4 vec4_div(vec4 a, vec4 b) { return (vec4){           .x = a.x / b.x,                .y = a.y / b.y,                .z = a.z / b.z,                .w = a.w / b.w}; }
VEC_EXPORT vec4 vec4_mod(vec4 a, vec4 b) { return (vec4){           .x = vec_mod(a.x, b.x),        .y = vec_mod(a.y, b.y),        .z = vec_mod(a.z, b.z),        .w = vec_mod(a.w, b.w)}; }
VEC_EXPORT vec4 vec4_sqrt(vec4 a) { return (vec4){                  .x = vec_sqrt(a.x),            .y = vec_sqrt(a.y),            .z = vec_sqrt(a.z),            .w = vec_sqrt(a.w)}; }
VEC_EXPORT vec4 vec4_pow(vec4 a, vec4 b) { return (vec4){           .x = vec_pow(a.x, b.x),        .y = vec_pow(a.y, b.y),        .z = vec_pow(a.z, b.z),        .w = vec_pow(a.w, b.w)}; }
VEC_EXPORT vec4 vec4_sin(vec4 a) { return (vec4){                   .x = vec_sin(a.x),             .y = vec_sin(a.y),             .z = vec_sin(a.z),             .w = vec_sin(a.w)}; }
VEC_EXPORT vec4 vec4_cos(vec4 a) { return (vec4){                   .x = vec_cos(a.x),             .y = vec_cos(a.y),             .z = vec_cos(a.z),             .w = vec_cos(a.w)}; }
VEC_EXPORT vec4 vec4_min(vec4 a, vec4 b) { return (vec4){           .x = vec_min(a.x, b.x),        .y = vec_min(a.y, b.y),        .z = vec_min(a.z, b.z),        .w = vec_min(a.w, b.w)}; }
VEC_EXPORT vec4 vec4_max(vec4 a, vec4 b) { return (vec4){           .x = vec_max(a.x, b.x),        .y = vec_max(a.y, b.y),        .z = vec_max(a.z, b.z),        .w = vec_max(a.w, b.w)}; }
VEC_EXPORT vec4 vec4_lerp(vec4 a, vec4 b, vec4 t) { return (vec4){  .x = vec_lerp(a.x, b.x, t.x),  .y = vec_lerp(a.y, b.y, t.y),  .z = vec_lerp(a.z, b.z, t.z),  .w = vec_lerp(a.w, b.w, t.w)}; }
VEC_EXPORT vec4 vec4_floor(vec4 a) { return (vec4){                 .x = vec_floor(a.x),           .y = vec_floor(a.y),           .z = vec_floor(a.z),           .w = vec_floor(a.w)}; }
VEC_EXPORT vec4 vec4_ceil(vec4 a) { return (vec4){                  .x = vec_ceil(a.x),            .y = vec_ceil(a.y),            .z = vec_ceil(a.z),            .w = vec_ceil(a.w)}; }
VEC_EXPORT vec4 vec4_fract(vec4 a) { return (vec4){                 .x = vec_fract(a.x),           .y = vec_fract(a.y),           .z = vec_fract(a.z),           .w = vec_fract(a.w)}; }
VEC_EXPORT vec4 vec4_clamp(vec4 v, vec4 a, vec4 b) { return (vec4){ .x = vec_clamp(v.x, a.x, b.x), .y = vec_clamp(v.y, a.y, b.y), .z = vec_clamp(v.z, a.z, b.z), .w = vec_clamp(v.w, a.w, b.w)}; }
VEC_EXPORT vec4 vec4_abs(vec4 a){ return (vec4){                    .x = vec_abs(a.x),             .y = vec_abs(a.y),             .z = vec_abs(a.z),             .w = vec_abs(a.w) }; }
VEC_EXPORT vec4 vec4_exp(vec4 a){ return (vec4){                    .x = vec_exp(a.x),             .y = vec_exp(a.y),             .z = vec_exp(a.z),             .w = vec_exp(a.w) }; }
VEC_EXPORT vec4 vec4_tanh(vec4 a){ return (vec4){                   .x = vec_tanh(a.x),            .y = vec_tanh(a.y),            .z = vec_tanh(a.z),            .w = vec_tanh(a.w) }; }
VEC_EXPORT vec4 vec4_mix(vec4 a, vec4 b, VECTOR_TYPE f) { return (vec4){.x = vec_mix(a.x, b.x, f), .y = vec_mix(a.y, b.y, f),     .z = vec_mix(a.z, b.z, f),     .w = vec_mix(a.w, b.w, f) }; }
VEC_EXPORT vec4 vec4_smoothstep(vec4 a, vec4 b, vec4 f) { return (vec4){.x = vec_smoothstep(a.x, b.x, f.x), .y = vec_smoothstep(a.y, b.y, f.y), .z = vec_smoothstep(a.z, b.z, f.z), .w = vec_smoothstep(a.w, b.w, f.w) }; }
VEC_EXPORT VECTOR_TYPE vec4_sqrlen(vec4 a) { return vec4_dot(a, a); }
VEC_EXPORT VECTOR_TYPE vec4_len(vec4 a) { return vec_sqrt(vec4_sqrlen(a)); }
VEC_EXPORT VECTOR_TYPE vec4_dot(vec4 a, vec4 b) { return a.x*b.x + a.y*b.y + a.z*b.z + a.w*b.w; }
VEC_EXPORT bool vec4_eq(vec4 a, vec4 b) {  return (vec4_eq_ex(a, b, 0)); }
VEC_EXPORT bool vec4_eq_ex(vec4 a, vec4 b, VECTOR_TYPE eps) {  return (vec_abs(b.x - a.x) <= eps && vec_abs(b.y - a.y) <= eps && vec_abs(b.z - a.z) <= eps && vec_abs(b.w - a.w) <= eps); }
VEC_EXPORT vec4 vec4_norm(vec4 a) {  return vec4_norm_ex(a, VECTOR_EPS, (vec4){0} ); }
VEC_EXPORT vec4 vec4_norm_ex(vec4 a, VECTOR_TYPE eps, vec4 fallback) { 
    float l = vec4_len(a);
    if (vec_abs(l) <= eps) return fallback;
    return vec4_div(a, (vec4){.x=l, .y=l, .z=l, .w=l});
}
VEC_EXPORT vec4 vec4_reflect(vec4 I, vec4 N) { return vec4_sub(I, vec4_mul(vec4_init(2.0 * vec4_dot(N, I)), N)); }

#endif


#endif    //_VECTOR_H_
