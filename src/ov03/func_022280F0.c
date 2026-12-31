#include "types.h"

/* Thumb, CodeWarrior 1.2/sp2 family. For a positive count, calls the function pointer at 0x022522EC with it; otherwise returns 0. */
extern s32 (*data_022522EC)(s32);

s32 func_ov03_022280F0(void *unused, s32 n) {
    if (n > 0) {
        return data_022522EC(n);
    }
    return 0;
}
