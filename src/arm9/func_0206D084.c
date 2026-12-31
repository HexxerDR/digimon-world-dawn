#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[0x4c6];
    s32 w4c8[4];
    u8 pad_4d8[4];
} P_0206D084;

extern P_0206D084 g_arm9_0217F9A0[];

void func_arm9_0206D084(s16 idx)
{
    P_0206D084 *p = &g_arm9_0217F9A0[idx];
    if ((p->b1 & 1) == 0) {
        return;
    }
    sub_0205fc44(p->w4c8[0]);
    sub_0205fc44(p->w4c8[1]);
    sub_0205fc44(p->w4c8[2]);
    sub_0205fc44(p->w4c8[3]);
    sub_0201A154((u8 *)p, 0, sizeof(P_0206D084));
}
