/* The bit patterns behind INFINITY, NAN and HUGE_VAL of <math.h> (float.c of CodeWarrior's C library), data only.
 * Public code: pokebw2, lib/msl/src/float.c (the same three objects in the same order), written with the types of the
 * fossil-fighters headers, which the other files of the C library use here. */
#include <math.h>

int __float_nan[]   = {0x7FFFFFFF};
int __float_huge[]  = {0x7F800000};
int __double_huge[] = {0, 0x7FF00000};
