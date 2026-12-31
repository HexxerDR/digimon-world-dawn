#include "types.h"

typedef struct {
    u8 pad0[0x7c];
    u16 h7c;
    u16 h7e;
} Ov09K88A4;

extern u8 D_0229098C[];
extern void sub_020cc7e0(u16, s32);
extern void sub_020cc7b4(u16, u16);
extern void sub_020cc81c(u16, s16, s16);
extern s32 sub_02055d70(void *, s32);
extern void sub_0204bfa4(s32);
extern u32 sub_02080abc(void);
extern u32 sub_02080aec(void);

u8 func_ov09_022888A4(Ov09K88A4 *o)
{
    s32 r;
    u8 r5;
    u32 lo;

    if (o->h7c == 0) {
        sub_020cc7e0(3, 1);
        sub_020cc7e0(4, 1);
        sub_020cc7b4(3, 0);
        sub_020cc7b4(4, 2);
        o->h7c = 1;
    } else if (o->h7c == 1) {
        sub_020cc81c(3, 0x10, (s16)(o->h7e * 16 + 0x30));
        sub_020cc81c(4, 0x30, (s16)(o->h7e * 16 + 0x30));
        r = sub_02055d70(D_0229098C, 5);
        r5 = 0xff;
        if ((r >> 8) != 0xff) {
            r5 = (u8)(r >> 8);
            if (r5 <= 2) {
                o->h7e = r5;
                r5 = 3;
            }
        } else {
            lo = r & 0xff;
            if (lo != 0xff) {
                r5 = lo & 0xff;
                if (r5 <= 2) {
                    if (o->h7e != r5) {
                        sub_0204bfa4(0);
                    }
                    o->h7e = r5;
                }
                if (r5 == 4) {
                    r5 = 0xff;
                }
            } else {
                if (sub_02080abc() & 1) {
                    r5 = 3;
                } else {
                    if (sub_02080abc() & 2) {
                        r5 = 4;
                    }
                }
            }
        }
        if (r5 == 3) {
            sub_020cc7b4(3, 1);
            sub_020cc7b4(4, 3);
            sub_020cc81c(3, 0x10, 0xff);
            sub_020cc81c(4, 0x30, 0xff);
            sub_020cc7e0(3, 0);
            sub_020cc7e0(4, 0);
            sub_0204bfa4(1);
            return (u8)o->h7e;
        }
        if (r5 == 4) {
            sub_0204bfa4(3);
            return 2;
        }
        if (sub_02080aec() & 0x40) {
            if (o->h7e == 0) {
                o->h7e = 3;
            }
            o->h7e = o->h7e - 1;
            sub_0204bfa4(0);
        } else if (sub_02080aec() & 0x80) {
            o->h7e = o->h7e + 1;
            if (o->h7e == 3) {
                o->h7e = 0;
            }
            sub_0204bfa4(0);
        }
    }
    return 0xff;
}

