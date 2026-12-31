/* scalbn: x times 2 to the power n (CodeWarrior's C library).
 * Public code: fossil-fighters, libs/msl/src/extras.c. Unchanged. */
#include <math.h>

double scalbn(double x, int n) {
    double value;
    int exp;

    value = frexp(x, &exp);
    exp += n;

    return ldexp(value, exp);
}
