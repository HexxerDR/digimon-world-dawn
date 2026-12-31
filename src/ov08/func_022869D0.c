#include "types.h"
#include "nitro_hwreg.h"

extern void func_02049BC8(s32);
extern void func_02049C0C(s32);
extern void func_0207F990(void *);
extern void func_0204D444(s32);
extern void func_0204A8E0(u8, s32, s32, s32, s32, s32);
extern void func_0204A984(u8, s32, s32, s32, s32, s32);
extern void sub_0204B6BC(s32, s32, s32, s32, s32);
extern void sub_0204B738(s32, s32, s32, s32, s32);
extern void sub_02001FCC(s32);
extern void sub_020016D8(s32);
extern void sub_02001E60(s32);
extern void sub_0200165C(s32);
extern void sub_02000E3C(s32, s32, s32);
extern void sub_02000E20(s32);
extern void func_02049D94(s32, s32, s32, s32);
extern void func_02049E24(s32, s32, s32, s32);
extern void sub_02001D4C(s32);
extern void sub_02001C94(s32);
extern void sub_020015D0(s32);
extern void sub_02001544(s32);
extern void func_0207F194(void *, s32, s32, s32);
extern s32 func_0204D1B0(s16, s16, s16, s32, s32);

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

void func_ov08_022869D0(u8 *obj, s32 flag)
{
    if (flag == 0) {
        func_02049BC8(0);
        func_02049C0C(0);
        func_0207F990(obj + 0x34);
        func_0204D444(*(s32 *)(obj + 0x84));
        func_0204A8E0(2, 0, 0, 0x20, 0x18, 0);
        func_0204A8E0(3, 0, 0, 0x20, 0x18, 0);
        func_0204A984(2, 0, 0, 0x20, 0x18, 0);
        func_0204A984(3, 0, 0, 0x20, 0x18, 0);
        sub_0204B6BC(1, 1, 1, 1, 1);
        sub_0204B738(1, 1, 1, 1, 1);
        GX_SetDispSelect(1);
        sub_02001FCC(1);
        sub_020016D8(4);
        sub_02001E60(2);
        sub_0200165C(8);
        sub_02000E3C(1, 0, 0);
        sub_02000E20(0);
        GX_SetOBJVRamModeChar(0x200010);
        GXS_SetOBJVRamModeChar(0x200010);
        func_02049BC8(0x1F);
        func_02049C0C(0x1F);
        func_02049D94(0, 1, 2, 3);
        func_02049E24(0, 1, 2, 3);
        GX_SetBGScrOffset(0);
        GX_SetBGCharOffset(0);
        sub_02001D4C(0x10);
        sub_02001C94(0x20);
        sub_020015D0(0x80);
        sub_02001544(0x100);
        reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & 0x43) | 0x4004;
        reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & 0x43) | 0x420C;
        reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & 0x43) | 0x4414;
        reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & 0x43) | 0x4618;
        reg_G2_BG0CNT = (reg_G2_BG0CNT & 0x43) | 0x4004;
        reg_G2_BG1CNT = (reg_G2_BG1CNT & 0x43) | 0x420C;
        reg_G2_BG2CNT = (reg_G2_BG2CNT & 0x43) | 0x4414;
        reg_G2_BG3CNT = (reg_G2_BG3CNT & 0x43) | 0x4618;
    } else {
        func_02049BC8(0x1F);
        func_02049C0C(0x1F);
        func_0204A8E0(2, 0, 0, 0x20, 0x18, 0);
        func_0204A8E0(3, 0, 0, 0x20, 0x18, 0);
        func_0204A984(2, 0, 0, 0x20, 0x18, 0);
        func_0204A984(3, 0, 0, 0x20, 0x18, 0);
        func_0207F194(obj + 0x34, 0x7F, 3, 3);
        *(s32 *)(obj + 0x84) = func_0204D1B0(0x32, 0xE, 3, 1, 0x2710);
    }
}
