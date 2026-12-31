#include "types.h"

typedef struct {
    u8 pad0[0x20];
    s32 w20;
    s32 w24;
    u8 pad28[4];
    s32 w2c;
    s16 h30;
    s16 h32;
    s16 h34;
    u8 pad36[6];
    s32 w3c;
} O020D4D74;

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
} C020D4D74;

extern C020D4D74 g_arm9_0211C054;

extern void *sub_0208245c(void);
extern s32 sub_0208113c(void);
extern u32 sub_0208118c(void);
extern u32 sub_0208119c(void);
extern s32 sub_0208114c(void);
extern void sub_020cfd94(s32, s32);
extern void sub_020cfd04(s32, s32);
extern s32 sub_020ccd2c(C020D4D74, s32, u32, u32);
extern u32 sub_020cfb40(s32, s32, u32, u32);
extern s32 sub_02028540(s32);
extern s32 sub_02028090(s32, s32);
extern s32 sub_020284cc(void);
extern u32 sub_02080abc(void);
extern u32 sub_02080aec(void);
extern s32 sub_020ccbdc(s32, s32);
extern void sub_0204bfa4(s32);
extern void sub_020cfec4(s32, s32, s32, s32);
extern void sub_020d54bc(O020D4D74 *);
extern s32 sub_020285d0(s32, s32);
extern void sub_020cfe24(s32, s32, s32, s32);

