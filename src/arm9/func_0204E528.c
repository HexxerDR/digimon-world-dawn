#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 b0;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 ha;
    s16 hc;
    s16 he;
    s16 h10;
    s32 w14;
    s16 h18;
    s16 h1a;
} Cfg0204E528;

typedef struct {
    u16 flags;
    s8 b2;
    s8 b3;
    u16 h4;
    u16 h6;
    u8 pad8[6];
    s16 he;
    s16 h10;
    s16 h12;
    s16 h14;
    s16 h16;
    s16 h18;
    s16 h1a;
    s16 h1c;
    u8 pad1e[2];
    s32 w20;
    s32 w24;
    u8 pad28[0x1c];
    void (*cb)();
} Rec0204E528;

extern Rec0204E528 *sub_0204fbdc(u8);
extern void sub_0204a984(s32, s32, s32, s32, s32, s32);
extern void sub_0204a8e0(s32, s32, s32, s32, s32, s32);
extern void sub_0204a3d0(Cfg0204E528 *);
extern void sub_0204a3a4(Cfg0204E528 *);

Rec0204E528 * sub_0204fbdc__fit(s32 p0);
void func_arm9_0204E528(void)
{
    Cfg0204E528 c;
    s32 i;
    Rec0204E528 *s;

    for (i = 0; i < 8; i++) {
        s = sub_0204fbdc__fit(i);
        if (s->flags != 0) {
            if (s->flags & 0x200) {
                if (s->w20 != 0) {
                    if (s->flags & 1) {
                        sub_0204a984(s->b3, s->he, s->h10, s->h12, s->h14, s->h6);
                    } else {
                        sub_0204a8e0(s->b3, s->he, s->h10, s->h12, s->h14, s->h6);
                    }
                }
                if (s->w24 != 0) {
                    if (s->flags & 1) {
                        sub_0204a984(s->b2, s->he, s->h10, s->h12, s->h14, s->h4);
                    } else {
                        sub_0204a8e0(s->b2, s->he, s->h10, s->h12, s->h14, s->h4);
                    }
                }
                if (s->h1a == 0) {
                    s->he = s->h16;
                } else if (s->he < s->h16) {
                    s->he = s->he + s->h1a;
                    if (s->he > s->h16) s->he = s->h16;
                } else {
                    s->he = s->he - s->h1a;
                    if (s->he < s->h16) s->he = s->h16;
                }
                if (s->h1c == 0) {
                    s->h10 = s->h18;
                } else if (s->h10 < s->h18) {
                    s->h10 = s->h10 + s->h1c;
                    if (s->h10 > s->h18) s->h10 = s->h18;
                } else {
                    s->h10 = s->h10 - s->h1c;
                    if (s->h10 < s->h18) s->h10 = s->h18;
                }
                if (s->he == s->h16 && s->h10 == s->h18) {
                    s->flags &= ~0x200;
                }
                s->flags |= 0xc000;
            }
            if (s->cb != 0) {
                s->cb(s->flags, s);
            }
            if ((s->flags & 0x4000) && s->w20 != 0) {
                c.b0 = s->b3;
                c.h2 = 0;
                c.h4 = 0;
                c.h6 = s->he;
                c.h8 = s->h10;
                c.ha = 0;
                c.hc = 0;
                c.he = s->h12;
                c.h10 = s->h14;
                c.w14 = s->w20;
                c.h18 = s->h12;
                c.h1a = s->h14;
                if (s->flags & 1) {
                    sub_0204a3d0(&c);
                } else {
                    sub_0204a3a4(&c);
                }
            }
            if ((s->flags & 0x8000) && s->w24 != 0) {
                c.b0 = s->b2;
                c.h2 = 0;
                c.h4 = 0;
                c.h6 = s->he;
                c.h8 = s->h10;
                c.ha = 0;
                c.hc = 0;
                c.he = s->h12;
                c.h10 = s->h14;
                c.w14 = s->w24;
                c.h18 = s->h12;
                c.h1a = s->h14;
                if (s->flags & 1) {
                    sub_0204a3d0(&c);
                } else {
                    sub_0204a3a4(&c);
                }
            }
            s->flags &= ~0xc000;
        }
    }
}
