/*
 * Gives the musl math functions names of their own, so that they never collide with the C
 * runtime's functions of the same name. code/detmath.h declares them under these names.
 */
#ifndef OPENTS_MUSL_NAMES_H
#define OPENTS_MUSL_NAMES_H

#define sin     musl_sin
#define cos     musl_cos
#define tan     musl_tan
#define asin    musl_asin
#define acos    musl_acos
#define atan    musl_atan
#define atan2   musl_atan2
#define pow     musl_pow
#define log     musl_log
#define floor   musl_floor
#define scalbn  musl_scalbn
#define fabs    musl_fabs
#define sqrt    musl_sqrt

#define __sin               musl___sin
#define __cos               musl___cos
#define __tan               musl___tan
#define __rem_pio2          musl___rem_pio2
#define __rem_pio2_large    musl___rem_pio2_large
#define __math_oflow        musl___math_oflow
#define __math_uflow        musl___math_uflow
#define __math_xflow        musl___math_xflow
#define __math_invalid      musl___math_invalid
#define __math_divzero      musl___math_divzero
#define __pow_log_data      musl___pow_log_data
#define __exp_data          musl___exp_data
#define __log_data          musl___log_data

#endif
