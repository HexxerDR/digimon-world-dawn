/* lib/dwcutil/main.c (ov03, 0x02233A2C): entry and main loop of the Wi-Fi setup screen (main.c of Nintendo's DWC utility). Our own C, but for one function:
 * Public code: pokebw2, lib/dwcutilui/src/main.c for 0x02233B68, with our names and the SDK's inline functions written out.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/dwc.h"
#include "shared/nitro_sdk.h"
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
/* 0x02253A60 */
Ov03SceneValues main_Param; /* what the scenes hand each other */
/* 0x02253A50 */
u8 EndFlag; /* the utility ends after this frame */
/* 0x02253A4C */
u8 main_Language; /* the language */
void (*CurrentScene)(void); /* the scene */
/* 0x02253A58 */
Ov03Param ParamFmt;
/* 0x02253A54 */
void *main_Heap; /* the memory handed over by the game */

/* Library functions in arm9 */
void GXx_SetMasterBrightness_(REGType16v *reg, s32 brightness); /* GXx_SetMasterBrightness_ */
void G2x_SetBlendBrightness_(REGType16v *reg, s32 planes, s32 brightness); /* G2x_SetBlendBrightness_ */

BOOL checkParam(s32 language, s32 param);
void initGame(void);
void initGraph(void);
void procEnd(void);

/* 0x02233FD8 DWC_StartUtility */
s32 DWC_StartUtility(void *work, s32 language, s32 param)
{
    main_Heap = work;
    if (!checkParam(language, param)) {
        return -1;
    }
    EndFlag = FALSE;
    initGame();
    initGraph();
    DWCi_SNDlInit();
    DWCi_ChangeScene(DWCi_SceneInit);
    do {
        DWCi_IPTlRead();
        CurrentScene();
        DWCi_TSKlAct(0);
        DWCi_IPTlCheckFold();
        DWCi_SetLedWireless();
        OS_WaitVBlankIntr();
    } while (!EndFlag);
    procEnd();
    return 0;
}

/* 0x02233F54 checkParam: Japanese only with its flag, the flag only with Japanese */
BOOL checkParam(s32 language, s32 param)
{
    main_Language = language;
    ParamFmt.raw = param;
    if (language < 0 || language > 5) {
        return FALSE;
    }
    if (ParamFmt.fields.entry > 1) {
        return FALSE;
    }
    if (language != 0 && (ParamFmt.fields.flags & 1) != 0) {
        return FALSE;
    }
    if (language == 0 && (ParamFmt.fields.flags & 1) == 0) {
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
void initGame(void)
{
    void *work;

    Ov03DisableIrq();
    GX_DispOff();
    reg_GXS_DB_DISPCNT &= ~0x10000;
    if (!OS_IsTickAvailable()) {
        OS_Terminate();
    }
    if (!OS_IsAlarmAvailable()) {
        OS_Terminate();
    }
    GX_VBlankIntr(0);
    FX_Init();
    FS_Init(-1);
    TP_Init();
    RTC_Init();
    GX_DispOff();
    reg_GXS_DB_DISPCNT &= ~0x10000;
    DWCi_ClearVram();
    DWCi_HEAPlInit(main_Heap);
    DWCi_ITRlIntr();
    DWCi_TSKlInit();
    DWCi_ARClInit();
    DWCi_IPTlInit();
    DWCi_EFFlInit();
    work = DWCi_HEAPlAlloc(0x700, 32);
    DWC_BM_Init(work);
    DWCi_HEAPlFree_(&work);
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
    GXx_SetMasterBrightness_(&reg_GX_MASTER_BRIGHT, brightness);
}

static inline void GXS_SetMasterBrightness(s32 brightness)
{
    GXx_SetMasterBrightness_(&reg_GXS_DB_MASTER_BRIGHT, brightness);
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
void initGraph(void)
{
    GX_VBlankIntr(0);
    GX_SetBankForBG(1);
    GX_SetBankForOBJ(2);
    GX_SetGraphicsMode(1, 0, 0);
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
    G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x3f, 16);
    GX_SetBankForSubBG(0x80);
    GX_SetBankForSubOBJ(0x100);
    GXS_SetGraphicsMode(0);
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
    G2x_SetBlendBrightness_(&reg_G2S_DB_BLDCNT, 0x3f, 16);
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
    DWCi_FNTlInit();
    DWCi_OBJlInit();
    DWCi_OVRlInit();
    DWCi_CELLlInit();
    GX_DispOn();
    GXS_DispOn();
    GX_VBlankIntr(1);
}

/* 0x02233B10 procEnd */
void procEnd(void)
{
    GX_DispOff();
    reg_GXS_DB_DISPCNT &= ~0x10000;
    DWCi_SetLedNormal();
    DWCi_IPTlEnd();
    DWCi_ITRlEnd();
    DWCi_SNDlEnd();
    DWCi_CELLlEnd();
    DWCi_OBJlEnd();
    DWCi_FNTlEnd();
    DWCi_EFFlEnd();
    DWCi_ARClEnd();
    DWCi_TSKlEnd();
    DWCi_HEAPlEnd();
    DWCi_RepairVram();
}

/* 0x02233B00 DWCi_ChangeScene */
void DWCi_ChangeScene(void (*update)(void))
{
    CurrentScene = update;
}

/* 0x02233AEC DWCi_SetParam_ */
void DWCi_SetParam_(u32 value0, u32 value1)
{
    main_Param.value0 = value0;
    main_Param.value1 = value1;
}

/* 0x02233AC4 DWCi_GetParam_ */
void DWCi_GetParam_(u32 *value0, u32 *value1)
{
    if (value0 != 0) {
        *value0 = main_Param.value0;
    }
    if (value1 != 0) {
        *value1 = main_Param.value1;
    }
}

/* 0x02233AB0 DWCi_SetParam2_ */
void DWCi_SetParam2_(s32 value2, s32 value3)
{
    main_Param.value2 = value2;
    main_Param.value3 = value3;
}

/* 0x02233A88 DWCi_GetParam2_ */
void DWCi_GetParam2_(s32 *value2, s32 *value3)
{
    if (value2 != 0) {
        *value2 = main_Param.value2;
    }
    if (value3 != 0) {
        *value3 = main_Param.value3;
    }
}

/* 0x02233A78 DWCi_Language */
u8 DWCi_Language(void)
{
    return main_Language;
}

/* 0x02233A60 DWCi_Entry */
u32 DWCi_Entry(void)
{
    return ParamFmt.fields.entry;
}

/* 0x02233A40 DWCi_Flag */
BOOL DWCi_Flag(u32 mask)
{
    return (ParamFmt.fields.flags & mask) != 0;
}

/* 0x02233A2C DWCi_EndUtility */
void DWCi_EndUtility(void)
{
    EndFlag = TRUE;
}
