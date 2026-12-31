#include "types.h"
#include "ov12_n.h"
#include "ov12_q.h"

extern u8 g_arm9_021357C8[];
extern s32 sub_020d99ec(void);
extern s32 sub_020d9a90(void);
extern void sub_020d9a84(s32, s32, s32);
extern void sub_020d9a2c(void);
extern void sub_0202CB34(void);
extern void sub_020d3598(s32, s32, s32, s32);
extern s32 sub_020d3618(void);
extern void sub_0201A0E8(void *, void *, s32);
extern void sub_0202c1a8(s32, s32, s32, s32, s32, u16);
extern s32 sub_020d9a54(void);
extern void sub_020D9AC4(void);

void func_ov12_022AA2BC(u8 *p) {
    s32 r;
    s32 t;
    r = sub_020d99ec();
    switch (*(u16 *)(p + 0x5A)) {
    case 0:
        if (sub_020d9a90() == 1) {
            return;
        }
        **(s32 **)(p + 0x24) = 3;
        sub_020d9a84(*(s32 *)(p + 0x24), 4, 2);
        *(u16 *)(p + 0x5A) = 5;
        break;
    case 5:
        if (r != 0) {
            if ((r & 1) != 0) {
                sub_020d9a2c();
            }
            sub_0202CB34();
            *(u16 *)(p + 0x5A) = 100;
            return;
        }
        if (sub_020d9a90() == 1) {
            return;
        }
        if (**(s32 **)(p + 0x20) == 3) {
            *(u16 *)(p + 0x5A) = 10;
            *(u16 *)(p + 0x5C) = 0;
            return;
        }
        if (*(s32 *)(p + 0x60) == 0 || *(s32 *)(p + 0x60) == 2) {
            return;
        }
        sub_0202CB34();
        *(u16 *)(p + 0x5A) = 100;
        break;
    case 10:
        sub_020d3598(0x11, 10, 8, 0x1E);
        *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
        break;
    case 11:
        t = sub_020d3618();
        if (t == -1) {
            return;
        }
        if (r != 0) {
            if ((r & 1) != 0) {
                sub_020d9a2c();
            }
            sub_0202CB34();
            *(u16 *)(p + 0x5A) = 100;
            return;
        }
        if (t == 1) {
            *(u16 *)(p + 0x5A) = 0x14;
            return;
        }
        if (t == 2) {
            *(u16 *)(p + 0x5A) = 12;
        }
        break;
    case 12:
        if (sub_020d9a90() == 1) {
            return;
        }
        **(s32 **)(p + 0x24) = 5;
        sub_020d9a84(*(s32 *)(p + 0x24), 4, 2);
        break;
    case 13:
        sub_020d9a90();
        break;
    case 0x14:
        if (sub_020d9a90() == 1) {
            return;
        }
        **(s32 **)(p + 0x24) = 4;
        sub_020d9a84(*(s32 *)(p + 0x24), 4, 2);
        *(u16 *)(p + 0x5A) = 0x15;
        break;
    case 0x15:
        if (r != 0) {
            if ((r & 1) != 0) {
                sub_020d9a2c();
            }
            sub_0202CB34();
            *(u16 *)(p + 0x5A) = 100;
            return;
        }
        if (sub_020d9a90() == 1) {
            return;
        }
        t = **(s32 **)(p + 0x20);
        if (t == 4) {
            *(u16 *)(p + 0x5A) = 0x1E;
            *(u16 *)(p + 0x5C) = 0;
            return;
        }
        if (t == 5) {
            sub_0202CB34();
            *(u16 *)(p + 0x5A) = 100;
            return;
        }
        if (*(s32 *)(p + 0x60) == 0 || *(s32 *)(p + 0x60) == 2) {
            return;
        }
        sub_0202CB34();
        *(u16 *)(p + 0x5A) = 100;
        break;
    case 0x1E:
        sub_0201A0E8(*(void **)(p + 0x40), g_arm9_021357C8, 0x7B2C);
        *(u16 *)(p + 0x58) = *(u16 *)(p + 0x58) + 1;
        *(u16 *)(p + 0x5A) = 0;
        *(u16 *)(p + 0x5C) = 0;
        break;
    case 100:
        if (*(u8 *)(p + 0x6C) == 1) {
            sub_0202c1a8(0x6C, 1, 10, 8, 10, 2);
        }
        *(u16 *)(p + 0x5C) = 0;
        *(u16 *)(p + 0x5A) = 0x6E;
        break;
    case 0x6E: {
        s16 c = *(s16 *)(p + 0x5C);
        *(s16 *)(p + 0x5C) = c + 1;
        if (c < 0x78) {
            return;
        }
        sub_0202CB34();
        t = sub_020d9a54();
        sub_0201A0E8(g_arm9_021357C8, *(void **)(p + 0x40), 0x7B2C);
        if (t != 0) {
            sub_020d9a2c();
        }
        sub_020D9AC4();
        *(u16 *)(p + 0x58) = *(u16 *)(p + 0x58) + 2;
        *(u16 *)(p + 0x5A) = 0;
        *(u16 *)(p + 0x5C) = 0;
        break;
    }
    }
}
