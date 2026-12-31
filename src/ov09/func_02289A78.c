#include "types.h"

typedef struct {
    u8 pad0[0x7c];
    u16 h7c;
    u8 pad7e[2];
    u16 h80;
    u16 h82;
    u8 pad84[4];
    u16 h88;
} Ov09K9680;

extern u16 D_02291448[];
extern u16 D_022913E8[];
extern u8 D_02290C88[];
extern u8 g_021357C8[];
extern void sub_020cc7e0(u16, s32);
extern void sub_020cc7b4(u16, u16);
extern void sub_020cc81c(u16, s16, s16);
extern s32 sub_0208113c(void);
extern u32 sub_0208118c(void);
extern u32 sub_0208119c(void);
extern s32 __aeabi_idivmod(s32, s32);
extern s32 sub_02055d70(void *, s32);
extern u32 sub_02080aac(void);
extern void sub_0204bfa4(s32);
extern u32 sub_02080abc(void);
extern u32 sub_02080aec(void);

u8 func_ov09_02289A78(Ov09K9680 *o, s32 p)
{
    u8 cnt;
    u8 n;
    u8 i;
    u8 m;
    u8 sel;
    s32 r;
    s32 a;
    u32 x;
    u32 y;
    u8 lo;
    u8 s;

    cnt = 0;
    if (p == 0) {
        for (i = 0; i < 0x30; i++) {
            if (D_02291448[i] != 0xffff) {
                cnt = cnt + 1;
            }
        }
    } else if (p == 1) {
        for (i = 0; i < 0x39; i++) {
            if (*(s32 *)(g_021357C8 + i * 8 + 0x4530) != 0) {
                cnt = cnt + 1;
            }
        }
    } else if (p == 2) {
        for (i = 0; i < 0x30; i++) {
            if (D_022913E8[i] != 0xffff) {
                cnt = cnt + 1;
            }
        }
    } else if (p == 3) {
        for (i = 0; i < 0x63; i++) {
            if (*(s32 *)(g_021357C8 + i * 0xc + 0x408c) != 0) {
                cnt = cnt + 1;
            }
        }
    }    if (cnt > 6) {
        m = cnt - 6;
    } else {
        m = 0;
    }
    n = cnt;
    if (cnt > 6) {
        n = 6;
    }
    sel = o->h82 + o->h88;
    if (o->h7c == 0) {
        sub_020cc7e0(3, 1);
        sub_020cc7e0(4, 1);
        sub_020cc7b4(3, 0);
        sub_020cc7b4(4, 2);
        o->h7c = 1;
    } else if (o->h7c == 1) {
        sub_020cc81c(3, 0x48, (s16)(o->h82 * 16 + 0x30));
        sub_020cc81c(4, 0xd8, (s16)(o->h82 * 16 + 0x30));
        if (sub_0208113c() != 0) {
            x = sub_0208118c();
            y = sub_0208119c();
            if (x > 0xe8 && x <= 0xf8 && y > 0x28 && y <= 0x9c && m != 0) {
                a = __aeabi_idivmod(0x64, m + 1);
                o->h88 = __aeabi_idivmod((u16)(y - 0x28), a);
                if (o->h88 > m) {
                    o->h88 = m;
                }
            }
        }
        r = sub_02055d70(D_02290C88, 8);
        a = r >> 8;
        s = 0xff;
        if (a != 0xff) {
            if (!(sub_02080aac() & 0xf0)) {
                s = (u8)a;
                if (s < n) {
                    o->h82 = s;
                    s = 6;
                }
            }
        } else {
            a = (u8)r;
            if (a != 0xff) {
                if (!(sub_02080aac() & 0xf0)) {
                    s = a;
                    if (s < n) {
                        if (o->h82 != s) {
                            sub_0204bfa4(0);
                        }
                        o->h82 = s;
                    }
                    if (s == 7) {
                        s = 0xff;
                    }
                }
            } else {
                if (sub_02080abc() & 1) {
                    s = 6;
                } else {
                    if (sub_02080abc() & 2) {
                        s = 7;
                    }
                }
            }
        }
        if (s == 6) {
            if (sel == o->h82 + o->h88) {
                sub_0204bfa4(1);
                return (u8)(o->h82 + o->h88);
            }
        } else if (s == 7) {
            sub_0204bfa4(3);
            return 0xfe;
        } else if (sub_02080aec() & 0x40) {
            if (o->h82 == 0) {
                if (o->h88 == 0) {
                    o->h82 = n;
                    o->h88 = m;
                } else {
                    o->h88 = o->h88 - 1;
                    o->h82 = 1;
                }
            }
            o->h82 = o->h82 - 1;
            sub_0204bfa4(0);
        } else if (sub_02080aec() & 0x80) {
            o->h82 = o->h82 + 1;
            if (o->h82 == n) {
                if (o->h88 >= m) {
                    o->h82 = 0;
                    o->h88 = 0;
                } else {
                    o->h88 = o->h88 + 1;
                    o->h82 = n - 1;
                }
            }
            sub_0204bfa4(0);
        } else if (sub_02080aec() & 0x20) {
            if (o->h88 < 6) {
                if (o->h88 != 0) {
                    o->h88 = 0;
                    sub_0204bfa4(0);
                }
            } else {
                o->h88 = o->h88 - 6;
                sub_0204bfa4(0);
            }
        } else if (sub_02080aec() & 0x10) {
            if (o->h88 < m - 6) {
                o->h88 = o->h88 + 6;
                sub_0204bfa4(0);
            } else if (o->h88 != m) {
                o->h88 = m;
                sub_0204bfa4(0);
            }
        }
        if (sel != o->h82 + o->h88) {
            return 0xfd;
        }
    }
    return 0xff;
}





