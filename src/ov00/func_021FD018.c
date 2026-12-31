#include "types.h"
#include "ov00_t.h"

typedef struct {
    u8 pad0[0x1c]; s16 st; s16 cnt; u16 h20; s8 c22; s8 c23; s16 h24; s16 h26; s8 b28; u8 b29;
} Obj;
typedef struct { u32 w[12]; } Blob48;
extern Blob48 D_02206730;
extern Obj *sub_0208245c(void);
extern void sub_0203d43c(void);
extern s32 sub_0204e8d4(s32, s32, s8);
extern void sub_0204edbc(s32, s32, s8);
extern s32 sub_0204f510(void *);
extern void sub_0205014c(u16, s16, s32, u16, s32, s32, s32, s32, u8, s8);
extern void func_ov00_021FD288(u8, s32, s32, s32);
extern void sub_021fde88(void);

void func_ov00_021FD018(void)
{
    Obj *o = sub_0208245c();
    s32 st;
    if (o->cnt != 0) {
        o->cnt = o->cnt - 1;
        return;
    }
    st = o->st;
    switch (st) {
    case 0:
        sub_0203d43c();
        o->b28 = sub_0204e8d4(0x73, -1, o->c22);
        sub_0204edbc(1, -1, o->c22 + 3);
        sub_0204edbc(2, -1, o->c22 + 3);
        sub_0204edbc(0, -1, o->c22 + 4);
        o->st = o->st + 1;
        break;
    case 1: {
        Blob48 loc;
        s32 i;
        loc = D_02206730;
        *(s8 *)((u8 *)&loc + 0xc) = o->b28;
        o->b29 = sub_0204f510(&loc);
        sub_0205014c(0x25d, 999, 999, o->c23, 0, 0, 0, 0, o->b29, 0);
        sub_0205014c(0x1e7, 999, 999, (u16)(o->c23 + 1), 0, 0, 0, 0, o->b29, 1);
        for (i = 0; i < 4; i++) {
            sub_0205014c(0x25e, 999, 999, (u16)(o->c23 + 2), 0, 0, 0, 0, o->b29, i + 2);
        }
        o->st = o->st + 1;
        break;
    }
    case 2:
        func_ov00_021FD288(o->b29, o->h24, o->h20, o->h26);
        o->st = 500;
        break;
    case 500:
        break;
    case 10000:
        sub_021fde88();
        break;
    }
}
