#include "types.h"
#include "nitro_hwreg.h"

extern void sub_0204b6bc(s16, s16, s16, s16, s16);
extern void sub_0204b738(s16, s16, s16, s16, s16);
extern void sub_02001fcc(s32);
extern void sub_020016d8(s32);
extern void sub_02001e60(s32);
extern void sub_0200165c(s32);
extern void sub_02000e3c(s32, s32, s32);
extern void sub_02000e20(s32);
extern void func_arm9_02049BC8(u8);
extern void func_arm9_02049C0C(u8);
extern void sub_02049d94(s32, s32, s32, s32);
extern void sub_02049e24(s32, s32, s32, s32);
extern void sub_02001d4c(s32);
extern void sub_02001c94(s32);
extern void sub_020015d0(s32);
extern void sub_02001544(s32);

/* NitroSDK gx.h */
static inline void GX_SetDispSelect(s32 sel)
{
    reg_GX_POWCNT = (reg_GX_POWCNT & ~0x8000) | (sel << 15);
}

static inline void GX_SetOBJVRamModeChar(s32 mode)
{
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x00300010) | mode;
}

static inline void GXS_SetOBJVRamModeChar(s32 mode)
{
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~0x00300010) | mode;
}

static inline void GX_SetBGScrOffset(s32 offset)
{
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x38000000) | (offset << 27);
}

static inline void GX_SetBGCharOffset(s32 offset)
{
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x07000000) | (offset << 24);
}

void func_arm9_0207FA24(void)
{
    sub_0204b6bc(1, 0, 1, 1, 1);
    sub_0204b738(1, 0, 1, 1, 1);
    GX_SetDispSelect(1);
    sub_02001fcc(1);
    sub_020016d8(4);
    sub_02001e60(2);
    sub_0200165c(8);
    sub_02000e3c(1, 0, 0);
    sub_02000e20(0);
    GX_SetOBJVRamModeChar(0x200010);
    GXS_SetOBJVRamModeChar(0x200010);
    func_arm9_02049BC8(0x1f);
    func_arm9_02049C0C(0x1f);
    sub_02049d94(0, 1, 2, 3);
    sub_02049e24(0, 1, 2, 3);
    GX_SetBGScrOffset(0);
    GX_SetBGCharOffset(0);
    sub_02001d4c(0x10);
    sub_02001c94(0x20);
    sub_020015d0(0x80);
    sub_02001544(0x100);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & 0x43) | 0x4004;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & 0x43) | 0x4208;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & 0x43) | 0x4410;
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & 0x43) | 0x4614;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & 0x43) | 0x4004;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & 0x43) | 0x4208;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & 0x43) | 0x4410;
    reg_G2_BG3CNT = (reg_G2_BG3CNT & 0x43) | 0x4614;
}
