/* atan2, the outer function of __ieee754_atan2 (fdlibm's w_atan2.c, as built into CodeWarrior's C library).
 * Our own C, written like w_pow.c of the fossil-fighters project (arm9_0202559c). */
#include <math.h>

double atan2(double y, double x) {
    return __ieee754_atan2(y, x);
}
