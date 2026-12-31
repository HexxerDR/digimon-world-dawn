#include "types.h"
#include "ov12_n.h"
#include "ov12_q.h"

extern s32 sub_020d99ec(void);
extern void sub_0202c1a8(s32, s32, s32, s32, s32, u16);
extern void sub_020d9a2c(void);
extern s32 sub_0202cbc4(void);
extern void sub_0202CB34(void);
extern s32 sub_020d9a90(void);
extern void sub_020d9a84(s32, s32, s32);

void func_ov12_022AA6C8(u8 *p) {
    s32 r;
    r = sub_020d99ec();
    switch (*(u16 *)(p + 0x5A)) {
    case 0:
        sub_0202c1a8(0x69, 1, 10, 8, 10, 0);
        *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
        break;
    case 1:
        if (r != 0) {
            sub_020d9a2c();
            *(u16 *)(p + 0x5A) = 0x270F;
            return;
        }
        switch (sub_0202cbc4()) {
        case 0:
            sub_0202CB34();
            *(u16 *)(p + 0x5A) = 10;
            *(u16 *)(p + 0x5C) = 0;
            **(s32 **)(p + 0x24) = 6;
            return;
        case 1:
            sub_0202CB34();
            *(u16 *)(p + 0x5A) = 10;
            *(u16 *)(p + 0x5C) = 0;
            **(s32 **)(p + 0x24) = 8;
            return;
        }
        break;
    case 10:
        if (sub_020d9a90() == 1) {
            return;
        }
        sub_020d9a84(*(s32 *)(p + 0x24), 4, 2);
        sub_0202c1a8(0x65, 1, 10, 8, 10, 2);
        *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
        break;
    case 11:
        if (r != 0) {
            sub_020d9a2c();
            *(u16 *)(p + 0x5A) = 0x270F;
            return;
        }
        if (sub_020d9a90() == 1) {
            return;
        }
        *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
        break;
    case 12:
        if (r != 0) {
            sub_020d9a2c();
            *(u16 *)(p + 0x5A) = 0x270F;
            return;
        }
        if (**(s32 **)(p + 0x20) != 6 && **(s32 **)(p + 0x20) != 8) {
            return;
        }
        sub_0202CB34();
        r = **(s32 **)(p + 0x24);
        if (r == 6 && r == **(s32 **)(p + 0x20)) {
            *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
            *(u16 *)(p + 0x5C) = 0;
            return;
        }
        *(u16 *)(p + 0x5A) = 0x14;
        *(u16 *)(p + 0x5C) = 0;
        break;
    case 13:
        *(u16 *)(p + 0x58) = *(u16 *)(p + 0x58) + 1;
        break;
    case 0x14:
        sub_0202c1a8(0x66, 1, 10, 8, 10, 2);
        *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
        *(u16 *)(p + 0x5C) = 0;
        break;
    case 0x15: {
        s16 t = *(s16 *)(p + 0x5C);
        *(s16 *)(p + 0x5C) = t + 1;
        if (t < 0x3C) {
            return;
        }
        sub_0202CB34();
        *(u16 *)(p + 0x58) = *(u16 *)(p + 0x58) + 2;
        *(u16 *)(p + 0x5C) = 0;
        break;
    }
    case 0x270F:
        sub_0202CB34();
        *(u16 *)(p + 0x58) = *(u16 *)(p + 0x58) + 9;
        break;
    }
}
