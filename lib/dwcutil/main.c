/* ov03_02233a2c: entry and main loop of the Wi-Fi setup screen (main.c of Nintendo's DWC utility). Our own C, but for one function:
 * Public code: pokebw2, lib/dwcutilui/src/main.c for 0x02233B68, with our names and the SDK's inline functions written out.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_d.h"
#include "shared/arm9_lib_f.h"
#include "shared/arm9_game_f.h"
#include "ov03_util.h"

typedef union {
    u32 raw;
    struct {
        u32 entry : 4; /* the screen the utility starts with */
        u32 flags : 28; /* bit 0: with Japanese */
    } fields;
} Ov03Param;

typedef struct {
    u32 value0;
    u32 value1;
    s32 value2;
    s32 value3;
} Ov03SceneValues;

/* This order gives the ROM's layout; it was found by hand and is not proven to be the original one. The public version (newer) keeps
 * these variables in one struct, whose field order does not give the layout. */
Ov03SceneValues data_02253A60; /* what the scenes hand each other */
u8 data_02253A50; /* the utility ends after this frame */
u8 data_02253A4C; /* the language */
void (*data_02253A5C)(void); /* the scene */
Ov03Param data_02253A58;
void *data_02253A54; /* the memory handed over by the game */

/* Library functions in arm9 */
void sub_02000df4(REGType16v *reg, s32 brightness); /* GXx_SetMasterBrightness_ */
void sub_0200283c(REGType16v *reg, s32 planes, s32 brightness); /* G2x_SetBlendBrightness_ */

BOOL func_ov03_02233F54(s32 language, s32 param);
void func_ov03_02233E84(void);
void func_ov03_02233B68(void);
void func_ov03_02233B10(void);

/* 0x02233FD8 DWC_StartUtility */
s32 func_ov03_02233FD8(void *work, s32 language, s32 param)
{
    data_02253A54 = work;
    if (!func_ov03_02233F54(language, param)) {
        return -1;
    }
    data_02253A50 = FALSE;
    func_ov03_02233E84();
    func_ov03_02233B68();
    func_ov03_02244DE4();
    func_ov03_02233B00(func_ov03_02234954);
    do {
        func_ov03_0224C1EC();
        data_02253A5C();
        func_ov03_0224CD24(0);
        func_ov03_0224BC00();
        func_ov03_0224C924();
        sub_02006c00();
    } while (!data_02253A50);
    func_ov03_02233B10();
    return 0;
}

/* 0x02233F54 checkParam: Japanese only with its flag, the flag only with Japanese */
BOOL func_ov03_02233F54(s32 language, s32 param)
{
    data_02253A4C = language;
    data_02253A58.raw = param;
    if (language < 0 || language > 5) {
        return FALSE;
    }
    if (data_02253A58.fields.entry > 1) {
        return FALSE;
    }
    if (language != 0 && (data_02253A58.fields.flags & 1) != 0) {
        return FALSE;
    }
    if (language == 0 && (data_02253A58.fields.flags & 1) == 0) {
        return FALSE;
    }
    return TRUE;
}

static inline BOOL Ov03DisableIrq(void) /* OS_DisableIrq */
{
    BOOL old = reg_OS_IME;

    reg_OS_IME = 0;
    return old;
}

/* 0x02233E84 initGame */
void func_ov03_02233E84(void)
{
    void *work;

    Ov03DisableIrq();
    sub_02000efc();
    reg_GXS_DB_DISPCNT &= ~0x10000;
    if (!sub_020065c8()) {
        sub_02006fdc();
    }
    if (!sub_020069fc()) {
        sub_02006fdc();
    }
    sub_02000f44(0);
    sub_02000df0();
    sub_0200ae60(-1);
    sub_0200cfe4();
    sub_0200e81c();
    sub_02000efc();
    reg_GXS_DB_DISPCNT &= ~0x10000;
    func_ov03_0224CB28();
    func_ov03_0224BBC0(data_02253A54);
    func_ov03_0224C32C();
    func_ov03_0224CE38();
    func_ov03_0224A170();
    func_ov03_0224C238();
    func_ov03_0224AF04();
    work = func_ov03_0224BB48(0x700, 32);
    sub_020a9c38(work);
    func_ov03_0224BAD4(&work);
}

/* The SDK's inline functions that initGraph uses, as in the public version's headers */
static inline void GX_SetVisiblePlane(s32 plane)
{
    reg_GX_DISPCNT = (u32)((reg_GX_DISPCNT & ~0x1f00) | (plane << 8));
}

static inline void GXS_SetVisiblePlane(s32 plane)
{
    reg_GXS_DB_DISPCNT = (u32)((reg_GXS_DB_DISPCNT & ~0x1f00) | (plane << 8));
}

static inline void GX_SetVisibleWnd(s32 window)
{
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0xe000) | (window << 13);
}

static inline void GXS_SetVisibleWnd(s32 window)
{
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~0xe000) | (window << 13);
}

