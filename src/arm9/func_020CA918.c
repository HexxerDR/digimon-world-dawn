#include "types.h"

typedef struct MapNode020CA918 {
    s16 x;              /* in tiles */
    s16 y;
    u8 pad4[6];
    s16 event;          /* 0x0A */
    u8 padC[0xC];
} MapNode020CA918;

extern MapNode020CA918 g_arm9_0211BE44[] __attribute__((aligned(4)));
extern u8 g_arm9_0211BDB4[];
extern u8 g_arm9_0211BEB4[];
extern u8 g_arm9_0211BFB4[];
extern s32 func_arm9_020CC8C4(void);
extern u16 sub_0207a944(u16, s32, s32, u16, u16);
extern void sub_0207c034(s32, s16, s32);
extern void sub_0207d260(s32, u16);
extern void sub_0207d320(s32, u16);
extern s32 func_arm9_0202EAFC(s16);
extern void sub_0207c1b4(s32, s32);
extern void sub_0207c284(s32, s32);
extern void sub_0204b62c(s32, s16, s16);
extern void sub_0207d47c(s32);
extern void sub_0202e268(s32, s32);
extern s16 sub_020cb628(void *self, s16 a, s16 b);

typedef struct {
    s16 h0;
    s16 h2;
    s16 h4;
    u8 pad6[2];
    u32 slot[21];
    u8 flag[21];
    u8 pad71[3];
    s32 s74;
    s16 h78;
    s16 h7a;
    u32 s7c[2];
    u32 s84[2];
    u32 s8c;
    u32 s90;
    s16 h94;
    s16 h96;
    s16 h98;
    s16 h9a;
    s32 s9c;
} Arm9BigObj;

void func_arm9_020CA918(Arm9BigObj *self, s32 p)
{
    s32 i;
    s32 minA;
    s32 maxB;
    s32 a3;
    s32 a4;
    s32 sb;

    for (i = 0; i < 21; i++) {
        self->slot[i] = -1;
    }
    self->h0 = 0;
    self->s74 = -1;
    self->h78 = 0;
    self->h7a = 0;
    self->h96 = -1;
    self->h98 = -1;
    self->h9a = -1;
    self->s9c = 1;
    for (i = 0; i < 2; i++) {
        self->s7c[i] = -1;
    }
    self->s90 = -1;
    self->h94 = -1;
    for (i = 0; i < 2; i++) {
        self->s84[i] = -1;
    }
    self->s8c = -1;

    if (func_arm9_020CC8C4()) {
        self->h0 = -128;
    } else {
        self->h0 = -128;
    }
    if (func_arm9_020CC8C4()) {
        self->h2 = -128;
        self->h4 = -128;
    } else {
        self->h2 = -128;
        self->h4 = -128;
    }

    minA = 99999;
    maxB = -minA;
    for (i = 0; i < 21; i++) {
        s16 x = self->h0 + (g_arm9_0211BE44[i].x << 3);
        s16 y = g_arm9_0211BE44[i].y << 3;

        self->slot[i] = sub_0207a944(0x1b9, x, y, 1, 0);
        sub_0207c034(self->slot[i], 0, -1);
        sub_0207d260(self->slot[i], 3);
        sub_0207d320(self->slot[i], 3);
        self->flag[i] = func_arm9_0202EAFC(g_arm9_0211BE44[i].event) != 0;
        if (self->flag[i] == 0) {
            sub_0207c1b4(self->slot[i], 0x40);
        } else {
            sb = g_arm9_0211BE44[i].x << 3;
            sub_0207c284(self->slot[i], 0x40);
            if (minA > sb) {
                minA = sb;
            }
            if (sb > maxB) {
                maxB = sb;
            }
        }
    }

    a3 = 0x80;
    a4 = 0x180;
    minA -= 0x20;
    maxB += 0x20;
    if (minA < a3) {
        a3 = minA;
    }
    if (maxB > a4) {
        a4 = maxB;
    }
    a4 -= 0x100;
    if (a4 < a3) {
        a4 = a3;
    }
    self->h2 = a4 * -1;
    self->h4 = a3 * -1;
    if (self->h2 >= 0) {
        self->h2 = 0;
    } else if (self->h2 <= -256) {
        self->h2 = -256;
    }
    if (self->h4 >= 0) {
        self->h4 = 0;
    } else if (self->h4 <= -256) {
        self->h4 = -256;
    }

    sub_0204b62c(0, self->h0 * -1, 0);

    if (func_arm9_020CC8C4() != 0) {
        self->h78 = (s16)(*(s16 *)(g_arm9_0211BDB4 + 0xa8) << 3);
        self->h7a = (s16)(*(s16 *)(g_arm9_0211BDB4 + 0xaa) << 3);
    } else {
        self->h78 = (s16)(*(s16 *)(g_arm9_0211BDB4 + 0x90) << 3);
        self->h7a = (s16)(*(s16 *)(g_arm9_0211BDB4 + 0x92) << 3);
    }

    self->s74 = sub_0207a944(0x1bb, self->h78 + self->h0, self->h7a, 0, 0);
    sub_0207c034(self->s74, 0, -1);
    sub_0207d260(self->s74, 3);
    sub_0207d320(self->s74, 0);
    self->h96 = sub_020cb628(self, (s16)(self->h78 + self->h0), self->h7a);

    self->s7c[0] = sub_0207a944(0x1b8, 0x10, 0x10, 1, 0);
    sub_0207c034(self->s7c[0], 1, -1);
    sub_0207d260(self->s7c[0], 3);
    sub_0207d320(self->s7c[0], 1);
    sub_0207c1b4(self->s7c[0], 0x40);

    self->s7c[1] = sub_0207a944(0x1b8, 0xf0, 0x10, 1, 0);
    sub_0207c034(self->s7c[1], 3, -1);
    sub_0207d260(self->s7c[1], 3);
    sub_0207d320(self->s7c[1], 1);
    sub_0207c1b4(self->s7c[1], 0x40);

    if (p >= 0 && p < 0x15) {
        self->s90 = sub_0207a944(0xec, (s16)(g_arm9_0211BE44[p].x << 3), (s16)(g_arm9_0211BE44[p].y << 3), 2, 0);
        sub_0207c034(self->s90, 1, -1);
        sub_0207d260(self->s90, 3);
        sub_0207d320(self->s90, 4);
        self->h94 = (s16)p;
    } else {
        self->h94 = -1;
    }

    if (self->flag[5] == 1) {
        self->s84[0] = sub_0207a944(0x1ba, (s16)(*(s16 *)(g_arm9_0211BEB4 + 8) << 3), (s16)(*(s16 *)(g_arm9_0211BEB4 + 0xa) << 3), 4, 0);
        sub_0207c034(self->s84[0], 0, -1);
        sub_0207d260(self->s84[0], 3);
        sub_0207d320(self->s84[0], 6);
    }
    if (self->flag[20] == 1) {
        self->s84[1] = sub_0207a944(0x1ba, (s16)(*(s16 *)(g_arm9_0211BFB4 + 0x70) << 3), (s16)(*(s16 *)(g_arm9_0211BFB4 + 0x72) << 3), 4, 0);
        sub_0207c034(self->s84[1], 1, -1);
        sub_0207d260(self->s84[1], 3);
        sub_0207d320(self->s84[1], 6);
    }

    self->s8c = sub_0207a944(0x1bf, 0x80, 0x60, 5, 0);
    sub_0207c034(self->s8c, 0, -1);
    sub_0207d260(self->s8c, 3);
    sub_0207d320(self->s8c, 5);
    sub_0207d47c(self->s8c);

    sub_0202e268(0, 0x23);
}
