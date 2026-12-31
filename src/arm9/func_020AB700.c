#include "types.h"

extern u32 sub_020B14F4(void *);
extern s32 sub_0201DCC0(void *, void *);
extern u8 *sub_0208DE2C(void *);
extern u8 data_0212AC00[];

BOOL func_arm9_020AB700(u8 *s, s32 v, u8 *out, u8 **pp) {
    u8 *r4;
    u16 w;

    out[1] = 2;
    w = v;
    *(u16 *)(out + 2) = ((w >> 8) & 0xff) | ((w << 8) & 0xff00);
    r4 = NULL;
    if (s != NULL) {
        *(u32 *)(out + 4) = sub_020B14F4(s);
    } else {
        *(u32 *)(out + 4) = 0;
    }
    if (*(u32 *)(out + 4) == 0xffffffff) {
        if (sub_0201DCC0(s, data_0212AC00) != 0) {
            r4 = sub_0208DE2C(s);
            if (r4 == NULL) {
                return 0;
            }
            *(u32 *)(out + 4) = ***(u32 ***)(r4 + 0xc);
        }
    }
    if (pp != NULL) {
        *pp = r4;
    }
    return 1;
}
