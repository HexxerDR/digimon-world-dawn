#include "types.h"

/* Thumb. Reads a state word at 0x02252478; when it is 7 and func_02083F04 returns 3, sets it to 4 and returns 1. */
extern s32 data_02252478;
extern s32 func_02006B84(void);
extern s32 func_02006B98(s32 v);
extern s32 func_02083F04(void);

s32 func_ov03_0222ACA8(void) {
    s32 r4 = func_02006B84();
    if (data_02252478 == 7) {
        if (func_02083F04() == 3) {
            data_02252478 = 4;
            func_02006B98(r4);
            return 1;
        }
    }
    func_02006B98(r4);
    return 0;
}
