#include "types.h"

/* 0x0217EC5C, 0x80 bytes (cleared on its own in 0x02067828) */
typedef struct {
    u16 ids[8];      /* 0x00 */
    s32 w10[8];      /* 0x10 */
    u16 slotX[8];    /* 0x30 */
    u16 slotY[8];    /* 0x40 */
    u16 markX[5];    /* 0x50 */
    u16 markY[5];    /* 0x5a */
    s32 marks[5];    /* 0x64 */
    u16 x;           /* 0x78 */
    u16 y;           /* 0x7a */
    s32 frame;       /* 0x7c */
} Panel02073C64;

typedef struct {
    u8 pad0[0x24c];
    Panel02073C64 panel; /* 0x24c */
} Work02073C64;

extern Work02073C64 g_arm9_0217EA10;
extern s16 g_02119200[];
extern void sub_0207a6a4(s32, s32, s32, s32, s32, s32);
extern u16 sub_0207a944(s32, s32, s32, s32, s32);
extern void sub_0207D260(s32, u16);
extern void sub_0207d320(s32, u16);
extern void sub_02073b6c(s32, s32, s32);
extern u32 *sub_02032ea0(void);

void func_arm9_02073C64(u16 x, u16 y, u16 z)
{
    Panel02073C64 *p = &g_arm9_0217EA10.panel;
    u32 *t;
    s32 i;
    s32 j;

    g_arm9_0217EA10.panel.x = x;
    g_arm9_0217EA10.panel.y = y;
    if (g_arm9_0217EA10.panel.frame != -1) {
        sub_0207a6a4(0x1f0, x + 8, y + 0x68, z, 0, p->frame);
    } else {
        p->frame = sub_0207a944(0x1f1, 0x18, 0x98, z, 0);
    }
    sub_0207D260(p->frame, 3);
    sub_0207d320(p->frame, 0x3f);
    for (i = 0, j = 0; i < 5; j += 2, i++) {
        p->markX[i] = x;
        p->markY[i] = y;
        if (p->marks[i] != -1) {
            sub_0207a6a4(0x1f0, x + g_02119200[j], y + g_02119200[j + 1], z, 0, p->marks[i]);
        } else {
            p->marks[i] = sub_0207a944(0x1f0, x + g_02119200[j], y + g_02119200[j + 1], z, 0);
        }
        sub_0207D260(p->marks[i], 3);
        sub_0207d320(p->marks[i], 0x3f);
    }
    sub_02073b6c(0, x, y);
    sub_02073b6c(1, x, y);
    sub_02073b6c(2, x, y);
    sub_02073b6c(3, x, y);
    sub_02073b6c(4, x, y);
    sub_02073b6c(5, x, y);
    t = sub_02032ea0();
    for (i = 0; i < 8; i++) {
        if (t[i] == 0) {
            p->ids[i] = 0xffff;
            p->slotX[i] = x;
            p->slotY[i] = y;
            p->w10[i] = 0;
        }
    }
}
