#include "types.h"
#include "arm9_aa.h"

extern s32 sub_0205f2cc(u32);
extern s32 sub_0205f294(s32);
extern s32 sub_0205f034(u32);
extern s32 sub_0205f4f4(u32);
extern s32 sub_0205f4bc(s32);
extern u16 data_02139CF8[][4];

u8 func_arm9_0205EE2C(u32 id, s32 n)
{
    s32 r;
    s32 v;
    u16 (*tab)[4];

    if (n <= 0) {
        return 0;
    }
    if (id < 0x56) {
        return 1;
    }
    if (id >= 0x56 && id < 0x8f) {
        tab = data_02139CF8;
        r = sub_0205f2cc(id);
        if (r == -1) {
            if (n > 0) {
                r = sub_0205f294(r);
                if (r == -1) {
                    return 0;
                }
                v = (s16)(n + (s16)tab[r][3]);
                if (v > 99 || v < 0) {
                    return 0;
                }
                return 1;
            }
            return 0;
        }
    } else if (id >= 0x8f && id < 0x121) {
            r = sub_0205f034(id);
            if (r == 0) {
                return 0;
            }
            if (n < 0) {
                return 0;
            }
            return r >= n;
    } else if (id >= 0x121 && id < 0x1a4) {
            r = sub_0205f4f4(id);
            if (r != -1) {
                return 0;
            }
            r = sub_0205f4bc(r);
            return r != -1;
    }
    return 0;
}
