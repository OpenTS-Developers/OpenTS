/* Stands in for musl's features.h, which the vendored math sources include for "hidden". */
#ifndef OPENTS_MUSL_FEATURES_H
#define OPENTS_MUSL_FEATURES_H

#include "musl_names.h"

#define hidden

/*
 * The results must not depend on the processor, so no fused multiply-add path is taken. Every
 * source reaches this header, so log.c and log_data.c agree on the size of the log table.
 */
#undef __FP_FAST_FMA
#undef __FP_FAST_FMAF

#endif