static inline void GX_SetMasterBrightness(s32 brightness)
{
    sub_02000df4(&reg_GX_MASTER_BRIGHT, brightness);
}

static inline void GXS_SetMasterBrightness(s32 brightness)
{
    sub_02000df4(&reg_GXS_DB_MASTER_BRIGHT, brightness);
}

static inline void GX_SetOBJVRamModeChar(s32 mode)
{
    reg_GX_DISPCNT = (u32)((reg_GX_DISPCNT & ~0x300010) | mode);
}

static inline void GXS_SetOBJVRamModeChar(s32 mode)
{
    reg_GXS_DB_DISPCNT = (u32)((reg_GXS_DB_DISPCNT & ~0x300010) | mode);
}

static inline void GX_SetBGScrOffset(s32 offset)
{
    reg_GX_DISPCNT = (u32)((reg_GX_DISPCNT & ~0x38000000) | (offset << 27));
}

static inline void GX_SetBGCharOffset(s32 offset)
{
    reg_GX_DISPCNT = (u32)((reg_GX_DISPCNT & ~0x7000000) | (offset << 24));
}

static inline void GX_SetDispSelect(s32 select)
{
    reg_GX_POWCNT = (u16)((reg_GX_POWCNT & ~0x8000) | (select << 15));
}

static inline void GXS_DispOn(void)
{
    reg_GXS_DB_DISPCNT |= 0x10000;
}

/* the same three functions for each background */
#define BG_MOSAIC(name, reg)      \
    static inline void name(BOOL enable) \
    {                             \
        if (enable) {             \
            reg |= 0x40;          \
        } else {                  \
            reg &= ~0x40;         \
        }                         \
    }

#define BG_OFFSET(name, reg)                                         \
    static inline void name(s32 hOffset, s32 vOffset)                \
    {                                                                \
        reg = (u32)((hOffset & 0x1ff) | ((vOffset << 16) & 0x1ff0000)); \
    }

#define BG_CONTROL_01(name, reg)                                                                                    \
    static inline void name(s32 screenSize, s32 colorMode, s32 screenBase, s32 charBase, s32 extPltt)              \
    {                                                                                                               \
        reg = (u16)((reg & 0x43) | (screenSize << 14) | (colorMode << 7) | (screenBase << 8) | (charBase << 2) | (extPltt << 13)); \
    }

#define BG_CONTROL_23(name, reg)                                                                            \
    static inline void name(s32 screenSize, s32 colorMode, s32 screenBase, s32 charBase)                    \
    {                                                                                                       \
        reg = (u16)((reg & 0x43) | (screenSize << 14) | (colorMode << 7) | (screenBase << 8) | (charBase << 2)); \
    }

BG_MOSAIC(G2_BG0Mosaic, reg_G2_BG0CNT)
BG_MOSAIC(G2_BG1Mosaic, reg_G2_BG1CNT)
BG_MOSAIC(G2_BG2Mosaic, reg_G2_BG2CNT)
BG_MOSAIC(G2_BG3Mosaic, reg_G2_BG3CNT)
BG_MOSAIC(G2S_BG0Mosaic, reg_G2S_DB_BG0CNT)
BG_MOSAIC(G2S_BG1Mosaic, reg_G2S_DB_BG1CNT)
BG_MOSAIC(G2S_BG2Mosaic, reg_G2S_DB_BG2CNT)
BG_MOSAIC(G2S_BG3Mosaic, reg_G2S_DB_BG3CNT)
BG_OFFSET(G2_SetBG0Offset, reg_G2_BG0OFS)
BG_OFFSET(G2_SetBG1Offset, reg_G2_BG1OFS)
BG_OFFSET(G2_SetBG2Offset, reg_G2_BG2OFS)
BG_OFFSET(G2_SetBG3Offset, reg_G2_BG3OFS)
BG_OFFSET(G2S_SetBG0Offset, reg_G2S_DB_BG0OFS)
BG_OFFSET(G2S_SetBG1Offset, reg_G2S_DB_BG1OFS)
BG_OFFSET(G2S_SetBG2Offset, reg_G2S_DB_BG2OFS)
BG_OFFSET(G2S_SetBG3Offset, reg_G2S_DB_BG3OFS)
BG_CONTROL_01(G2_SetBG0Control, reg_G2_BG0CNT)
BG_CONTROL_01(G2_SetBG1Control, reg_G2_BG1CNT)
BG_CONTROL_23(G2_SetBG2ControlText, reg_G2_BG2CNT)
BG_CONTROL_23(G2_SetBG3ControlText, reg_G2_BG3CNT)
BG_CONTROL_01(G2S_SetBG0Control, reg_G2S_DB_BG0CNT)
BG_CONTROL_01(G2S_SetBG1Control, reg_G2S_DB_BG1CNT)
BG_CONTROL_23(G2S_SetBG2ControlText, reg_G2S_DB_BG2CNT)
BG_CONTROL_23(G2S_SetBG3ControlText, reg_G2S_DB_BG3CNT)

