/*
 * Stands in for musl's src/internal/libm.h when the vendored math sources compile with MSVC.
 * The macros and helpers below are musl's, with the long double and GNU C parts left out;
 * see ../COPYRIGHT.
 */
#ifndef _LIBM_H
#define _LIBM_H

#include "musl_names.h"
#include <stdint.h>
#include <float.h>
#include <math.h>
#include "features.h"

#define WANT_ROUNDING 1
#define WANT_SNAN 0
#define issignalingf_inline(x) 0
#define issignaling_inline(x) 0
#define TOINT_INTRINSICS 0

#define predict_true(x) (x)
#define predict_false(x) (x)

static __inline float eval_as_float(float x)
{
	float y = x;
	return y;
}

static __inline double eval_as_double(double x)
{
	double y = x;
	return y;
}

static __inline float fp_barrierf(float x)
{
	volatile float y = x;
	return y;
}

static __inline double fp_barrier(double x)
{
	volatile double y = x;
	return y;
}

static __inline void fp_force_evalf(float x)
{
	volatile float y;
	y = x;
}

static __inline void fp_force_eval(double x)
{
	volatile double y;
	y = x;
}

#define FORCE_EVAL(x) do {                        \
	if (sizeof(x) == sizeof(float)) {         \
		fp_force_evalf((float)(x));       \
	} else {                                  \
		fp_force_eval((double)(x));       \
	}                                         \
} while(0)

static __inline uint32_t musl_asuint(float f) { union { float f; uint32_t i; } u; u.f = f; return u.i; }
static __inline float musl_asfloat(uint32_t i) { union { uint32_t i; float f; } u; u.i = i; return u.f; }
static __inline uint64_t musl_asuint64(double f) { union { double f; uint64_t i; } u; u.f = f; return u.i; }
static __inline double musl_asdouble(uint64_t i) { union { uint64_t i; double f; } u; u.i = i; return u.f; }

#define asuint(f) musl_asuint(f)
#define asfloat(i) musl_asfloat(i)
#define asuint64(f) musl_asuint64(f)
#define asdouble(i) musl_asdouble(i)

#define EXTRACT_WORDS(hi,lo,d)                    \
do {                                              \
  uint64_t __u = asuint64(d);                     \
  (hi) = __u >> 32;                               \
  (lo) = (uint32_t)__u;                           \
} while (0)

#define GET_HIGH_WORD(hi,d)                       \
do {                                              \
  (hi) = asuint64(d) >> 32;                       \
} while (0)

#define GET_LOW_WORD(lo,d)                        \
do {                                              \
  (lo) = (uint32_t)asuint64(d);                   \
} while (0)

#define INSERT_WORDS(d,hi,lo)                     \
do {                                              \
  (d) = asdouble(((uint64_t)(hi)<<32) | (uint32_t)(lo)); \
} while (0)

#define SET_HIGH_WORD(d,hi)                       \
  INSERT_WORDS(d, hi, (uint32_t)asuint64(d))

#define SET_LOW_WORD(d,lo)                        \
  INSERT_WORDS(d, asuint64(d)>>32, lo)

#define GET_FLOAT_WORD(w,d)                       \
do {                                              \
  (w) = asuint(d);                                \
} while (0)

#define SET_FLOAT_WORD(d,w)                       \
do {                                              \
  (d) = asfloat(w);                               \
} while (0)

hidden int    __rem_pio2_large(double*,double*,int,int,int);
hidden int    __rem_pio2(double,double*);
hidden double __sin(double,double,int);
hidden double __cos(double,double);
hidden double __tan(double,double,int);

hidden double __math_xflow(uint32_t, double);
hidden double __math_uflow(uint32_t);
hidden double __math_oflow(uint32_t);
hidden double __math_divzero(uint32_t);
hidden double __math_invalid(double);

#endif
