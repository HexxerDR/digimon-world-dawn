#include "types.h"
#include "arm9_bb.h"

typedef struct CbObj {
    u16 a0;
    s16 x;
    u16 a4;
    s16 y;
} CbObj;

extern u16 g_arm9_021F7C24[];
extern u16 g_arm9_021F7C40[];
extern s16 g_arm9_021F7C60[];
extern s16 g_arm9_021F7C80[];
extern s32 g_arm9_021F7CA0[];

s32 sub_020820cc(s32);
s32 sub_02082090(u16);
CbObj *sub_020cbb94(u8);
s32 sub_020cbb44(s32, s32);
s32 sub_020cbd24(void);
void sub_020cbbd8(s32, s32, s32, s32, s32, s32, s32, s32);
void sub_020cbcfc(void);
void sub_02066c34(u16);
void sub_02062b9c(u8 *, s32);

s32 func_arm9_020CBDC8(void)
{
    s32 x;
    s32 y;
    u16 i;
    u16 j;
    s32 curX;
    s32 curY;
    s32 fp;
    s32 sb;
    CbObj *p;
    CbObj *q;

    for (;;) {
        if (g_arm9_021F7C24[2] == 0) {
            i = 0;
            do {
                x = (s16)sub_020820cc(0x100);
                y = (s16)sub_020820cc(0xc0);
                g_arm9_021F7C80[i] = -1;
                if (x < 0x80) {
                    g_arm9_021F7C80[i] = 1;
                }
                g_arm9_021F7C60[i] = -1;
                if (y < 0x60) {
                    g_arm9_021F7C60[i] = 1;
                }
                sub_020cbb94((u8)i);
                fp = sub_020cbb44(g_arm9_021F7C80[i], g_arm9_021F7C60[i]);
                sb = 2;
                if (g_arm9_021F7C24[3] & 4) {
                    sb = 0;
                }
                if (g_arm9_021F7C24[3] & 8) {
                    sb = 1;
                }
                if (g_arm9_021F7C24[3] & 0x10) {
                    sb = 2;
                }
                if (g_arm9_021F7C24[3] & 0x20) {
                    sb = 3;
                }
                sub_020cbbd8(sub_020cbd24(), x, y, g_arm9_021F7C80[i],
                             g_arm9_021F7C60[i], (u8)i, fp, sb);
                g_arm9_021F7CA0[i] = 0;
                i++;
            } while (i < 16);
            g_arm9_021F7C24[2]++;
        } else if (g_arm9_021F7C24[2] == 1) {
            i = 0;
            do {
                p = sub_020cbb94((u8)i);
                if (!(p->x >= -32 && p->x <= 0x120 && p->y >= -32 && p->y <= 0xe0)) {
                    g_arm9_021F7CA0[i] = 0;
                    if (sub_02082090(0xff) > 0x80) {
                        p->x = 0x110;
                        if (sub_02082090(0xff) > 0x80) {
                            p->x = -16;
                        }
                        p->y = (s16)sub_020820cc(0xc0);
                    } else {
                        p->y = 0x110;
                        if (sub_02082090(0xff) > 0x80) {
                            p->y = -16;
                        }
                        p->x = (s16)sub_020820cc(0x100);
                    }
                    g_arm9_021F7C80[i] = -1;
                    g_arm9_021F7C60[i] = -1;
                    if (p->x < 0x80) {
                        g_arm9_021F7C80[i] = 1;
                    }
                    if (p->y < 0x60) {
                        g_arm9_021F7C60[i] = 1;
                    }
                    q = sub_020cbb94((u8)i);
                    fp = sub_020cbb44(g_arm9_021F7C80[i], g_arm9_021F7C60[i]);
                    sub_02066c34(g_arm9_021F7C40[i]);
                    sub_02062b9c((u8 *)q, fp);
                } else {
                    q = sub_020cbb94((u8)i);
                    q->x = q->x + g_arm9_021F7C80[i];
                    q->y = q->y + g_arm9_021F7C60[i];
                }
                curX = q->x;
                curY = q->y;

                for (j = 0; j < 16; j++) {
                    if (j == i) {
                        continue;
                    }
                    if (g_arm9_021F7CA0[i] & (1 << j)) {
                        continue;
                    }
                    p = sub_020cbb94((u8)j);
                    if (curX > p->x - 16 && curX < p->x + 16 && curY > p->y - 16 && curY < p->y + 16) {
                        g_arm9_021F7C80[j] *= -1;
                        fp = sub_020cbb44(g_arm9_021F7C80[j], g_arm9_021F7C60[j]);
                        sub_02066c34(g_arm9_021F7C40[j]);
                        sub_02062b9c((u8 *)p, fp);
                        g_arm9_021F7CA0[i] |= 1 << j;
                    }
                }
                i++;
            } while (i < 16);

            if ((g_arm9_021F7C24[3] & 1) == 0) {
                break;
            }
            sub_020cbcfc();
            g_arm9_021F7C24[2]++;
        } else if (g_arm9_021F7C24[2] == 2) {
            return 1;
        } else {
            break;
        }
    }
    return 0;
}
