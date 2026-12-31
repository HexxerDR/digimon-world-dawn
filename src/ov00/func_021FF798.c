#include "types.h"
#include "ov00_t.h"

typedef struct { u16 id; u8 pad[6]; } Row8;
typedef struct { s32 w; s32 h; } Dim;
typedef struct { s32 f0; s32 *src; s32 dst; s32 f0c; s32 f10; s16 f14; s16 f16; } Req;
extern Row8 D_020FEDD8[];
extern Dim *D_02172FD8[];
extern s8 D_0217DF8C[];
extern u8 D_0220EE40[];
extern u8 D_0220EE44[];
extern u16 D_02214A80[];
extern s16 D_022141F0;
extern s8 D_0217E308[];
extern void sub_02004934(void *, void *, s32);
extern void sub_0207df58(void *, void *, void *);
extern void sub_0207de44(void *, void *);
extern s16 sub_022004d8(s16);
extern void sub_02049f5c(void *);

s32 func_ov00_021FF798(s32 i, s8 b)
{
    u32 k = D_020FEDD8[i].id;
    u8 c[0x18];
    Req r = {0, 0, 0, 0, 0, 0, 0};
    u8 a[8];
    if (D_02172FD8[k] == 0) {
        D_0217DF8C[k] = b;
        sub_02004934(a, D_0220EE40, k);
        sub_0207df58(c, D_0220EE44, a);
        sub_0207de44(&D_02172FD8[k], c);
    }
    if (D_02214A80[k] == 0xffff) {
        s16 v;
        s32 *q;
        v = D_02172FD8[k]->h << 1;
        D_02214A80[k] = sub_022004d8(v / 128 + (s16)(v % 128 != 0));
        q = (s32 *)D_02172FD8[k];
        r.src = q + 2;
        r.dst = (D_022141F0 + D_02214A80[k]) * 128 + 0x6400000;
        r.f14 = q[1] * q[0];
        sub_02049f5c(&r);
    }
    D_0217E308[k]++;
    return (s16)D_02214A80[k];
}
