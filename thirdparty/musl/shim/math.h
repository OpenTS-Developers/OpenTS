/*
 * Stands in for <math.h> while the vendored musl math sources compile, so that they see only
 * their own functions and never the C runtime's declarations or inline definitions.
 */
#ifndef OPENTS_MUSL_MATH_H
#define OPENTS_MUSL_MATH_H

#include "features.h"
#include <emmintrin.h>
#include <float.h>
#include <stdint.h>

/*
 * Every operation rounds to its own type. The Win32 build still uses x87 instructions for some
 * double arithmetic, which round normal-range results the same as SSE2 only while
 * Reset_Float_State keeps the x87 unit at 53-bit precision.
 */
#if defined(_M_IX86) && (!defined(_M_IX86_FP) || _M_IX86_FP < 2)
#error The musl math sources need SSE2 arithmetic.
#endif
#undef FLT_EVAL_METHOD
#define FLT_EVAL_METHOD 0
typedef double double_t;
typedef float float_t;

#define M_PI_2 1.57079632679489661923
#define INFINITY ((float)(1e300 * 1e300))
#define NAN (INFINITY * 0.0f)
#define isnan(x) ((x) != (x))

double sin(double);
double cos(double);
double tan(double);
double asin(double);
double acos(double);
double atan(double);
double atan2(double, double);
double pow(double, double);
double log(double);
double floor(double);
double scalbn(double, int);
double fabs(double);

/* The square root instruction rounds correctly, so it agrees on every processor. */
static __inline double sqrt(double x) { return _mm_cvtsd_f64(_mm_sqrt_sd(_mm_set_sd(x), _mm_set_sd(x))); }

#endif
