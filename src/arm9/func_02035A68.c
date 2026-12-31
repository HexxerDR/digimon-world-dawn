#include "types.h"
#include "arm9_bb.h"
#include "nitro_hwreg.h"

typedef struct {
    u8 pad0[0x1c];
    s16 h1c;
    s16 h1e;
    u8 b20;
    u8 b21;
    u16 h22;
    u16 h24;
} O02035A68;

extern O02035A68 *sub_0208245c(void);
extern void sub_0204c19c(void);
extern void sub_0204c1b4(void);
extern void sub_0202de40(void);
extern void sub_0202de5c(void);
extern void sub_0202eb88(s32);
extern void sub_02036d40(void);
extern void sub_020603a0(void);
extern void sub_020603f0(void);
extern void sub_0204e82c(s32, s32);
extern void sub_0204e848(s32, s32);
extern void sub_0204a3fc(s32, void *);
extern u16 sub_0204b184(void *, s8, s32, s8, s8, s8, u8, u8, u8, u8);
extern u16 sub_0204b20c(void *, s8, s32, s8, s8, s8, u8, u8, u8, u8);
extern s32 sub_0204d180(s16, s16, s16, s32, s32);
extern s32 sub_0204d1b0(s16, s16, s16, s32, s32);
extern void sub_020384f0(s32, s32, s32, s32, s32);
extern s32 sub_0204cca4(s32, s32, u16, s16, s16);
extern s32 sub_0204cd00(s32, s32, u16, s16, s16);
extern void sub_0204c1cc(void);
extern void sub_0204c1e4(void);
extern s32 sub_0204cf78(s32);
extern s32 sub_0204cf8c(s32);
extern s32 sub_0203913c(void);
extern s32 sub_0204cd5c(s32, s32, u16, s16, s16);
extern s32 sub_0204cdb4(s32, s32, u16, s16, s16);
extern void sub_02035e64(void);

void func_arm9_02035A68(void)
{
    O02035A68 *o;
    u8 buf[0x18];

    o = sub_0208245c();
    if (o->h1e != 0) {
        o->h1e = o->h1e - 1;
        return;
    }
    switch (o->h1c) {
    case 0:
        sub_0204c19c();
        sub_0204c1b4();
        sub_0202de40();
        sub_0202de5c();
        reg_GX_POWCNT = reg_GX_POWCNT | 0x8000;
        sub_0202eb88(4);
        sub_0202eb88(2);
        sub_02036d40();
        sub_020603a0();
        sub_020603f0();
        sub_0204e82c(1, 2);
        sub_0204e848(0, 1);
        o->h1c = o->h1c + 1;
        return;
    case 1:
        sub_0204a3fc(0x5c, buf);
        o->h22 = sub_0204b184(buf, 3, 0xffff, 2, 0, 0, 0x20, 0x18, 0, 0);
        o->h24 = sub_0204b20c(buf, 3, 0xffff, 0, 0, 0, 0x20, 0x18, 0, 0);
        o->b20 = sub_0204d180(0x22, 0xe, 6, 1, 0x2710);
        o->b21 = sub_0204d1b0(2, 0xe, 6, 1, 0x2710);
        o->h1c = o->h1c + 1;
        return;
    case 2:
        sub_020384f0(5, 9, 0, 0, 3);
        sub_0204cca4(0, 0x100, 0, 0, 4);
        sub_0204cca4(0x900, 0x100, 0, 0, 4);
        sub_0204cca4(0xa00, 0x300, 0, 0, 4);
        sub_0204cd00(0, 0x100, 0, 0, 4);
        sub_0204cd00(0x900, 0x100, 0, 0, 4);
        sub_0204cd00(0xa00, 0x300, 0, 0, 4);
        sub_0204c1cc();
        sub_0204c1e4();
        o->h1c = o->h1c + 1;
        return;
    case 3:
        if (sub_0204cf78(-1) == 1) {
            return;
        }
        if (sub_0204cf8c(-1) != 1) {
            o->h1c = 500;
        }
        return;
    case 500:
        if (sub_0203913c() == 0) {
            o->h1c = 10000;
        }
        return;
    case 10000:
        sub_0204cd5c(0, 0x100, 0, 0, 4);
        sub_0204cd5c(0x900, 0x100, 0, 0, 4);
        sub_0204cd5c(0xa00, 0x300, 0, 0, 4);
        sub_0204cdb4(0, 0x100, 0, 0, 4);
        sub_0204cdb4(0x900, 0x100, 0, 0, 4);
        sub_0204cdb4(0xa00, 0x300, 0, 0, 4);
        o->h1c = o->h1c + 1;
        return;
    case 10001:
        if (sub_0204cf78(-1) == 1) {
            return;
        }
        if (sub_0204cf8c(-1) == 1) {
            return;
        }
        sub_02035e64();
        return;
    }
}
