
/* fabs, Sun's fdlibm s_fabs.c as built into CodeWarrior's C library.
 * Public code: fossil-fighters, libs/msl/src/math/s_fabs.c. Unchanged. */
/* @(#)s_fabs.c 1.3 95/01/18 */
/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunSoft, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================

/*
 * fabs(x) returns the absolute value of x.
 */

#include <math.h>

double fabs(double x) {
    __HI(x) &= 0x7fffffff;
    return x;
}
