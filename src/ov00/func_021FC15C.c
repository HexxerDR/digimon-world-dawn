#include "types.h"
#include "ov00_t.h"

extern s32 sub_020304f4(void);
extern s32 sub_02030574(void);
extern s32 sub_020305b8(u8);
extern s32 sub_020305fc(u8);
extern s32 sub_02030640(u8);

s32 func_ov00_021FC15C(s32 a, s32 b)
{
    s32 v;
    if (a == 9999) {
        v = sub_020304f4();
    } else if (a < 2000) {
        v = sub_02030574();
    } else if (a < 2102) {
        v = sub_020305b8(a - 2000);
    } else if (a < 2200) {
        v = sub_020305fc(a - 2102);
    } else {
        v = sub_02030640(a - 2200);
    }
    if (b == -1) {
        return v == 0;
    }
    return v >= b;
}
