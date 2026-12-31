#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 b[4];
} S4020E5794;

typedef struct {
    u8 pad0[0x51];
    u8 b51;
    s8 b52;
    s8 b53;
    s32 w54;
} O020E5794;

extern void sub_0204fc2c(u8, s32, s32, s32, s32);
extern u32 sub_0204fc64(u8);
extern s32 sub_020cf314(void *, s32, s32, s32);
extern void sub_020cfec4(s32, s32, s32, s32);
extern s32 sub_0208113c(void);
extern u32 sub_0208118c(void);
extern u32 sub_0208119c(void);
extern s32 sub_020ccd2c(S4020E5794, s32, s32, s32);
extern s32 sub_0208114c(void);
extern void sub_0204bfa4(s32);
extern s32 sub_020ccbdc(s32, s32);
extern u32 sub_02080abc(void);
extern void sub_020cf6bc(s32);
extern u8 g_arm9_0212FA08[];
extern S4020E5794 g_arm9_0211CCD0[];

s32 func_arm9_020E5794(O020E5794 *o)
{
    s32 ret = -1;

    switch (o->b52) {
    case 0:
        sub_0204fc2c(o->b51, 2, 7, 2, 2);
        o->b52 = o->b52 + 1;
        break;
    case 1:
        if (sub_0204fc64(o->b51) == 1) break;
        o->w54 = sub_020cf314(g_arm9_0212FA08, 2, 0, 1);
        sub_020cfec4(o->w54, 0, o->b53 * 16 + 0x40, 0);
        sub_020cfec4(o->w54, 1, o->b53 * 16 + 0x40, 0);
        o->b52 = o->b52 + 1;
        break;
    case 2: {
        s32 r6 = 0;
        s32 r7 = 0;
        s32 r8 = 0;
        s32 sb = o->b53;
        s32 sl;

        if (sub_0208113c() != 0) {
            u32 x = sub_0208118c();
            u32 y = sub_0208119c();
            sl = sub_020ccd2c(g_arm9_0211CCD0[1], 3, x, y);
            if (sl >= 0) {
                if (sb != sl) r8 = 1;
            }
            if (sub_0208114c() != 0 && sb == sl) {
                r7 = 1;
                r8 = 0;
                sub_0204bfa4(r7);
            }
            sb = sl;
        } else if (sub_020ccbdc(0x40, sb == 0 ? 1 : r6) != 0) {
            sb = (sb + 2) % 3;
            r8 = 1;
        } else if (sub_020ccbdc(0x80, sb == 2) != 0) {
            sb = (sb + 4) % 3;
            r8 = 1;
        } else if (sub_02080abc() & 2) {
            sub_0204bfa4(3);
            o->b53 = 2;
            r6 = 1;
        } else if (sub_02080abc() & 1) {
            sub_0204bfa4(1);
            r7 = 1;
        }
        if (r7 != 0) {
            if (o->b53 == 2) {
                r7 = 0;
                r6 = 1;
            }
        }
        if (r8 != 0) {
            if (sb != o->b53) {
                sub_0204bfa4(0);
                o->b53 = sb;
                sub_020cfec4(o->w54, 0, o->b53 * 16 + 0x40, 1);
                sub_020cfec4(o->w54, 1, o->b53 * 16 + 0x40, 1);
            }
        } else if (r6 != 0 || r7 != 0) {
            sub_020cf6bc(o->w54);
            o->w54 = -1;
            sub_0204fc2c(o->b51, -15, 7, 2, 2);
            o->b52 = o->b52 + 1;
        }
        break;
    }
    case 3:
        if (sub_0204fc64(o->b51) != 1) {
            ret = o->b53;
        }
        break;
    }
    return ret;
}
