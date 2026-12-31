#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[0x1e];
    s32 w20[6];
    s32 w38;
    s32 w3c[6];
    s32 w54[3];
    s32 w60;
    s32 w64;
    s32 w68;
    u8 pad6c[8];
    u16 h74;
    u8 pad76[0x466];
} P_0206D0DC;

extern P_0206D0DC g_arm9_0217F9A0[];

void func_arm9_0206D0DC(s16 idx)
{
    P_0206D0DC *p = &g_arm9_0217F9A0[idx];
    s32 i;

    if ((p->b1 & 1) == 0) {
        return;
    }
    i = 0;
    if ((p->h74 & 1) != 0) {
        do {
            sub_0207ad14(p->w20[i]);
            sub_0207ad14(p->w3c[i]);
            i++;
        } while (i < 6);
        sub_0207ad14(p->w60);
        sub_0207ad14(p->w68);
    } else {
        do {
            sub_0207ac54(p->w20[i]);
            sub_0207ac54(p->w3c[i]);
            i++;
        } while (i < 6);
        sub_0207ac54(p->w60);
        sub_0207ac54(p->w68);
    }
}
