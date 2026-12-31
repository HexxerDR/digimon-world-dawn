/* abs (arith.c of CodeWarrior's C library, compiled with -ipa file).
 * Public code: fossil-fighters, libs/msl/src/arith.c, unchanged. The game does not link labs. */
#include <arith.h>

int abs(int __x) {
    return __x < 0 ? -__x : __x;
}

long labs(long __x) {
    return __x < 0 ? -__x : __x;
}
