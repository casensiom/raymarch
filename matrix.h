#ifndef _MATRIX_H_
#define _MATRIX_H_

// clang-format off

#include <math.h>
#include <stdbool.h>

#include "vector.h"

#ifndef MATRIX_TYPE
#    define MATRIX_TYPE VECTOR_TYPE
#endif
#define MATRIX_VAL_0 (MATRIX_TYPE)0
#define MATRIX_VAL_1 (MATRIX_TYPE)1

#ifndef MATRIX_EXPORT
#    define MATRIX_EXPORT static inline
#endif
#define MATRIX_PRIVATE static inline

typedef union {
    struct {
        MATRIX_TYPE _11, _12;
        MATRIX_TYPE _21, _22;
    };
    vec2        v[2];
    MATRIX_TYPE m[2][2];
    MATRIX_TYPE c[4];
} mat2;

typedef union {
    struct {
        MATRIX_TYPE _11, _12, _13;
        MATRIX_TYPE _21, _22, _23;
        MATRIX_TYPE _31, _32, _33;
    };
    vec3        v[3];
    MATRIX_TYPE m[3][3];
    MATRIX_TYPE c[9];
} mat3;

typedef union {
    struct {
        MATRIX_TYPE _11, _12, _13, _14;
        MATRIX_TYPE _21, _22, _23, _24;
        MATRIX_TYPE _31, _32, _33, _34;
        MATRIX_TYPE _41, _42, _43, _44;
    };
    vec4        v[4];
    MATRIX_TYPE m[4][4];
    MATRIX_TYPE c[16];
} mat4;

MATRIX_EXPORT mat2 mat2_zero();
MATRIX_EXPORT mat2 mat2_id();
MATRIX_EXPORT mat2 mat2_from_vec4(vec4 v);
MATRIX_EXPORT mat2 mat2_mul(mat2 a, mat2 b);
MATRIX_EXPORT vec2 mat2_mul_vec2(mat2 m, vec2 v);

MATRIX_EXPORT mat3 mat3_zero();
MATRIX_EXPORT mat3 mat3_id();
MATRIX_EXPORT mat3 mat3_mul(mat3 a, mat3 b);
MATRIX_EXPORT vec3 mat3_mul_vec3(mat3 m, vec3 v);

#ifdef MATRIX_IMPLEMENTATION

MATRIX_EXPORT mat2
mat2_zero() {
    return (mat2){._11 = MATRIX_VAL_0, ._12 = MATRIX_VAL_0, ._21 = MATRIX_VAL_0, ._22 = MATRIX_VAL_0};
}
MATRIX_EXPORT mat2
mat2_id() {
    return (mat2){._11 = MATRIX_VAL_1, ._12 = MATRIX_VAL_0, ._21 = MATRIX_VAL_0, ._22 = MATRIX_VAL_1};
}
MATRIX_EXPORT mat2 mat2_from_vec4(vec4 v) {
    return (mat2){._11 = v.x,
                  ._12 = v.y,
                  ._21 = v.z,
                  ._22 = v.w};
}
MATRIX_EXPORT mat2
mat2_mul(mat2 a, mat2 b) {
    return (mat2){._11 = a._11 * b._11 + a._12 * b._21,
                  ._12 = a._11 * b._12 + a._12 * b._22,
                  ._21 = a._21 * b._11 + a._22 * b._21,
                  ._22 = a._21 * b._12 + a._22 * b._22};
}
MATRIX_EXPORT vec2
mat2_mul_vec2(mat2 m, vec2 v) {
    return (vec2){.x = vec2_dot(m.v[0], v), .y = vec2_dot(m.v[1], v)};
}



MATRIX_EXPORT mat3
mat3_zero() {
    return (mat3){  ._11 = MATRIX_VAL_0, ._12 = MATRIX_VAL_0, ._13 = MATRIX_VAL_0, 
                    ._21 = MATRIX_VAL_0, ._22 = MATRIX_VAL_0, ._23 = MATRIX_VAL_0, 
                    ._31 = MATRIX_VAL_0, ._32 = MATRIX_VAL_0, ._33 = MATRIX_VAL_0
                };
}
MATRIX_EXPORT mat3
mat3_id() {
    return (mat3){  ._11 = MATRIX_VAL_1, ._12 = MATRIX_VAL_0, ._13 = MATRIX_VAL_0, 
                    ._21 = MATRIX_VAL_0, ._22 = MATRIX_VAL_1, ._23 = MATRIX_VAL_0, 
                    ._31 = MATRIX_VAL_0, ._32 = MATRIX_VAL_0, ._33 = MATRIX_VAL_1
                };
}
MATRIX_EXPORT mat3
mat3_mul(mat3 a, mat3 b) {
    return (mat3){  ._11 = a._11 * b._11 + a._12 * b._21 + a._13 * b._31,
                    ._12 = a._11 * b._12 + a._12 * b._22 + a._13 * b._32,
                    ._13 = a._11 * b._13 + a._12 * b._23 + a._13 * b._33,
                    ._21 = a._21 * b._11 + a._22 * b._21 + a._23 * b._31,
                    ._22 = a._21 * b._12 + a._22 * b._22 + a._23 * b._32,
                    ._23 = a._21 * b._13 + a._22 * b._23 + a._23 * b._33,
                    ._31 = a._31 * b._11 + a._32 * b._21 + a._33 * b._31,
                    ._32 = a._31 * b._12 + a._32 * b._22 + a._33 * b._32,
                    ._33 = a._31 * b._13 + a._32 * b._23 + a._33 * b._33
                };
}
MATRIX_EXPORT vec3
mat3_mul_vec3(mat3 m, vec3 v) {
    return (vec3){.x = vec3_dot(m.v[0], v), .y = vec3_dot(m.v[1], v), .z = vec3_dot(m.v[2], v)};
}

#endif

#endif    // _MATRIX_H_