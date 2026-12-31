#include "types.h"

typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[4];
    s16 h6;
    u8 pad8[0x52 - 0x8];
    s16 h52;
    u8 pad54[0x340 - 0x54];
    s16 a340[0x74 / 2];
    s32 a3b4[6];
    s16 a3cc[6];
    u8 pad3d8[0x3e0 - 0x3d8];
} E020710D0;

extern E020710D0 g_arm9_0217F5C0[];
extern u16 data_02139CF8[][4];
extern s16 sub_0205f678(s16 *, void *);
extern s32 sub_020734d8(s16);

void func_arm9_020710D0(s16 idx, s32 k, s32 p3)
{
    s32 i;
    s32 n;
    E020710D0 *e = &g_arm9_0217F5C0[idx];

    if ((e->b1 & 1) == 0) {
        return;
    }
    e->b1 = e->b1 | 2;
    switch (k) {
    case 0:
        e->h6 = sub_0205f678(e->a340, data_02139CF8);
        break;
    case 1:
        e->h6 = sub_0205f678(e->a340, data_02139CF8);
        break;
    case 2:
        e->h6 = sub_0205f678(e->a340, data_02139CF8);
        break;
    }
    e->h52 = p3;
    n = 6;
    i = 0;
    if (e->h6 < 6) {
        n = e->h6;
    }
    if (n <= 0) {
        return;
    }
    do {
        e->a3b4[i] = sub_020734d8(e->a340[e->h52 + i] + 0x56);
        e->a3cc[i] = i;
        i++;
    } while (i < n);
}
