#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 b[4];
} S4020E5384;

typedef struct {
    u8 pad0[0x41];
    u8 b41;
    s8 b42;
    s8 b43;
    s32 w44;
} O020E5384;

extern void sub_0204fc2c(u8, s32, s32, s32, s32);
extern u32 sub_0204fc64(u8);
extern s32 sub_020cf314(void *, s32, s32, s32);
extern void sub_020cfec4(s32, s32, s32, s32);
extern s32 sub_0208113c(void);
extern u32 sub_0208118c(void);
extern u32 sub_0208119c(void);
extern s32 sub_020ccd2c(S4020E5384, s32, s32, s32);
extern s32 sub_0208114c(void);
extern void sub_0204bfa4(s32);
extern s32 sub_020ccbdc(s32, s32);
extern u32 sub_02080abc(void);
extern void sub_020cf6bc(s32);
extern u8 g_arm9_0212F9E8[];
extern S4020E5384 g_arm9_0211CCD0;

s32 func_arm9_020E5384(O020E5384 *o)
{
    s32 ret = -1;

    switch (o->b42) {
    case 0:
        sub_0204fc2c(o->b41, 0x11, 7, 2, 2);
        o->b42 = o->b42 + 1;
        break;
    case 1:
        if (sub_0204fc64(o->b41) == 1) break;
        o->w44 = sub_020cf314(g_arm9_0212F9E8, 2, 0, 1);
        sub_020cfec4(o->w44, 0, o->b43 * 16 + 0x40, 0);
        sub_020cfec4(o->w44, 1, o->b43 * 16 + 0x40, 0);
        o->b42 = o->b42 + 1;
        break;
    case 2: {
        s32 r6 = 0;
        s32 r7 = 0;
        s32 r8 = 0;
        s32 sb = o->b43;
        s32 sl;

        if (sub_0208113c() != 0) {
            u32 x = sub_0208118c();
            u32 y = sub_0208119c();
            sl = sub_020ccd2c(g_arm9_0211CCD0, 4, x, y);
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
            sb = (sb + 3) % 4;
            r8 = 1;
        } else if (sub_020ccbdc(0x80, sb == 3) != 0) {
            sb = (sb + 5) % 4;
            r8 = 1;
        } else if (sub_02080abc() & 2) {
            sub_0204bfa4(3);
            o->b43 = 3;
            r6 = 1;
        } else if (sub_02080abc() & 1) {
            sub_0204bfa4(1);
            r7 = 1;
        }
        if (r7 != 0) {
            if (o->b43 == 3) {
                r7 = 0;
                r6 = 1;
            }
        }
        if (r8 != 0) {
            if (sb != o->b43) {
                sub_0204bfa4(0);
                o->b43 = sb;
                sub_020cfec4(o->w44, 0, o->b43 * 16 + 0x40, 1);
                sub_020cfec4(o->w44, 1, o->b43 * 16 + 0x40, 1);
            }
        } else if (r6 != 0 || r7 != 0) {
            sub_020cf6bc(o->w44);
            o->w44 = -1;
            sub_0204fc2c(o->b41, 0x20, 7, 2, 2);
            o->b42 = o->b42 + 1;
        }
        break;
    }
    case 3:
        if (sub_0204fc64(o->b41) != 1) {
            ret = o->b43;
        }
        break;
    }
    return ret;
}
