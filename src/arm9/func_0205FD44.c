#include "types.h"
#include "arm9_bb.h"

typedef struct E0205FD44 {
    s32 w0;
    u16 h4;
    u8 pad6[4];
    u16 ha;
    u16 hc;
    u8 padE[4];
    u16 h12;
    u16 h14;
    u8 pad16[6];
    s32 w1c;
    s32 w20;
} E0205FD44;

typedef struct O0205FD44 {
    u8 pad0[0x1e];
    u8 b1e;
    u8 b1f;
    s16 h20;
    u16 h22;
    s32 *p24;
    s16 *p28;
    u8 pad2c[2];
    s16 h2e;
    u8 pad30[4];
    s16 *p34;
    u16 h38;
    u16 h3a;
    s16 h3c;
    s16 h3e;
    u8 pad40[4];
    E0205FD44 *p44;
    u8 b48;
    u8 b49;
    u8 b4a[1];
} O0205FD44;

extern s16 *sub_0204a05c(u32);
extern void sub_02051330(E0205FD44 *);
extern void sub_0205297c(void);
extern void sub_020529ac(void);
extern s32 sub_02052a0c(E0205FD44 *, void *, u16, s32);
extern void sub_02052474(s16, s16, E0205FD44 *, s32);
extern void sub_020525b0(E0205FD44 *, s16, s16);
extern void sub_02052994(void);
extern void sub_020529c4(void);
extern u8 g_arm9_021191D8[];

void func_arm9_0205FD44(O0205FD44 *o)
{
    s32 i;
    s32 id;
    E0205FD44 *e;
    E0205FD44 *base;
    s32 off;
    s32 j;
    u16 *buf;
    s32 k;

    if (o->h3c == o->h3e && o->b49 == 0) {
        return;
    }
    i = 0;
    o->b49 = 0;
    o->h3e = o->h3c;
    if (o->h2e <= 0) {
        return;
    }
    off = i;
    j = i;
    do {
        base = o->p44;
        id = o->p28[o->h3c + i];
        e = (E0205FD44 *)((u8 *)base + off);
        e->h4 = o->b1e;
        e->ha = o->h20 + i * (o->b1f * 2);
        e->hc = o->h22;
        e->h12 = o->b1f;
        e->h14 = 2;
        e->w1c = (s32)sub_0204a05c(o->b1f << 6);
        e->w20 = (s32)sub_0204a05c(o->b1f << 2);
        e->w0 = o->h38;
        sub_02051330(e);
        if (o->b4a[i] != 0) {
            if (o->b4a[i] == 1) {
                sub_0205297c();
            }
        } else {
            if (id == -3) {
                sub_0205297c();
            } else if (o->h3a == 1) {
                sub_020529ac();
            }
        }
        if (id == -1) {
            sub_02052a0c(e, g_arm9_021191D8, 0, 9999);
        } else if (id == -2) {
            buf = (u16 *)sub_0204a05c((o->b1f + 1) * 2);
            for (k = 0; k < o->b1f; k++) {
                buf[k] = 0x18;
            }
            buf[o->b1f] = 0xffff;
            sub_02052a0c(e, buf, 0, 9999);
        } else {
            sub_02052a0c(e, (void *)o->p24[id], 0, 9999);
        }
        if (o->b48 == 0xff) {
            sub_02052474(o->p34[j], o->p34[j + 1], e, o->b48);
        } else {
            sub_020525b0(e, o->p34[j], o->p34[j + 1]);
        }
        if (o->b4a[i] != 0) {
            if (o->b4a[i] == 1) {
                sub_02052994();
            }
        } else {
            if (id == -3) {
                sub_02052994();
            } else if (o->h3a == 1) {
                sub_020529c4();
            }
        }
        i = i + 1;
        off = off + 0x28;
        j = j + 2;
    } while (i < o->h2e);
}
