#include "types.h"
#include "ov09_k.h"
#include "nitro_hwreg.h"

typedef struct {
    u8 pad0[0x4c];
    s32 w4c;
    s32 w50;
    u16 h54;
    u8 pad56[0x20];
    u8 b76;
    u8 b77;
    u16 h78;
    u8 pad7a[4];
    u16 h7e;
} Ov09K3DE0;

extern u8 D_02291198[];
extern void sub_0202eb88(s32);
extern void sub_02049d94(s32, s32, s32, s32);
extern void sub_02049e24(s32, s32, s32, s32);
extern void sub_0204b62c(s32, s16, s16);
extern void sub_0204b64c(s32, s16, s16);
extern void sub_0207f158(void *, s32, s32, s32);
extern void sub_0207f194(void *, s32, s32, s32);
extern s32 sub_0204d1b0(s16, s16, s16, s32, s32);
extern s32 sub_0204d180(s16, s16, s16, s32, s32);
extern u8 sub_0204ef08(s32, s32, s32);
extern u8 sub_0204edbc(s32, s32, s8);
extern void sub_0204e848(s32, s32);
extern void sub_0204e82c(s32, s32);
extern void sub_020cc4c8(void *, s32);

void func_ov09_02283DE0(Ov09K3DE0 *o)
{
    sub_0202eb88(0xd);
    { volatile u16 *r = (volatile u16 *)REG_POWCNT_ADDR; *r = *r & ~0x8000; }
    sub_02049d94(0, 1, 2, 3);
    sub_02049e24(0, 1, 2, 3);
    sub_0204b62c(0, 0, 0);
    sub_0204b62c(1, 0, 0);
    sub_0204b62c(2, 0, 0);
    sub_0204b62c(3, 0, 0);
    sub_0204b64c(0, 0, 0);
    sub_0204b64c(1, 0, 0);
    sub_0204b64c(2, 0, 0);
    sub_0204b64c(3, 0, 0);
    sub_0207f158((u8 *)o + 0x1c, 0x77, 3, 0xd);
    sub_0207f194((u8 *)o + 0x34, 0x77, 3, 0xe);
    o->w4c = sub_0204d1b0(0xea, 6, 6, 1, 0x2710);
    o->w50 = sub_0204d180(0xda, 6, 6, 1, 0x2710);
    o->b77 = sub_0204ef08(2, -1, 0xf);
    o->b76 = sub_0204edbc(2, -1, 0xf);
    sub_0204e848(0, 1);
    sub_0204e82c(0, 1);
    sub_020cc4c8(D_02291198, 0x1d);
    o->h78 = 0;
    o->h54 = 0;
    o->h7e = 0;
}



