#pragma once

#include "log2.h"

/*
 * Exponentially weighted moving average (EWMA)
 *
 * This implements a fixed-precision EWMA algorithm, with both the
 * precision and fall-off coefficient determined at compile-time
 * and built into the generated helper funtions.
 *
 * The first argument to the macro is the name that will be used
 * for the struct and helper functions.
 *
 * The second argument, the precision, expresses how many bits are
 * used for the fractional part of the fixed-precision values.
 *
 * The third argument, the weight reciprocal, determines how the
 * new values will be weighed vs. the old state, new values will
 * get weight 1/weight_rcp and old values 1-1/weight_rcp. Note
 * that this parameter must be a power of two for efficiency.
 */

#define S_DSP_DECLARE_EWMA(name, _precision, _weight_rcp)                      \
        struct s_dsp_##name##_ewma {                                           \
                unsigned long internal;                                        \
        };                                                                     \
        static inline void s_dsp_##name##_ewma_init(                           \
                        struct s_dsp_##name##_ewma *e) {                       \
                e->internal = 0;                                               \
        }                                                                      \
        static inline unsigned long s_dsp_##name##_ewma_read(                  \
                        struct s_dsp_##name##_ewma *e) {                       \
                return e->internal >> (_precision);                            \
        }                                                                      \
        static inline void s_dsp_##name##_ewma_add(                            \
                        struct s_dsp_##name##_ewma *e, unsigned long val) {    \
                const unsigned long weight_rcp = s_dsp_ilog2(_weight_rcp);     \
                const unsigned long precision = (_precision);                  \
                unsigned long internal = e->internal;                          \
                                                                               \
                if (internal) {                                                \
                        e->internal = (((internal << weight_rcp) - internal) + \
                                       (val << precision)) >>                  \
                                      weight_rcp;                              \
                } else {                                                       \
                        e->internal = val << precision;                        \
                }                                                              \
        }                                                                      \
        _Static_assert(_precision < 30, "precision too high");                 \
        _Static_assert(s_dsp_is_power_of_2(_weight_rcp),                       \
                       "weight reciprocal must be a power of 2")
