#include "types.h"
#include "arm9_d.h"

typedef struct {
    u16 flags;
    s8 b2;
    s8 b3;
    u16 h4;
    u16 h6;
    u16 h8;
    u16 ha;
    u16 hc;
    s16 he;
    s16 h10;
    s16 h12;
    s16 h14;
    u8 pad16[0xa];
    s32 w20;
    s32 w24;
    u8 pad28[6];
    u8 b2e[0x14];
    u8 pad42[2];
    void (*cb)();
} Rec0204F99C;

extern Rec0204F99C *sub_0204fbdc(u8);
extern void sub_0204b99c(u8, u16);
extern void sub_0204bb80(s32);
extern void sub_0207ad14(s32);
extern void sub_0204a984(s32, s32, s32, s32, s32, s32);
extern void sub_0204b934(u8, u16);
extern void sub_0204bb18(s32);
extern void sub_0207ac54(s32);
extern void sub_0204a8e0(s32, s32, s32, s32, s32, s32);
extern void sub_0204f944(s32, u16);

void func_arm9_0204F99C(u8 id)
{
    Rec0204F99C *p;
    s32 i;
    u8 b;

    p = sub_0204fbdc(id);
    if (p->flags == 0) {
        return;
    }
    if (p->cb != 0) {
        p->flags = p->flags | 0x400;
        p->cb(p->flags, p);
    }
    if (p->flags & 1) {
        if (p->h8 != 0xffff) {
            sub_0204b99c(p->b2, p->h8);
        }
        if (p->ha != 0xffff) {
            sub_0204b99c(p->b3, p->ha);
        }
        if (p->hc != 0xffff) {
            sub_0204bb80(4);
        }
        i = 0;
        do {
            b = p->b2e[i];
            if (b != 0xff) {
                sub_0207ad14(b);
            }
            i = i + 1;
        } while (i < 0x14);
        if (p->w20 != 0) {
            sub_0204a984(p->b3, p->he, p->h10, p->h12, p->h14, p->h6);
        }
        if (p->w24 != 0) {
            sub_0204a984(p->b2, p->he, p->h10, p->h12, p->h14, p->h4);
        }
    } else {
        if (p->h8 != 0xffff) {
            sub_0204b934(p->b2, p->h8);
        }
        if (p->ha != 0xffff) {
            sub_0204b934(p->b3, p->ha);
        }
        if (p->hc != 0xffff) {
            sub_0204bb18(4);
        }
        i = 0;
        do {
            b = p->b2e[i];
            if (b != 0xff) {
                sub_0207ac54(b);
            }
            i = i + 1;
        } while (i < 0x14);
        if (p->w20 != 0) {
            sub_0204a8e0(p->b3, p->he, p->h10, p->h12, p->h14, p->h6);
        }
        if (p->w24 != 0) {
            sub_0204a8e0(p->b2, p->he, p->h10, p->h12, p->h14, p->h4);
        }
    }
    if (p->w20 != 0) {
        sub_0204f944(p->w20, p->flags);
    }
    if (p->w24 != 0) {
        sub_0204f944(p->w24, p->flags);
    }
    p->flags = 0;
}
