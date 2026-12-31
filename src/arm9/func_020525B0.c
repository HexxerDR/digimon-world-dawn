#include "types.h"
#include "arm9_ca.h"

typedef struct {
    u8 pad[0xa];
    u16 w0;
    u8 pad2[6];
    s16 w;
    s16 h;
    u8 pad3[6];
    s32 v1c;
    s32 v20;
} S020525B0;

extern s16 *sub_0204fbdc(u8);
extern void sub_0204fd1c(u8, s32, s32, s16, s16, s32);
extern void sub_0204a1d8(s32, u16, s32, s32);
extern void sub_0204a084(s32, u16, s32, s32);
extern void sub_0204ff40(u8);

void func_arm9_020525B0(S020525B0 *p, s32 a, s32 b, u8 id)
{
    s8 *q = (s8 *)sub_0204fbdc(id);
    sub_0204fd1c(id, a, b, p->w, p->h, p->v20);
    if (*(u16 *)q & 1) {
        sub_0204a1d8(q[2], p->w0, p->w * p->h, p->v1c);
    } else {
        sub_0204a084(q[2], p->w0, p->w * p->h, p->v1c);
    }
    sub_0204ff40(id);
}