/* 0x02233B68 initGraph: both screens white, all backgrounds text with 16 colours (public code) */
void func_ov03_02233B68(void)
{
    sub_02000f44(0);
    sub_02001fcc(1);
    sub_02001e60(2);
    sub_02000e3c(1, 0, 0);
    GX_SetVisiblePlane(0);
    GX_SetVisibleWnd(0);
    GX_SetMasterBrightness(0);
    GX_SetOBJVRamModeChar(0x200010);
    G2_BG0Mosaic(FALSE);
    G2_BG1Mosaic(FALSE);
    G2_BG2Mosaic(FALSE);
    G2_BG3Mosaic(FALSE);
    G2_SetBG0Offset(0, 0);
    G2_SetBG1Offset(0, 0);
    G2_SetBG2Offset(0, 0);
    G2_SetBG3Offset(0, 0);
    sub_0200283c(&reg_G2_BLDCNT, 0x3f, 16);
    sub_020016d8(0x80);
    sub_0200165c(0x100);
    sub_02000e20(0);
    GXS_SetVisiblePlane(0);
    GXS_SetVisibleWnd(0);
    GXS_SetMasterBrightness(0);
    GXS_SetOBJVRamModeChar(0x10);
    G2S_BG0Mosaic(FALSE);
    G2S_BG1Mosaic(FALSE);
    G2S_BG2Mosaic(FALSE);
    G2S_BG3Mosaic(FALSE);
    G2S_SetBG0Offset(0, 0);
    G2S_SetBG1Offset(0, 0);
    G2S_SetBG2Offset(0, 0);
    G2S_SetBG3Offset(0, 0);
    sub_0200283c(&reg_G2S_DB_BLDCNT, 0x3f, 16);
    G2_SetBG0Control(0, 0, 12, 0, 0);
    G2_SetBG1Control(0, 0, 13, 2, 0);
    G2_SetBG2ControlText(0, 0, 14, 4);
    G2_SetBG3ControlText(0, 0, 15, 4);
    G2S_SetBG0Control(0, 0, 12, 0, 0);
    G2S_SetBG1Control(0, 0, 13, 0, 0);
    G2S_SetBG2ControlText(0, 0, 14, 0);
    G2S_SetBG3ControlText(0, 0, 15, 0);
    GX_SetBGScrOffset(0);
    GX_SetBGCharOffset(0);
    GX_SetDispSelect(0);
    func_ov03_0224B614();
    func_ov03_0224C5C8();
    func_ov03_0224C828();
    func_ov03_0224A87C();
    sub_02000eb0();
    GXS_DispOn();
    sub_02000f44(1);
}

/* 0x02233B10 procEnd */
void func_ov03_02233B10(void)
{
    sub_02000efc();
    reg_GXS_DB_DISPCNT &= ~0x10000;
    func_ov03_0224C914();
    func_ov03_0224C204();
    func_ov03_0224C2E4();
    func_ov03_02244DB4();
    func_ov03_0224A82C();
    func_ov03_0224C548();
    func_ov03_0224B5C4();
    func_ov03_0224AEF0();
    func_ov03_0224A0E4();
    func_ov03_0224CDEC();
    func_ov03_0224BB94();
    func_ov03_0224C9EC();
}

/* 0x02233B00 DWCi_ChangeScene */
void func_ov03_02233B00(void (*update)(void))
{
    data_02253A5C = update;
}

/* 0x02233AEC DWCi_SetParam_ */
void func_ov03_02233AEC(u32 value0, u32 value1)
{
    data_02253A60.value0 = value0;
    data_02253A60.value1 = value1;
}

/* 0x02233AC4 DWCi_GetParam_ */
void func_ov03_02233AC4(u32 *value0, u32 *value1)
{
    if (value0 != 0) {
        *value0 = data_02253A60.value0;
    }
    if (value1 != 0) {
        *value1 = data_02253A60.value1;
    }
}

/* 0x02233AB0 DWCi_SetParam2_ */
void func_ov03_02233AB0(s32 value2, s32 value3)
{
    data_02253A60.value2 = value2;
    data_02253A60.value3 = value3;
}

/* 0x02233A88 DWCi_GetParam2_ */
void func_ov03_02233A88(s32 *value2, s32 *value3)
{
    if (value2 != 0) {
        *value2 = data_02253A60.value2;
    }
    if (value3 != 0) {
        *value3 = data_02253A60.value3;
    }
}

/* 0x02233A78 DWCi_Language */
u8 func_ov03_02233A78(void)
{
    return data_02253A4C;
}

/* 0x02233A60 DWCi_Entry */
u32 func_ov03_02233A60(void)
{
    return data_02253A58.fields.entry;
}

/* 0x02233A40 DWCi_Flag */
BOOL func_ov03_02233A40(u32 mask)
{
    return (data_02253A58.fields.flags & mask) != 0;
}

/* 0x02233A2C DWCi_EndUtility */
void func_ov03_02233A2C(void)
{
    data_02253A50 = TRUE;
}
