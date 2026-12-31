#include "types.h"

extern s32 sub_02093BB0(s32);
extern u32 sub_02093B38(void);
extern s32 sub_02083C74(void);
extern s32 sub_02095C0C(s32);
extern s32 sub_02095710(s32, s32);
extern s32 sub_02095B68(s32);
extern s32 sub_020959E0(s32);
extern s32 sub_020958C0(s32);

s32 func_arm9_02095DF8(void) {
    s32 p;
    s32 r4;
    s32 v;

    p = sub_02093BB0(0x10);
    r4 = sub_02093B38();
    v = sub_02083C74();
    if (r4 == 2 && v == 3) {
        r4 = sub_02095C0C(p);
    } else if (r4 == 6) {
        r4 = sub_02095710(p, r4);
    } else if (v == 3 || v == 6) {
        r4 = sub_02095710(p, r4);
        if (r4 == 7) {
        } else if (r4 == 3) {
            r4 = sub_02095B68(p);
        } else if (r4 == 4) {
            r4 = sub_020959E0(p);
        } else if (r4 == 5) {
            r4 = sub_020958C0(p);
        }
    }
    return r4;
}
