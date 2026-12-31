#include "types.h"
#include "arm9_bb.h"

extern u16 g_arm9_02170E60_h[];
extern u8 data_02170E60[];
extern u32 g_arm9_021357C8[];
extern void sub_02029994(void);
extern s32 sub_0205a7f8(void);
extern s32 sub_02029b80(void);
extern s32 sub_02029c54(void);
extern void sub_0201a0e8(s32, void *, s32);
extern s32 sub_02029bec(void *, s32);
extern s32 sub_02029b9c(void *, s32);
extern s32 sub_02029afc(void);
extern s32 sub_02029ca0(void);
extern void sub_0205a8d8(void);
extern void sub_02029ccc(void);
extern s32 sub_02029b0c(void);
extern void sub_02049afc(s32);
extern void sub_02049a58(void);

s32 func_arm9_0205A928(void)
{
    u8 *p = data_02170E60;
    s32 r;
    u8 t;

    sub_02029994();
    switch (g_arm9_02170E60_h[0]) {
    default:
    case 0:
        if (p[6] != 0) {
            p[10] = 1;
            p[6] = 0;
            r = sub_0205a7f8();
            if (r != 1) {
                return r;
            }
            if (sub_02029b80() == 0 || sub_02029c54() == 0) {
                *(u16 *)p = 0x270f;
                return 1;
            }
            *(u16 *)p = 1;
        } else if (p[7] != 0) {
            t = p[11];
            p[7] = 0;
            p[11] = t + 1;
            r = sub_0205a7f8();
            if (r != 1) {
                return r;
            }
            if (sub_02029b80() == 0 || sub_02029c54() == 0) {
                *(u16 *)p = 0x270f;
                return 1;
            }
            *(u16 *)p = 1;
        } else if (p[5] != 0) {
            p[9] = 1;
            p[5] = 0;
            r = sub_0205a7f8();
            if (r != 1) {
                return r;
            }
            sub_0201a0e8(*(s32 *)(p + 12), g_arm9_021357C8, 0x7b2c);
            if (sub_02029b80() == 0 || sub_02029bec(g_arm9_021357C8, 0x7b2c) == 0) {
                *(u16 *)p = 0x270f;
                return 1;
            }
            *(u16 *)p = 1;
        } else if (p[4] != 0) {
            t = p[8];
            p[4] = 0;
            p[8] = t + 1;
            r = sub_0205a7f8();
            if (r != 1) {
                return r;
            }
            if (sub_02029b80() == 0 || sub_02029b9c(g_arm9_021357C8, 0x7b2c) == 0) {
                *(u16 *)p = 0x270f;
                return 1;
            }
            *(u16 *)p = 1;
        }
        break;
    case 1:
        if (sub_02029afc() != 0) {
            *(u16 *)p = 0x270f;
            break;
        }
        if (sub_02029ca0() != 0) {
            sub_0205a8d8();
            if (p[11] == 1) {
                *(u16 *)p = 0;
                p[7] = 1;
            } else {
                *(u16 *)p = 0;
                if (p[4] == 0) {
                    p[8] = 0;
                }
                if (p[5] == 0) {
                    p[9] = 0;
                }
                if (p[6] == 0) {
                    p[10] = 0;
                }
                if (p[7] == 0) {
                    p[11] = 0;
                }
            }
        }
        break;
    case 0x270f:
        switch (sub_02029afc()) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            sub_02029ccc();
            *(u16 *)p = 0;
            p[4] = 0;
            p[5] = 0;
            p[6] = 0;
            p[7] = 0;
            p[8] = 0;
            p[9] = 0;
            p[10] = 0;
            p[11] = 0;
            sub_0205a8d8();
            sub_02049afc(sub_02029b0c());
            sub_02049a58();
            return 0;
        case 7:
            if (p[8] >= 2) {
                sub_02029ccc();
                *(u16 *)p = 0;
                p[4] = 0;
                p[5] = 0;
                p[6] = 0;
                p[7] = 0;
                p[8] = 0;
                p[9] = 0;
                p[10] = 0;
                p[11] = 0;
                sub_0205a8d8();
                sub_02049afc(sub_02029b0c());
                sub_02049a58();
                return 0;
            }
            *(u16 *)p = 0;
            p[4] = 1;
            p[5] = 0;
            p[6] = 1;
            p[7] = 0;
            p[9] = 0;
            p[10] = 0;
            p[11] = 0;
            sub_0205a8d8();
            sub_02029b0c();
            break;
        case 6:
            *(u16 *)p = 0;
            p[4] = 0;
            p[5] = 0;
            p[6] = 0;
            p[7] = 0;
            p[8] = 0;
            p[9] = 0;
            p[10] = 0;
            p[11] = 0;
            sub_0205a8d8();
            sub_02049afc(sub_02029b0c());
            sub_02049a58();
            return 0;
        case 0:
        case 8:
        case 9:
        case 10:
        case 11:
        default:
            *(u16 *)p = 0;
            p[4] = 0;
            p[5] = 0;
            p[6] = 0;
            p[7] = 0;
            p[8] = 0;
            p[9] = 0;
            p[10] = 0;
            p[11] = 0;
            sub_0205a8d8();
            sub_02049afc(sub_02029b0c());
            sub_02049a58();
            return -1;
        }
        break;
    }
    return 1;
}

