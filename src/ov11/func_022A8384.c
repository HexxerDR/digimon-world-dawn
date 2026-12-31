#include "types.h"
#include "ov11_y.h"

extern u8 *g_022A91C0;
extern s16 g_022A9178[];

u8 *sub_0207e8e0(u8 *);
s32 sub_0208113c(void);
s32 sub_0208115c(void);
void sub_0208118c(void);
void sub_0208119c(void);
s32 sub_0208114c(void);
s32 sub_020824b8(u8 *);
u32 sub_02080abc(void);
s32 sub_0202b828(s32);
s32 sub_020801a8(s32, s32, s32, s32);
u32 sub_02080aec(void);
void sub_0204c1fc(void);
void sub_0204c8ac(s32, s32, s16);
s32 sub_02073428(s16 *, s32);
void sub_0204bfa4(s32);
void sub_020778c4(s32, s32);
void sub_0207c21c(s32, s32);
void sub_0207c284(s32, s32);
void sub_022a8f34(void);
void sub_022a7b9c(u8 *);

#define G_PT (*(u8 **)(g + 0x30))
#define TABVAL (*(s16 **)(*(u8 **)(g + 0x28) + 0x7c))[*(s16 *)(G_PT + 2) + *(s16 *)(G_PT + 8)]

void func_ov11_022A8384(s32 mode, s32 unused, u8 *p)
{
    s32 i;
    u8 f4;
    s32 v0;
    s32 r5;
    u8 *q;
    u8 *g = g_022A91C0;

    q = sub_0207e8e0(*(u8 **)(g + 0x40));
    v0 = sub_020824b8(p);
    r5 = 0;
    f4 = 0;

    if (sub_0208113c() != 0 || sub_0208115c() != 0) {
        sub_0208118c();
        sub_0208119c();
        if (sub_0208115c() != 0) {
            *(s16 *)(p + 0x5e) = 0;
            q[0x1f] = 1;
        }
        for (i = 0; i < 8; i++) {
            sub_0204c8ac(i + 0x31, 1, 0);
        }
        sub_0204c1fc();
    }

    if (sub_02073428(g_022A9178, 8) == 0) {
        if (sub_0208114c() != 0) {
            *(s16 *)(p + 0x5e) = 1;
        }
    }
    if (*(s16 *)(p + 0x5e) == 1) {
        return;
    }

    if (*(s16 *)(*(u8 **)(g + 0x2c) + 0xc) == -1) {
        for (i = 0; i < 8; i++) {
            sub_0204c8ac(i + 0x31, 1, 0);
        }
        sub_0204c1fc();
        *(s16 *)(p + 0x26) = *(s16 *)(G_PT + 8);
        *(s16 *)(p + 0x28) = *(s16 *)(G_PT + 8);
        return;
    }

    if ((sub_02080abc() & 1) != 0 && sub_0208113c() == 0 && q[0x1e] == 0 && q[0x1f] == 0) {
        if ((s16)*(s32 *)(g + 0x20) < 0) {
            r5 = 1;
        } else {
            f4 = 1;
            *(s16 *)(g + 0x1c) = 0x3f2;
        }
    } else if (sub_0202b828(v0) != 0) {
        if ((s16)*(s32 *)(g + 0x20) < 0) {
            r5 = 1;
        } else {
            f4 = 1;
            *(s16 *)(g + 0x1c) = 0x3f2;
        }
    } else {
        if ((sub_02080abc() & 2) != 0 || sub_020801a8(0, 0xa8, 0x38, 0x10) != 0) {
            *(s16 *)(g + 0x1c) = 0x2332;
        }
    }

    if (mode == -1) {
        *(s16 *)(p + 0x50) = 0x20;
        *(s16 *)(p + 0x52) = 0x20;
    }

    if (*(s16 *)(G_PT + 2) <= 0) {
        sub_0207c21c(*(s32 *)(g + 0x64), 0x10);
    } else {
        sub_0207c284(*(s32 *)(g + 0x64), 0x10);
    }
    if (*(s16 *)(G_PT + 2) >= *(s16 *)(G_PT + 6)) {
        sub_0207c21c(*(s32 *)(g + 0x68), 0x10);
    } else {
        sub_0207c284(*(s32 *)(g + 0x68), 0x10);
    }

    switch (*(s16 *)(G_PT + 8)) {
    case 0:
        if (*(s16 *)(G_PT + 2) > 0) {
            if ((sub_02080aec() & 0x40) != 0 && sub_02073428(g_022A9178, 8) != 1) {
                *(s16 *)(G_PT + 2) -= 1;
                sub_0204bfa4(0);
                sub_020778c4(*(s32 *)(g + 0x38), *(s16 *)(G_PT + 2));
                *(s32 *)(g + 0x20) = TABVAL;
                sub_022a8f34();
                sub_022a7b9c(g);
                r5 = 1;
            }
        }
        break;
    case 7:
        if (*(s16 *)(G_PT + 2) < *(s16 *)(G_PT + 6)) {
            if ((sub_02080aec() & 0x80) != 0 && sub_02073428(g_022A9178, 8) != 1) {
                *(s16 *)(G_PT + 2) += 1;
                sub_0204bfa4(0);
                sub_020778c4(*(s32 *)(g + 0x38), *(s16 *)(G_PT + 2));
                *(s32 *)(g + 0x20) = TABVAL;
                sub_022a8f34();
                sub_022a7b9c(g);
                r5 = 1;
            }
        }
        break;
    }

    if ((sub_02080aec() & 0x20) != 0) {
        if (*(s16 *)(G_PT + 2) > 0) {
            *(s16 *)(G_PT + 2) -= 7;
            if (*(s16 *)(G_PT + 2) <= 0) {
                *(s16 *)(G_PT + 2) = 0;
            }
            sub_0204bfa4(0);
            sub_020778c4(*(s32 *)(g + 0x38), *(s16 *)(G_PT + 2));
            r5 = 1;
        }
    } else if ((sub_02080aec() & 0x10) != 0) {
        if (*(s16 *)(G_PT + 2) < *(s16 *)(G_PT + 6)) {
            *(s16 *)(G_PT + 2) += 7;
            if (*(s16 *)(G_PT + 2) >= *(s16 *)(G_PT + 6)) {
                *(s16 *)(G_PT + 2) = *(s16 *)(G_PT + 6);
            }
            sub_0204bfa4(0);
            sub_020778c4(*(s32 *)(g + 0x38), *(s16 *)(G_PT + 2));
            r5 = 1;
        }
    }

    switch (mode) {
    case 0:
    case 7:
        if (*(s16 *)(G_PT + 8) != mode) {
            *(s16 *)(G_PT + 8) = mode;
            *(s32 *)(g + 0x20) = TABVAL;
            sub_022a8f34();
            sub_022a7b9c(g);
            r5 = 1;
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        *(s16 *)(p + 0x50) = 0x20;
        *(s16 *)(p + 0x52) = 0x20;
        if (*(s16 *)(G_PT + 8) != mode) {
            *(s16 *)(G_PT + 8) = mode;
            *(s32 *)(g + 0x20) = TABVAL;
            sub_022a8f34();
            sub_022a7b9c(g);
            r5 = 1;
        }
        break;
    }

    if (f4 == 1) {
        for (i = 0; i < 8; i++) {
            sub_0204c8ac(i + 0x31, 1, 0);
        }
        sub_0204c1fc();
        return;
    }

    if (r5 == 1) {
        sub_0204bfa4(0);
        *(s16 *)(p + 0x5a) = 0x40;
        *(s16 *)(p + 0x5c) = 0x40 - 0x44;
        for (i = 0; i < 8; i++) {
            if (*(s16 *)(G_PT + 8) == i) {
                sub_0204c8ac(i + 0x31, 1, 8);
            } else {
                sub_0204c8ac(i + 0x31, 1, 0);
            }
        }
        sub_0204c1fc();
        return;
    } else {
        *(s16 *)(p + 0x5a) += *(s16 *)(p + 0x5c);
        if (*(s16 *)(p + 0x5a) < 0) {
            *(s16 *)(p + 0x5a) = 0;
            *(s16 *)(p + 0x5c) *= -1;
        } else if (*(s16 *)(p + 0x5a) > 0x40) {
            *(s16 *)(p + 0x5a) = 0x40;
            *(s16 *)(p + 0x5c) *= -1;
        }
    }

    sub_0204c8ac(*(s16 *)(G_PT + 8) + 0x31, 1, *(s16 *)(p + 0x5a) / 8);
    sub_0204c1fc();
}
