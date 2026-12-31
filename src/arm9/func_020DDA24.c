#include "types.h"
#include "arm9_d.h"

typedef struct {
    u16 f0 : 1;
    u16 f1 : 1;
    u16 f2 : 1;
    u16 f3 : 2;
    u16 f5 : 1;
    u16 f6 : 1;
    u16 f7 : 1;
    u16 f8 : 1;
    u16 f9 : 7;
} Flg020DDA24;

typedef struct {
    s32 w0;
    Flg020DDA24 fl;
} Obj020DDA24;

extern Obj020DDA24 *g_arm9_021FA884;
extern s32 sub_0209bfe0(void);

s32 func_arm9_020DDA24(u8 *p, u32 sel)
{
    u32 r;
    u32 a;
    u32 b;

    r = 0;
    switch (sel) {
    case 0:
        if (p[2] == 0) {
            r = 1;
        }
        break;
    case 7:
        if (g_arm9_021FA884->w0 == 3) {
            r = 1;
        }
        break;
    case 8:
        if (p[2] == 0xf) {
            r = 1;
        }
        break;
    case 4:
        if (p[2] == 0xa) {
            r = 1;
        }
        break;
    case 10:
        r = sub_0209bfe0() != 1;
        break;
    case 5:
        if (p[2] == 0x11) {
            r = 1;
        }
        break;
    case 12:
        if (g_arm9_021FA884->fl.f5 == 1) {
            r = 1;
        }
        break;
    case 11:
        if (*(s32 *)((u8 *)g_arm9_021FA884 + 0x1234) > 1) {
            r = 1;
        }
        break;
    case 9:
        if (p[2] == 0xf) {
            if (g_arm9_021FA884->fl.f2 != 0) {
                r = 1;
            }
        }
        break;
    case 6:
        if (g_arm9_021FA884->fl.f8 == 1) {
            return 1;
        }
        break;
    case 1:
        a = *((u8 *)g_arm9_021FA884 + 0x1238);
        if (a != 0xff) {
            b = *((u8 *)g_arm9_021FA884 + 0x1239);
            if (b != 0xff) {
                if (a < b) {
                    r = 1;
                }
            }
        }
        break;
    }
    return r;
}
