#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[0xa];
    s32 w0c[2];
    u8 pad14[8];
    s32 w1c[3];
    u8 pad28[0xba];
    u16 he2;
    u8 pad_e4[0xd0];
} E02068E00;

extern E02068E00 g_arm9_0217F258[];
extern void sub_0207ad14(s32);
extern void sub_0207ac54(s32);
extern void sub_02050304(u8, s32, s32, s32);

void func_arm9_02068E00(s16 idx)
{
    E02068E00 *o = &g_arm9_0217F258[idx];
    s32 i;

    if ((o->b1 & 1) == 0) {
        return;
    }
    if ((o->he2 & 1) != 0) {
        for (i = 0; i < 2; i++) {
            sub_0207ad14(o->w0c[i]);
        }
        for (i = 0; i < 3; i++) {
            sub_0207ad14(o->w1c[i]);
        }
    } else {
        for (i = 0; i < 2; i++) {
            sub_0207ac54(o->w0c[i]);
        }
        for (i = 0; i < 3; i++) {
            sub_0207ac54(o->w1c[i]);
        }
    }
    sub_02050304(o->b0, 1, 999, 999);
    sub_02050304(o->b0, 2, 999, 999);
}
