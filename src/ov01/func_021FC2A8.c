#include "types.h"

extern u32 DAT_0221AA24[];
extern u32 DAT_0221AC18[];
extern s32 DAT_0221A964[];
extern s32 DAT_0221A978[];
extern u32 DAT_0221B488[];
extern u32 DAT_0221C180[];
extern u32 DAT_0221AE0C[];
extern u32 DAT_0221D4F4[];
extern u32 DAT_0221E1EC[];
extern u32 DAT_0221BB04[];
extern u32 DAT_0221DB70[];
extern u32 DAT_0221CE78[];
extern u32 DAT_0221E868[];
extern u8 DAT_022273D4[];
extern u8 DAT_02227234[];
extern u8 DAT_02227714[];
extern u8 DAT_02227094[];
extern u8 DAT_022278B4[];
extern u8 DAT_02227574[];
extern u32 DAT_0221C7FC[];
extern u8 DAT_02227A54[];
extern s32 DAT_0221A98C[];
extern s32 DAT_0221A9A0[];
typedef struct {
    u8 f0;
    u8 pad1;
    s16 f2;
    s16 f4;
    u16 f6;
    u16 f8;
} Work0221A950;

extern Work0221A950 DAT_0221A950;

void sub_0201a154(void *, s32, s32);

void func_ov01_021FC2A8(void)
{
    s32 k;
    u8 *pa;
    u8 *pc;

    __clear(DAT_0221AA24, 0x1f4);
    __clear(DAT_0221AC18, 0x1f4);
    pa = (u8 *)DAT_0221AA24;
    pc = (u8 *)DAT_0221AC18;
    for (k = 0; k < 5; k++) {
        DAT_0221A964[k] = (s32)pa;
        DAT_0221A978[k] = (s32)pc;
        pa += 0x64;
        pc += 0x64;
    }
    __clear(DAT_0221B488, 0x67c);
    __clear(DAT_0221C180, 0x67c);
    __clear(DAT_0221AE0C, 0x67c);
    __clear(DAT_0221D4F4, 0x67c);
    __clear(DAT_0221E1EC, 0x67c);
    __clear(DAT_0221BB04, 0x67c);
    __clear(DAT_0221DB70, 0x67c);
    __clear(DAT_0221CE78, 0x67c);
    __clear(DAT_0221E868, 0x882c);
    sub_0201a154(DAT_022273D4, 0, 0x19f);
    sub_0201a154(DAT_02227234, 0, 0x19f);
    sub_0201a154(DAT_02227714, 0, 0x19f);
    sub_0201a154(DAT_02227094, 0, 0x19f);
    sub_0201a154(DAT_022278B4, 0, 0x19f);
    sub_0201a154(DAT_02227574, 0, 0x19f);
    __clear(DAT_0221C7FC, 0x67c);
    sub_0201a154(DAT_02227A54, 0, 0x19f);
    __clear(DAT_0221A98C, 0x14);
    __clear(DAT_0221A9A0, 0x14);
    DAT_0221A950.f0 = 1;
    DAT_0221A950.f6 = 0;
    DAT_0221A950.f8 = 0;
}