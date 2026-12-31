#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[4]; s32 f4; u8 pad8[0x12]; u8 f1a; u8 pad1b[2]; u8 f1d; u8 pad1e[0x52]; s16 f70; u8 pad72[0xaa]; u32 f11c; } Mon022841D8;
typedef struct { u8 pad0[0x70]; s32 f70; s32 f74; } Obj022841D8;
typedef struct { u8 pad0[0xc]; s16 *f0c; } T022841D8;
typedef struct { u8 pad0[4]; u16 f4; } E022841D8;
extern T022841D8 g_0229663c[];
extern u16 g_02297ee0[];
extern u8 g_021393dc[];
extern Obj022841D8 *sub_0202e58c(s32);
extern Mon022841D8 *sub_02032ae4(s32);
extern u32 sub_02030c20(void);
extern s32 sub_02035088(Mon022841D8 *);
extern s32 sub_0203dc60(u8);
extern void sub_0203db84(s16, s32);
extern s32 sub_0203d720(s16);
extern s32 sub_0203d76c(s32);
extern E022841D8 *sub_020cdda0(void *, s32);
extern u16 *sub_020ce9f4(s32);
extern s32 sub_02082090(s32);
extern void sub_0202e5f0(s32, s32);

s32 func_ov06_022841D8(s32 a, s32 b)
{
    Obj022841D8 *o = sub_0202e58c(a);
    Mon022841D8 *m = sub_02032ae4(b);
    u32 i;
    u32 mask;
    s32 res = -1;
    if ((sub_02030c20() & 0x10) != 0) {
        if (sub_02035088(m) == 1) {
            return 0x4E;
        }
        return 0x4D;
    }
    for (i = 0; i < 9 && res == -1; i++) {
        mask = g_02297ee0[i];
        if ((m->f11c & mask) == 0) {
            continue;
        }
        switch (i) {
        case 0:
            if ((m->f11c & 1) == 0) {
                s32 k;
                s16 *t = g_0229663c[m->f1d].f0c;
                res = 0x2A;
                for (k = 0; k < 12; k++) {
                    if (m->f4 == t[k]) {
                        res = (s16)(k + 0x2C);
                        break;
                    }
                }
                sub_0203db84(0, sub_0203dc60(m->f1a));
                sub_0203db84(1, sub_0203d720(m->f4));
                sub_0203db84(2, sub_0203d76c(b));
            }
            break;
        case 1:
            if (m->f70 <= 0x13) {
                res = 0x39;
            }
            break;
        case 2:
            if (m->f70 <= 9) {
                res = 0x38;
            }
            break;
        case 3:
            break;
        case 4:
            if (o->f70 != 0) {
                Mon022841D8 *t = sub_02032ae4(o->f70);
                if (m->f1a == t->f1a) {
                    res = 0x3D;
                } else {
                    res = 0x3F;
                }
                sub_0203db84(0, sub_0203d76c(o->f70));
            }
            break;
        case 5:
            if (o->f74 != 0) {
                E022841D8 *e = sub_020cdda0(g_021393dc, o->f74);
                if (e != 0) {
                    u16 *p = sub_020ce9f4(e->f4);
                    if (p != 0) {
                        switch (*p) {
                        case 0x41B:
                            res = 0x47;
                            break;
                        case 0x101:
                        case 0x102:
                            res = 0x40;
                            break;
                        case 0x314:
                            if (m->f1a == 2) {
                                res = 0x41;
                            }
                            break;
                        case 0x315:
                            if (m->f1a == 3) {
                                res = 0x41;
                            }
                            break;
                        case 0x318:
                            if (m->f1a == 6) {
                                res = 0x41;
                            }
                            break;
                        case 0x316:
                            if (m->f1a == 4) {
                                res = 0x41;
                            }
                            break;
                        case 0x319:
                            if (m->f1a == 7) {
                                res = 0x41;
                            }
                            break;
                        case 0x317:
                            if (m->f1a == 5) {
                                res = 0x41;
                            }
                            break;
                        case 0x313:
                            if (m->f1a == 1) {
                                res = 0x41;
                            }
                            break;
                        case 0x312:
                            if (m->f1a == 0) {
                                res = 0x41;
                            }
                            break;
                        case 0x31A:
                            res = 0x41;
                            break;
                        case 0x103:
                            res = 0x42;
                            break;
                        case 0x104:
                            res = 0x43;
                            break;
                        case 0x107:
                            res = 0x44;
                            break;
                        case 0x108:
                            res = 0x46;
                            break;
                        }
                        if (res != -1) {
                            sub_0203db84(0, sub_0203dc60(m->f1a));
                        } else {
                            res = (s16)(sub_02082090(0x640) / 100);
                        }
                    }
                }
            }
            break;
        case 6:
        case 7:
        case 8:
            res = (s16)(sub_02082090(0x640) / 100);
            break;
        }
        sub_0202e5f0(b, mask);
    }
    return res;
}
