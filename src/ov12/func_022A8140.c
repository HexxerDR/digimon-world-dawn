#include "types.h"
#include "ov12_n.h"
#include "ov12_q.h"

extern s32 sub_020d99ec(void);
extern void sub_020d9a2c(void);
extern s32 sub_020d9a90(void);
extern void sub_0201A154(s32, s32, s32);
extern void sub_020d9a84(s32, s32, s32);
extern s32 sub_020e9320(void);
extern s32 *sub_020e9400(void);
extern void sub_020e9424(s32);
extern void sub_020E92E4(void);
extern void sub_02286090(void);
extern s32 *sub_02032AE4(s32);
extern s32 sub_0205b2b8(void);
extern void sub_02006fdc(void);
extern void sub_0202c1a8(s32, s32, s32, s32, s32, u16);
extern s32 sub_0202cbf8(void);
extern s32 sub_0202cbc4(void);
extern void sub_0202CB34(void);
extern s32 sub_020d9a54(void);
extern s32 sub_0203df14(u16);
extern void sub_0202c1ec(s32, s16, s8, s8, u16);

void func_ov12_022A8140(u8 *p) {
    s32 r;
    s32 *q;
    if (*(u16 *)(p + 0x5A) < 0x2328) {
        r = sub_020d99ec();
        if (r != 0) {
            if ((r & 1) != 0) {
                sub_020d9a2c();
            }
            *(u16 *)(p + 0x5A) = 0x2328;
        }
    }
    switch (*(u16 *)(p + 0x5A)) {
    case 0:
        if (sub_020d9a90() == 1) {
            return;
        }
        sub_0201A154(*(s32 *)(p + 0x2C), 0, 0x164);
        *(s32 *)(*(u8 **)(p + 0x2C) + 4) = -1;
        sub_020d9a84(*(s32 *)(p + 0x2C), 0x164, 1);
        *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
        break;
    case 1:
        if (sub_020d9a90() != 1) {
            *(u16 *)(p + 0x5A) = 5;
        }
        break;
    case 5:
        r = sub_020e9320();
        if (r == 1) {
            *(u16 *)(p + 0x5A) = 10;
            return;
        }
        if (r == 2) {
            *(u16 *)(p + 0x5A) = 0x14;
        }
        break;
    case 10:
        q = sub_020e9400();
        if (q != 0) {
            *(s32 *)(p + 0x48) = *q;
        }
        sub_020e9424((s32)(p + 0x84));
        sub_020E92E4();
        sub_02286090();
        *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
        break;
    case 11:
        sub_02032AE4(*(s32 *)(p + 0x48));
        switch (sub_0205b2b8()) {
        case 0:
            *(u16 *)(p + 0x58) = *(u16 *)(p + 0x58) + 1;
            return;
        case 1:
            *(u16 *)(p + 0x58) = *(u16 *)(p + 0x58) + 1;
            return;
        case 2:
            sub_0202c1a8(0x8F, 1, 10, 8, 10, 2);
            *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
            return;
        case 3:
            sub_0202c1a8(0x90, 1, 10, 8, 10, 2);
            *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
            return;
        case 4:
            sub_0202c1a8(0x91, 1, 10, 8, 10, 2);
            *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
            return;
        case 5:
            sub_0202c1a8(0x92, 1, 10, 8, 10, 2);
            *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
            return;
        case -1:
            sub_02006fdc();
            return;
        }
        break;
    case 12:
        if (sub_0202cbf8() == 1) {
            return;
        }
        if (sub_0202cbc4() == -1) {
            return;
        }
        sub_0202CB34();
        *(u16 *)(p + 0x58) = *(u16 *)(p + 0x58) + 3;
        *(u16 *)(p + 0x5C) = 0;
        break;
    case 0x14:
        sub_020E92E4();
        sub_02286090();
        *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
        break;
    case 0x15:
        sub_0202c1a8(0x75, 1, 10, 8, 10, 0);
        *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
        break;
    case 0x16:
        switch (sub_0202cbc4()) {
        case 0:
            sub_0202CB34();
            *(u16 *)(p + 0x58) = *(u16 *)(p + 0x58) + 2;
            *(u16 *)(p + 0x5C) = 0;
            return;
        case 1:
            sub_0202CB34();
            *(u16 *)(p + 0x58) = *(u16 *)(p + 0x58) + 3;
            *(u16 *)(p + 0x5C) = 0;
            return;
        }
        break;
    case 0x2328:
        sub_020E92E4();
        sub_02286090();
        sub_0202CB34();
        if (sub_020d9a54() == 1) {
            *(u16 *)(p + 0x5A) = 0x270F;
        } else {
            *(u16 *)(p + 0x5A) = 0x2332;
        }
        break;
    case 0x2332:
        r = sub_0203df14(0x42);
        sub_0202c1ec(r, 1, 8, 10, 2);
        *(u16 *)(p + 0x5A) = 0x233C;
        break;
    case 0x233C:
        if (sub_0202cbc4() == -1) {
            return;
        }
        sub_0202CB34();
        *(u16 *)(p + 0x5A) = 0x270F;
        break;
    case 0x270F:
        *(u16 *)(p + 0x58) = *(u16 *)(p + 0x58) + 9;
        break;
    }
}
