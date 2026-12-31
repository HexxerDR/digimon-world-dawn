#include "types.h"
#include "ov17_e.h"

typedef struct {
    u8 pad0[0x34];
    s32 w34;
    u8 pad38[0x54 - 0x38];
    s32 w54;
    u8 pad58[0x64 - 0x58];
    s32 ids[2];
} R022A7798;

s32 sub_02080abc(u8);
R022A7798 *sub_02082478(s32);
s32 sub_0202b8b0(s32);
void sub_0204bfa4(s32);
void sub_02062370(s32);
void sub_0204c98c(s16, s32, s16);
void sub_0204c214(void);
extern s32 D_022A7E00[];

void func_ov17_022A7798(u8 a, s32 b, s32 c)
{
    s32 t;
    s32 i;
    R022A7798 *r;
    s32 fl;
    fl = sub_02080abc(a);
    r = sub_02082478(D_022A7E00[2]);
    if (r->w54 != -1) {
        return;
    }
    t = sub_0202b8b0(c);
    if (fl & 2) {
        r->w54 = 0x270f;
        sub_0204bfa4(3);
    } else {
        if (t > -1) {
            r->w54 = t;
            sub_0204bfa4(1);
        }
    }
    if (r->w34 == b) {
        return;
    }
    for (i = 0; i < 2; i++) {
        sub_02062370(r->ids[i]);
        sub_0204c98c(i * 0x10 + 0xa00, 0x10, -15);
    }
    sub_0204c98c(b * 0x10 + 0xa00, 0x10, 0);
    sub_0204c214();
    r->w34 = b;
}
