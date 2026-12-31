#include "types.h"

/* Thumb, CodeWarrior 1.2/sp2 family. Returns -1 if the first call is negative, else -1 or 0 from the second call's truth value. */
s32 sub_0208d9f4(void);
s32 func_0222A7A4(void);

s32 func_ov03_02228048(void) {
    if (sub_0208d9f4() < 0) {
        return -1;
    }
    if (func_0222A7A4() != 0) {
        return -1;
    }
    return 0;
}