void func_arm9_020D4D74(void)
{
    O020D4D74 *o;
    C020D4D74 col;
    s32 flags;
    s32 r8;
    s32 sb;
    s32 m;
    s32 d;
    s32 v;
    s16 q;
    s16 a;
    s16 b;
    s16 oh34;
    s16 oh32;
    u32 r4;
    u32 r5;

    o = (O020D4D74 *)sub_0208245c();
    o->w20 = 0;
    flags = 0;
    if (o->w24 == 0) {
        return;
    }
    if (o->w3c <= 6) {
        sub_020cfd94(o->w2c, 7);
    } else {
        sub_020cfd04(o->w2c, 7);
    }
    r8 = o->h30;

    if (sub_0208113c() != 0) {
        r5 = sub_0208118c();
        r4 = sub_0208119c();
        col = g_arm9_0211C054;
        sb = sub_020ccd2c(col, 6, r5, r4);
        if (o->w3c < 6) {
            if (sb >= o->w3c) {
                sb = -1;
            }
        }
        if (sub_0208114c() != 0) {
            switch (sub_020cfb40(o->w2c, -1, r5, r4)) {
            case 0:
            case 3:
            case 4:
                break;
            case 1:
                flags |= 2;
                break;
            case 2:
                flags |= 1;
                break;
            case 5:
                if (o->h32 > 0) {
                    o->h32--;
                    flags |= 0x200;
                    o->h30--;
                }
                break;
            case 6:
                if (o->h32 < o->w3c - 6) {
                    o->h32++;
                    flags |= 0x200;
                    o->h30++;
                }
                break;
            default:
                break;
            }
        }
        if (flags == 0 && sb >= 0) {
            flags |= 0x100;
            o->h30 = (s16)(o->h32 + sb);
        }
        if (flags == 0 && o->w3c > 6 && r5 >= 0xe8 && r5 <= 0xf8 && r4 >= 0x20 && r4 <= 0x90) {
            r5 = (u32)(o->w3c - 6);
            sb = sub_02028090(0x42c00000, sub_02028540((s32)r5));
            sub_02028090(sub_02028540(r4 - 0x28), sb);
            q = (s16)sub_020284cc();
            if (q < 0) {
                q = 0;
            }
            if (q > (s32)r5) {
                q = (s16)r5;
            }
            d = o->h30 - o->h32;
            flags |= 0x200;
            o->h32 = q;
            o->h30 = (s16)(q + d);
        }
    } else {
        if (sub_02080abc() & 2) {
            flags |= 2;
        } else if (sub_02080abc() & 0x400) {
            flags |= 1;
        } else if (sub_020ccbdc(0x40, o->h30 == 0)) {
            flags |= 8;
        } else if (sub_020ccbdc(0x80, o->h30 == o->w3c - 1)) {
            flags |= 0x10;
        } else if (sub_02080aec() & 0x20) {
            flags |= 0x20;
        } else if (sub_02080aec() & 0x10) {
            flags |= 0x40;
        }
    }

    if (flags & 2) {
        sub_0204bfa4(3);
        o->w20 = 2;
        return;
    }
    if (flags & 1) {
        sub_0204bfa4(1);
        o->w20 = 1;
        return;
    }

    if (flags != 0) {
        oh34 = o->h34;
        oh32 = o->h32;
        if (flags & 8) {
            o->h30 = (s16)((o->h30 + o->w3c - 1) % o->w3c);
        } else if (flags & 0x10) {
            o->h30 = (s16)((o->h30 + o->w3c + 1) % o->w3c);
        } else if (flags & 0x20) {
            if (o->w3c <= 6) {
                if (o->h30 != 0) {
                    o->h30 = 0;
                }
            } else {
                d = o->h30 - oh32;
                if (oh32 == 0) {
                    d = 0;
                } else {
                    o->h32 = (s16)(oh32 - 6);
                    if (o->h32 < 0) {
                        o->h32 = 0;
                    }
                }
                o->h30 = (s16)(o->h32 + d);
            }
        } else if (flags & 0x40) {
            if (o->w3c <= 6) {
                if (o->h30 != o->w3c - 1) {
                    o->h30 = (s16)(o->w3c - 1);
                }
            } else {
                d = o->h30 - oh32;
                if (oh32 == o->w3c - 6) {
                    d = 5;
                } else {
                    o->h32 = (s16)(oh32 + 6);
                    if (o->h32 >= o->w3c - 6) {
                        o->h32 = (s16)(o->w3c - 6);
                    }
                }
                o->h30 = (s16)(o->h32 + d);
            }
        }

        if (o->h30 < o->h32 || o->h30 >= o->h32 + 6) {
            if (o->h30 < o->h32) {
                o->h32 = o->h30;
            } else if (o->h30 >= o->h32 + 6) {
                o->h32 = (s16)(o->h30 - 5);
            }
        }

        if (o->h30 < o->h32 || o->h30 >= o->h32 + 6) {
            if (o->h30 < o->h32) {
                o->h34 = 0;
            } else if (o->h30 >= o->h32 + 6) {
                o->h34 = 5;
            }
        } else {
            o->h34 = (s16)(o->h30 - o->h32);
        }

        if (oh34 != o->h34) {
            sub_020cfec4(o->w2c, 3, o->h34 * 16 + 0x28, 1);
            sub_020cfec4(o->w2c, 4, o->h34 * 16 + 0x28, 1);
        }
        if (oh32 != o->h32 || (flags & 0x200)) {
            sub_020d54bc(o);
        }

        flags = o->w3c;
        if (flags > 6) {
            v = sub_020285d0(0x42c00000, sub_02028540(o->h32));
            sub_02028090(v, sub_02028540(flags - 6));
            sub_020cfec4(o->w2c, 7, sub_020284cc() + 0x20, 1);
        }

        if (!(oh34 == o->h34 && r8 == o->h30)) {
            sub_0204bfa4(0);
        }
    }

    if (o->h32 == 0) {
        sub_020cfe24(o->w2c, 5, 0x3e7, 0);
    } else {
        sub_020cfe24(o->w2c, 5, 0x9c, 0);
    }
    if (o->h32 >= o->w3c - 6) {
        sub_020cfe24(o->w2c, 6, 0x3e7, 0);
    } else {
        sub_020cfe24(o->w2c, 6, 0x9c, 0);
    }
}
