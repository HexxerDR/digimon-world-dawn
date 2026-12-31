#include "types.h"

typedef struct {
    u8 pad0[0x7c];
    u16 h7c;
    u8 pad7e[2];
    u16 h80;
} Ov09K8AB8;

extern u8 D_02290B04[];
extern s32 sub_022855b4(void);
extern void sub_020cc7e0(u16, s32);
extern void sub_020cc7b4(u16, u16);
extern void sub_020cc81c(u16, s16, s16);
extern s32 sub_02055d70(void *, s32);
extern u32 sub_02080aac(void);
extern void sub_0204bfa4(s32);
extern u32 sub_02080abc(void);
extern u32 sub_02080aec(void);
extern void sub_0228a97c(void *, s32);

u8 func_ov09_02288AB8(Ov09K8AB8 *o)
{
    s32 n;
    u8 r5;
    s32 m;
    u8 r8;
    s32 sb;
    s32 r;

    n = sub_022855b4();
    r5 = (u8)o->h80;
    if (o->h7c == 0) {
        sub_020cc7e0(3, 1);
        sub_020cc7e0(4, 1);
        sub_020cc7b4(3, 0);
        sub_020cc7b4(4, 2);
        o->h7c = 1;
    } else if (o->h7c == 1) {
    sub_020cc81c(3, 0x50, (s16)(o->h80 * 16 + 0x40));
    sub_020cc81c(4, 0xb0, (s16)(o->h80 * 16 + 0x40));
    m = sub_022855b4();
    r = sub_02055d70(D_02290B04, 6);
    sb = r >> 8;
    r8 = 0xff;
    if (sb != 0xff) {
        if (!(sub_02080aac() & 0xc0)) {
            r8 = (u8)sb;
            if ((s32)r8 < m) {
                o->h80 = r8;
                r8 = 4;
            }
        }
    } else {
        sb = (u8)r;
        if (sb != 0xff) {
            if (!(sub_02080aac() & 0xc0)) {
                r8 = (u8)sb;
                if ((s32)r8 > m - 1) {
                    r8 = (u8)((u8)m - 1);
                }
                if (r8 < 4) {
                    if (o->h80 != r8) {
                        sub_0204bfa4(0);
                    }
                    o->h80 = r8;
                }
                if (r8 == 5) {
                    r8 = 0xff;
                }
            }
        } else {
            if (sub_02080abc() & 1) {
                r8 = 4;
            } else if (sub_02080abc() & 2) {
                r8 = 5;
            }
        }
    }

    if (r8 == 4) {
        if (r5 == o->h80) {
            sub_0204bfa4(1);
            return (u8)o->h80;
        }
    } else if (r8 == 5) {
        sub_0204bfa4(3);
        return 0xfe;
    } else {
        if (sub_02080aec() & 0x40) {
            if (o->h80 == 0) {
                o->h80 = n;
            }
            o->h80 = o->h80 - 1;
            sub_0204bfa4(0);
        } else if (sub_02080aec() & 0x80) {
            o->h80 = o->h80 + 1;
            if (o->h80 == n) {
                o->h80 = 0;
            }
            sub_0204bfa4(0);
        }
    }

    if (r5 != o->h80) {
        sub_0228a97c(o, (u8)o->h80);
    }
    }
    return 0xff;
}
