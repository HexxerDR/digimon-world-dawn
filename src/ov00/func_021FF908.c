#include "types.h"
#include "ov00_t.h"

typedef struct { u16 id; u8 pad[6]; } Row8;
typedef struct { s32 w; s32 h; } Dim;
typedef struct { s32 f0; s32 src; s32 dst; s32 f0c; s32 f10; s16 f14; s16 f16; } Req;
extern Row8 D_020FEDD8[];
extern Dim *D_02172FD8[];
extern s8 D_0217DF8C[];
extern u8 D_0220EE50[];
extern u8 D_0220EE54[];
extern u16 D_0221438C[];
extern s8 D_0217E308[];
extern void sub_02004934(void *, void *, s32);
extern void sub_0207df58(void *, void *, void *);
extern void sub_0207dd30(void *, void *);
extern s16 sub_02200528(s16);
extern s32 sub_0204a05c(s32);
extern void sub_0207e10c(void *, s32, u8, s32);
extern void sub_02049f5c(void *);

s32 func_ov00_021FF908(s32 i, u8 b)
{
    u8 c[0x18];
    Req r = {0, 0, 0, 0, 0, 0, 0};
    u8 a[8];
    u32 k = D_020FEDD8[i].id;
    s32 buf;
    if (D_02172FD8[k] == 0) {
        D_0217DF8C[k] = b;
        sub_02004934(a, D_0220EE50, k);
        sub_0207df58(c, D_0220EE54, a);
        sub_0207dd30(&D_02172FD8[k], c);
    }
    if (D_0221438C[k] == 0xffff) {
        s32 d = 0x6600000;
        s16 v = D_02172FD8[k]->h * D_02172FD8[k]->w * 2;
        D_0221438C[k] = sub_02200528(v / 128 + (s16)(v % 128 != 0));
        buf = sub_0204a05c(D_02172FD8[k]->h * D_02172FD8[k]->w * 2);
        sub_0207e10c((s32 *)D_02172FD8[k] + 2, buf, b << 4, D_02172FD8[k]->h * D_02172FD8[k]->w);
        r.src = buf;
        d += D_0221438C[k] << 7;
        r.dst = d;
        r.f14 = D_02172FD8[k]->h * D_02172FD8[k]->w * 2;
        sub_02049f5c(&r);
    }
    D_0217E308[k]++;
    return (s16)D_0221438C[k];
}
