#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u32 fl;
    u8 pad4[8];
    s32 w0c;
    u8 pad10[4];
    s32 w14;
    s32 w18;
    s32 w1c;
    s32 w20;
    u16 h24;
    u16 h26;
    u8 pad28[4];
} E02058908;

extern E02058908 g_arm9_0216CF6C[];
extern void sub_02058dcc(s32);
extern void sub_02059154(E02058908 *);
extern void sub_0207c3c8(s32, s16, s16);
extern void sub_0207c37c(s32, s16, s16);
extern void sub_0205924c(E02058908 *);
extern void sub_02059270(E02058908 *);
extern void sub_0205929c(E02058908 *);
extern void sub_020592b8(E02058908 *);
extern void sub_0207c2bc(s32, s32);
extern void sub_0207c284(s32, s32);
extern void sub_0207c1e8(s32, s32);
extern void sub_0207c1b4(s32, s32);

void func_arm9_02058908(void)
{
    s32 i;
    s32 done;
    E02058908 *p;

    p = g_arm9_0216CF6C;
    for (i = 0; i < 0x100; i++) {
        if (p->fl & 1) {
            done = 0;
            if (p->fl & 4) {
                if (p->h26 != 0) {
                    p->h26 = p->h26 - 1;
                } else {
                    p->w14 = p->w14 + p->w1c;
                    p->w18 = p->w18 + p->w20;
                    if (p->fl & 0x200000) {
                        p->h24 = p->h24 - 1;
                        if (p->h24 == 0) {
                            done = 1;
                            p->fl = p->fl & ~0x200000;
                            if (p->fl & 0x400000) {
                                sub_02058dcc(p->w0c);
                                p->fl = p->fl & ~0x400000;
                            }
                        }
                    }
                    p->fl = p->fl | 0x100000;
                }
            }
            if (p->fl & 0x20000) {
                p->fl = p->fl & ~0x20000;
                sub_02059154(p);
            }
            if (p->fl & 0x10000) {
                p->fl = p->fl & ~0x10000 | 0x20000;
            } else {
                if (p->fl & 0x100000) {
                    if (p->fl & 0x80000000) {
                        sub_0207c3c8(p->w0c - 0x80, ((s16 *)p)[0xb], ((s16 *)p)[0xd]);
                    } else {
                        sub_0207c37c(p->w0c, ((s16 *)p)[0xb], ((s16 *)p)[0xd]);
                    }
                    p->fl = p->fl & ~0x100000;
                }
                if (p->fl & 0x1000000) {
                    sub_0205924c(p);
                    p->fl = p->fl & ~0x1000000;
                }
                if (p->fl & 0x2000000) {
                    sub_02059270(p);
                    p->fl = p->fl & ~0x2000000;
                }
                if (p->fl & 0x4000000) {
                    sub_0205929c(p);
                    p->fl = p->fl & ~0x4000000;
                }
                if (p->fl & 0x8000000) {
                    sub_020592b8(p);
                    p->fl = p->fl & ~0x8000000;
                }
                if (p->fl & 0x40000) {
                    if (p->fl & 0x80000000) {
                        sub_0207c2bc(p->w0c - 0x80, 0x10);
                    } else {
                        sub_0207c284(p->w0c, 0x10);
                    }
                    p->fl = p->fl & ~0x40000 | 2;
                }
                if (p->fl & 0x80000) {
                    if (p->fl & 0x80000000) {
                        sub_0207c1e8(p->w0c - 0x80, 0x10);
                    } else {
                        sub_0207c1b4(p->w0c, 0x10);
                    }
                    p->fl = p->fl & ~0x80000;
                    p->fl = p->fl & ~2;
                }
            }
            if (done == 1) {
                p->fl = p->fl & ~4;
            }
        }
        p++;
    }
}
