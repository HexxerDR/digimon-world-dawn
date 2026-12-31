#include "types.h"

/* Thumb. Same state check as func_0222ACA8 at 0x02252478, but the helper is called with (0, 0, 0). */
extern s32 data_02252478;
extern s32 func_02006B84(void);
extern s32 func_02006B98(s32 v);
extern s32 func_0208450C(s32 a, s32 b, s32 c);

s32 func_ov03_0222ACE8(void) {
    s32 r4 = func_02006B84();
    if (data_02252478 == 5) {
        if (func_0208450C(0, 0, 0) == 3) {
            data_02252478 = 4;
            func_02006B98(r4);
            return 1;
        }
    }
    func_02006B98(r4);
    return 0;
}
