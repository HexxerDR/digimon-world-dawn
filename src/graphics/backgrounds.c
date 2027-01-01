/* The affine (rotating) backgrounds of both screens, the table with the files of all 286 backgrounds, and small helpers for playing with a
 * partner. The setters only store the values; a task of each screen writes changed ones to the registers in the vertical blank.
 *
 * arm9 0x0205AD1C-0x0205B398, 29 functions, with the file's data.
 *   .rodata 0x02118320-0x02119158   286 records of three file names, then a u16 list
 *   .data   0x0211FA18-0x02125100   the file names and the table of the records
 *   .bss    0x02170E70-0x02170ED8   the changed flags and the affine parameters of both screens' backgrounds 2 and 3 */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/loading.h"
#include "shared/nitro_sdk.h"
#include "shared/save.h"
#include "shared/save_data.h"
#include "shared/wireless.h"

enum {
    BACKGROUNDS = 286,          /* records of gBackgroundFiles */
    TASK_PRIORITY = 0x125
};

/* the display control register of a screen */
typedef struct {
    u32 mode : 3;
    u32 rest : 29;
} DispCnt;

/* One affine background's parameters. */
typedef struct {
    s16 matrix[4]; /* 0x00: 8.8 */
    s32 centerX;   /* 0x08 */
    s32 centerY;   /* 0x0C */
    s32 x;         /* 0x10 */
    s32 y;         /* 0x14 */
} BgAffine;

typedef struct {
    void (*update)(void);
    u8 pad4[0xc];
    void (*end)(void); /* 0x10 */
} Task;

/* defined at the end of the file: for each background, the files of its palette, characters and screen */
extern char *const *gBackgroundFiles[];

void Background_AffineTaskMain(void);
void Background_AffineTaskSub(void);

/* index 0 = BG2, 1 = BG3. The two flag arrays lie 4 bytes apart (0x02170E70, 0x02170E74): the linker started every
 * variable's section on a word */
static u8 sSubChanged[2] = { 0 };
/* 0x02170E74 */
static u8 sMainChanged[2] = { 0 };
/* 0x02170E78 */
static BgAffine sMainAffine[2] = { 0 };
/* 0x02170EA8 */
static BgAffine sSubAffine[2] = { 0 };

/* 0x0205AD1C clears the parameters and starts the two tasks */
void Background_InitAffine(void)
{
    s32 i;

    ((Task *)Task_Create(Background_AffineTaskMain, TASK_PRIORITY))->end = NULL;
    ((Task *)Task_Create(Background_AffineTaskSub, TASK_PRIORITY))->end = NULL;
    for (i = 0; i < 2; i++) {
        sMainChanged[i] = 0;
        sSubChanged[i] = 0;
        __builtin__clear(&sMainAffine[i], sizeof(BgAffine));
        __builtin__clear(&sSubAffine[i], sizeof(BgAffine));
    }
    Dial_InitAll();
}

/* 0x0205ADF0 the paths of palette, characters and screen of a background, or 0 */
char *const *Background_GetFiles(s32 number)
{
    if (number >= BACKGROUNDS) {
        return 0;
    }
    return gBackgroundFiles[number];
}

/* 0x0205AE10 main screen: background 2 is affine in this mode */
s32 Background_IsAffineMain2(void)
{
    DispCnt control = *(DispCnt *)REG_DISPCNT_ADDR;

    if (control.mode == 2 || control.mode - 4 <= 1) {
        return 1;
    }
    return 0;
}

/* 0x0205AE60 main screen: background 3 is affine in this mode */
s32 Background_IsAffineMain3(void)
{
    DispCnt control;

    control = *(volatile DispCnt *)REG_DISPCNT_ADDR;
    return control.mode - 1 <= 4;
}

/* 0x0205AE98 sub screen: background 2 */
s32 Background_IsAffineSub2(void)
{
    DispCnt control = *(DispCnt *)REG_DB_DISPCNT_ADDR;

    if (control.mode == 2 || control.mode - 4 <= 1) {
        return 1;
    }
    return 0;
}

/* 0x0205AEEC sub screen: background 3 */
s32 Background_IsAffineSub3(void)
{
    DispCnt control;

    control = *(volatile DispCnt *)REG_DB_DISPCNT_ADDR;
    return control.mode - 1 <= 4;
}

/* 0x0205AF28 in the vertical blank: writes changed parameters to the registers */
void Background_ApplyAffineMain(void)
{
    s32 matrix[4];

    if (sMainChanged[0] != 0) {
        sMainChanged[0] = 0;
        matrix[0] = sMainAffine[0].matrix[0] << 4;
        matrix[1] = sMainAffine[0].matrix[1] << 4;
        matrix[2] = sMainAffine[0].matrix[2] << 4;
        matrix[3] = sMainAffine[0].matrix[3] << 4;
        G2x_SetBGyAffine_(REG_BG2PA_ADDR, matrix, sMainAffine[0].centerX, sMainAffine[0].centerY, sMainAffine[0].x,
            sMainAffine[0].y);
    }
    if (sMainChanged[1] != 0) {
        sMainChanged[1] = 0;
        matrix[0] = sMainAffine[1].matrix[0] << 4;
        matrix[1] = sMainAffine[1].matrix[1] << 4;
        matrix[2] = sMainAffine[1].matrix[2] << 4;
        matrix[3] = sMainAffine[1].matrix[3] << 4;
        G2x_SetBGyAffine_(REG_BG3PA_ADDR, matrix, sMainAffine[1].centerX, sMainAffine[1].centerY, sMainAffine[1].x,
            sMainAffine[1].y);
    }
}

/* 0x0205B02C */
void Background_AffineTaskMain(void)
{
    VBlank_Call(Background_ApplyAffineMain);
}

/* 0x0205B040 the same for the sub screen. Error of the original: the parameters of BG2 go to the registers of BG3 as well */
void Background_ApplyAffineSub(void)
{
    s32 matrix[4];

    if (sSubChanged[0] != 0) {
        sSubChanged[0] = 0;
        matrix[0] = sSubAffine[0].matrix[0] << 4;
        matrix[1] = sSubAffine[0].matrix[1] << 4;
        matrix[2] = sSubAffine[0].matrix[2] << 4;
        matrix[3] = sSubAffine[0].matrix[3] << 4;
        G2x_SetBGyAffine_(REG_DB_BG3PA_ADDR, matrix, sSubAffine[0].centerX, sSubAffine[0].centerY, sSubAffine[0].x,
            sSubAffine[0].y);
    }
    if (sSubChanged[1] != 0) {
        sSubChanged[1] = 0;
        matrix[0] = sSubAffine[1].matrix[0] << 4;
        matrix[1] = sSubAffine[1].matrix[1] << 4;
        matrix[2] = sSubAffine[1].matrix[2] << 4;
        matrix[3] = sSubAffine[1].matrix[3] << 4;
        G2x_SetBGyAffine_(REG_DB_BG3PA_ADDR, matrix, sSubAffine[1].centerX, sSubAffine[1].centerY, sSubAffine[1].x,
            sSubAffine[1].y);
    }
}

/* 0x0205B140 */
void Background_AffineTaskSub(void)
{
    VBlank_Call(Background_ApplyAffineSub);
}

/* 0x0205B154 scroll position of the main screen's BG3 */
void Background_SetAffineScrollMain(s32 x, s32 y)
{
    sMainChanged[1] = 1;
    sMainAffine[1].x = -x;
    sMainAffine[1].y = -y;
}

/* 0x0205B180 scroll position of the sub screen's BG3 (not negated in the ROM) */
void Background_SetAffineScrollSub(s32 x, s32 y)
{
    sSubChanged[1] = 1;
    sSubAffine[1].x = x;
    sSubAffine[1].y = y;
}

/* 0x0205B1A4 the point around which the main screen's BG3 turns */
void Background_SetAffineCenterMain(s32 x, s32 y)
{
    sMainChanged[1] = 1;
    sMainAffine[1].centerX = x;
    sMainAffine[1].centerY = y;
}

/* 0x0205B1C8 */
void Background_SetAffineCenterSub(s32 x, s32 y)
{
    sSubChanged[1] = 1;
    sSubAffine[1].centerX = x;
    sSubAffine[1].centerY = y;
}

/* 0x0205B1EC rotates the main screen's BG3 (DWDS rotateMainBg3); 256 = a full turn */
void Background_RotateMain(u8 angle)
{
    sMainChanged[1] = 1;
    sMainAffine[1].matrix[3] = gCosineTable[angle];
    sMainAffine[1].matrix[0] = sMainAffine[1].matrix[3];
    sMainAffine[1].matrix[2] = gSineTable[angle];
    sMainAffine[1].matrix[1] = -gSineTable[angle];
}

/* 0x0205B238 rotates and scales the sub screen's BG3; scale 0x100 = normal size */
void Background_RotateScaleSub(s16 scale, u8 angle)
{
    s16 cosine = gCosineTable[angle];

    sSubChanged[1] = 1;
    sSubAffine[1].matrix[3] = (cosine << 8) / scale;
    sSubAffine[1].matrix[0] = sSubAffine[1].matrix[3];
    sSubAffine[1].matrix[1] = (gSineTable[angle] << 8) / scale;
    sSubAffine[1].matrix[2] = -sSubAffine[1].matrix[1];
}

/* 0x0205B2B8 may this Digimon be traded? REFUSAL_NONE = yes (also for no Digimon), else REFUSAL_..., the reason, for which the trade
 * screen shows dialogs 0x8A to 0x8D */
s32 Trade_GetRefusal(void *digimon)
{
    u32 bits = Digimon_GetStateBits(digimon);

    if (bits != 0) {
        if (bits & DIGIMON_MATCHING_EGG) {
            return REFUSAL_EGG;
        }
        if (bits & DIGIMON_STATE_IN_PARTY) {
            return REFUSAL_IN_PARTY;
        }
        if (bits & DIGIMON_QUEST_CLIENT) {
            return REFUSAL_CLIENT;
        }
        if (bits & DIGIMON_GUEST) {
            return REFUSAL_TRAINING;
        }
        if (bits & DIGIMON_AWAY) {
            return REFUSAL_TRAINING;
        }
    }
    return REFUSAL_NONE;
}

/* The next six do nothing: guess: they are left over from a connection that this version does not have. The names follow the use by the
 * callers. */

/* 0x0205B30C guess. unused: set by the caller, not used here */
void LinkStub_Begin(s32 unused)
{
}

/* 0x0205B310 guess */
s32 LinkStub_IsConnected(void)
{
    return 1;
}

/* 0x0205B318 guess */
s32 LinkStub_IsClosed(void)
{
    return 1;
}

/* 0x0205B320 guess */
s32 LinkStub_GetError(void)
{
    return 0;
}

/* 0x0205B328 guess */
void LinkStub_Cancel(void)
{
}

/* 0x0205B32C guess */
void LinkStub_Close(void)
{
}

/* 0x0205B330 */
u32 LinkPartner_GetPlayerId(void)
{
    WirelessProfile *profile = LinkPartner_GetProfile();

    return profile->playerId;
}

/* 0x0205B340 */
void *LinkPartner_GetName(void)
{
    WirelessProfile *profile = LinkPartner_GetProfile();

    return profile->name;
}

/* 0x0205B350 shows the icon of the connection in the corner of the screen */
void LinkIcon_ShowMain(s32 palette, s32 paletteRow)
{
    LinkIcon_Create(LINK_ICON_SAME, LINK_ICON_BOTTOM_RIGHT, paletteRow + palette * 16);
}

/* 0x0205B368 */
void LinkIcon_ShowSub(s32 palette, s32 paletteRow)
{
    LinkIcon_Create(LINK_ICON_SAME | LINK_ICON_SUB, LINK_ICON_BOTTOM_RIGHT, paletteRow + palette * 16);
}

/* 0x0205B380 */
void LinkIcon_HideMain(void)
{
    LinkIcon_Delete();
}

/* 0x0205B38C */
void LinkIcon_HideSub(void)
{
    LinkIcon_Delete();
}

/* The tables of the backgrounds. In memory the strings and records stand sorted by size; those of equal size keep the order in which
 * they are defined here */

/* 0x0211FA18 */
char gBgPath_dm_w_NCLR[] = "/dat/bg/dm_w.NCLR";
/* 0x0211FA2C */
char gBgPath_dm_w_NCGR[] = "/dat/bg/dm_w.NCGR";
/* 0x0211FA40 */
char gBgPath_w_qa_NSCR[] = "/dat/bg/w_qa.NSCR";
/* 0x0211FA54 */
char gBgPath_dm_w_NCLR_2[] = "/dat/bg/dm_w.NCLR";
/* 0x0211FA68 */
char gBgPath_w_qa_NCGR[] = "/dat/bg/w_qa.NCGR";
/* 0x0211FA7C */
char gBgPath_w_qa_NSCR_2[] = "/dat/bg/w_qa.NSCR";
/* 0x0211FA90 */
char gBgPath_wmap_NCLR[] = "/dat/bg/wmap.NCLR";
/* 0x0211FAA4 */
char gBgPath_wmap_NCGR[] = "/dat/bg/wmap.NCGR";
/* 0x0211FAB8 */
char gBgPath_w_qa_NCGR_2[] = "/dat/bg/w_qa.NCGR";
/* 0x0211FACC */
char gBgPath_wmap_NSCR[] = "/dat/bg/wmap.NSCR";
/* 0x0211FAE0 */
char gBgPath_dm_w_NCGR_2[] = "/dat/bg/dm_w.NCGR";
/* 0x0211FAF4 */
char gBgPath_w_qa_NCLR[] = "/dat/bg/w_qa.NCLR";
/* 0x0211FB08 */
char gBgPath_dm_w_NSCR[] = "/dat/bg/dm_w.NSCR";
/* 0x0211FB1C */
char gBgPath_w_dbg_NCLR[] = "/dat/bg/w_dbg.NCLR";
/* 0x0211FB30 */
char gBgPath_mes_w_NCGR[] = "/dat/bg/mes_w.NCGR";
/* 0x0211FB44 */
char gBgPath_w_dbg_NSCR[] = "/dat/bg/w_dbg.NSCR";
/* 0x0211FB58 */
char gBgPath_mes_w_NSCR[] = "/dat/bg/mes_w.NSCR";
/* 0x0211FB6C */
char gBgPath_mshpd_NCLR[] = "/dat/bg/mshpd.NCLR";
/* 0x0211FB80 */
char gBgPath_mshpd_NCGR[] = "/dat/bg/mshpd.NCGR";
/* 0x0211FB94 */
char gBgPath_mshpd_NSCR[] = "/dat/bg/mshpd.NSCR";
/* 0x0211FBA8 */
char gBgPath_mshpd_NCGR_2[] = "/dat/bg/mshpd.NCGR";
/* 0x0211FBBC */
char gBgPath_mshpd_NSCR_2[] = "/dat/bg/mshpd.NSCR";
/* 0x0211FBD0 */
char gBgPath_white_NCLR[] = "/dat/bg/white.NCLR";
/* 0x0211FBE4 */
char gBgPath_black_NCLR[] = "/dat/bg/black.NCLR";
/* 0x0211FBF8 */
char gBgPath_mes_w_NCLR[] = "/dat/bg/mes_w.NCLR";
/* 0x0211FC0C */
char gBgPath_white_NSCR[] = "/dat/bg/white.NSCR";
/* 0x0211FC20 */
char gBgPath_w_dbg_NCGR[] = "/dat/bg/w_dbg.NCGR";
/* 0x0211FC34 */
char gBgPath_white_NCGR[] = "/dat/bg/white.NCGR";
/* 0x0211FC48 */
char gBgPath_black_NCGR[] = "/dat/bg/black.NCGR";
/* 0x0211FC5C */
char gBgPath_m_win_NSCR[] = "/dat/bg/m_win.NSCR";
/* 0x0211FC70 */
char gBgPath_m_win_NSCR_2[] = "/dat/bg/m_win.NSCR";
/* 0x0211FC84 */
char gBgPath_black_NSCR[] = "/dat/bg/black.NSCR";
/* 0x0211FC98 */
char gBgPath_dm_sky_NSCR[] = "/dat/bg/dm_sky.NSCR";
/* 0x0211FCAC */
char gBgPath_dm_sky_NCGR[] = "/dat/bg/dm_sky.NCGR";
/* 0x0211FCC0 */
char gBgPath_df_w00_NCGR[] = "/dat/bg/df_w00.NCGR";
/* 0x0211FCD4 */
char gBgPath_w_qa00_NCGR[] = "/dat/bg/w_qa00.NCGR";
/* 0x0211FCE8 */
char gBgPath_w_qa01_NCGR[] = "/dat/bg/w_qa01.NCGR";
/* 0x0211FCFC */
char gBgPath_w_qa01_NSCR[] = "/dat/bg/w_qa01.NSCR";
/* 0x0211FD10 */
char gBgPath_w_qa01_NCGR_2[] = "/dat/bg/w_qa01.NCGR";
/* 0x0211FD24 */
char gBgPath_w_qa01_NCLR[] = "/dat/bg/w_qa01.NCLR";
/* 0x0211FD38 */
char gBgPath_w_qa01_NSCR_2[] = "/dat/bg/w_qa01.NSCR";
/* 0x0211FD4C */
char gBgPath_w_qa00_NSCR[] = "/dat/bg/w_qa00.NSCR";
/* 0x0211FD60 */
char gBgPath_m_bg02_NCLR[] = "/dat/bg/m_bg02.NCLR";
/* 0x0211FD74 */
char gBgPath_m_bg02_NCGR[] = "/dat/bg/m_bg02.NCGR";
/* 0x0211FD88 */
char gBgPath_m_bg02_NSCR[] = "/dat/bg/m_bg02.NSCR";
/* 0x0211FD9C */
char gBgPath_m_bg00_NCLR[] = "/dat/bg/m_bg00.NCLR";
/* 0x0211FDB0 */
char gBgPath_m_bg02_NCGR_2[] = "/dat/bg/m_bg02.NCGR";
/* 0x0211FDC4 */
char gBgPath_dm_sky_NCLR[] = "/dat/bg/dm_sky.NCLR";
/* 0x0211FDD8 */
char gBgPath_m_bg00_NSCR[] = "/dat/bg/m_bg00.NSCR";
/* 0x0211FDEC */
char gBgPath_df_win_NCLR[] = "/dat/bg/df_win.NCLR";
/* 0x0211FE00 */
char gBgPath_m_bg05_NCGR[] = "/dat/bg/m_bg05.NCGR";
/* 0x0211FE14 */
char gBgPath_mshp00_NCLR[] = "/dat/bg/mshp00.NCLR";
/* 0x0211FE28 */
char gBgPath_mshp00_NSCR[] = "/dat/bg/mshp00.NSCR";
/* 0x0211FE3C */
char gBgPath_df_win_NSCR[] = "/dat/bg/df_win.NSCR";
/* 0x0211FE50 */
char gBgPath_mshp00_NSCR_2[] = "/dat/bg/mshp00.NSCR";
/* 0x0211FE64 */
char gBgPath_m_bg05_NCGR_2[] = "/dat/bg/m_bg05.NCGR";
/* 0x0211FE78 */
char gBgPath_m_bg05_NSCR[] = "/dat/bg/m_bg05.NSCR";
/* 0x0211FE8C */
char gBgPath_b_dwin_NCLR[] = "/dat/bg/b_dwin.NCLR";
/* 0x0211FEA0 */
char gBgPath_dm_w_m_NSCR[] = "/dat/bg/dm_w_m.NSCR";
/* 0x0211FEB4 */
char gBgPath_m_bg05_NCGR_3[] = "/dat/bg/m_bg05.NCGR";
/* 0x0211FEC8 */
char gBgPath_t_bg01_NCLR[] = "/dat/bg/t_bg01.NCLR";
/* 0x0211FEDC */
char gBgPath_m_bg02_NSCR_2[] = "/dat/bg/m_bg02.NSCR";
/* 0x0211FEF0 */
char gBgPath_m_bg02_NCGR_3[] = "/dat/bg/m_bg02.NCGR";
/* 0x0211FF04 */
char gBgPath_m_bg02_NSCR_3[] = "/dat/bg/m_bg02.NSCR";
/* 0x0211FF18 */
char gBgPath_b_dwin_NCGR[] = "/dat/bg/b_dwin.NCGR";
/* 0x0211FF2C */
char gBgPath_m_bg02_NCLR_2[] = "/dat/bg/m_bg02.NCLR";
/* 0x0211FF40 */
char gBgPath_m_bg02_NCLR_3[] = "/dat/bg/m_bg02.NCLR";
/* 0x0211FF54 */
char gBgPath_m_bg02_NSCR_4[] = "/dat/bg/m_bg02.NSCR";
/* 0x0211FF68 */
char gBgPath_m_bg05_NCGR_4[] = "/dat/bg/m_bg05.NCGR";
/* 0x0211FF7C */
char gBgPath_m_bg02_NCGR_4[] = "/dat/bg/m_bg02.NCGR";
/* 0x0211FF90 */
char gBgPath_m_bg02_NCGR_5[] = "/dat/bg/m_bg02.NCGR";
/* 0x0211FFA4 */
char gBgPath_m_bg00_NCGR[] = "/dat/bg/m_bg00.NCGR";
/* 0x0211FFB8 */
char gBgPath_m_bg04_NCLR[] = "/dat/bg/m_bg04.NCLR";
/* 0x0211FFCC */
char gBgPath_m_bg04_NSCR[] = "/dat/bg/m_bg04.NSCR";
/* 0x0211FFE0 */
char gBgPath_m_bg04_NSCR_2[] = "/dat/bg/m_bg04.NSCR";
/* 0x0211FFF4 */
char gBgPath_mqs_bg_NCGR[] = "/dat/bg/mqs_bg.NCGR";
/* 0x02120008 */
char gBgPath_df_w00_NSCR[] = "/dat/bg/df_w00.NSCR";
/* 0x0212001C */
char gBgPath_m_bg02_NSCR_5[] = "/dat/bg/m_bg02.NSCR";
/* 0x02120030 */
char gBgPath_df_w00_NCLR[] = "/dat/bg/df_w00.NCLR";
/* 0x02120044 */
char gBgPath_mqs_bg_NCLR[] = "/dat/bg/mqs_bg.NCLR";
/* 0x02120058 */
char gBgPath_mqs_bg_NSCR[] = "/dat/bg/mqs_bg.NSCR";
/* 0x0212006C */
char gBgPath_df_w00_NCGR_2[] = "/dat/bg/df_w00.NCGR";
/* 0x02120080 */
char gBgPath_mqs_bg_NSCR_2[] = "/dat/bg/mqs_bg.NSCR";
/* 0x02120094 */
char gBgPath_m_bg05_NCLR[] = "/dat/bg/m_bg05.NCLR";
/* 0x021200A8 */
char gBgPath_m_bg05_NSCR_2[] = "/dat/bg/m_bg05.NSCR";
/* 0x021200BC */
char gBgPath_m_bg03_NCLR[] = "/dat/bg/m_bg03.NCLR";
/* 0x021200D0 */
char gBgPath_m_bg03_NCGR[] = "/dat/bg/m_bg03.NCGR";
/* 0x021200E4 */
char gBgPath_m_bg05_NSCR_3[] = "/dat/bg/m_bg05.NSCR";
/* 0x021200F8 */
char gBgPath_m_bg03_NSCR[] = "/dat/bg/m_bg03.NSCR";
/* 0x0212010C */
char gBgPath_m_bg05_NSCR_4[] = "/dat/bg/m_bg05.NSCR";
/* 0x02120120 */
char gBgPath_df_win_NSCR_2[] = "/dat/bg/df_win.NSCR";
/* 0x02120134 */
char gBgPath_m_bg01_NCLR[] = "/dat/bg/m_bg01.NCLR";
/* 0x02120148 */
char gBgPath_m_bg01_NCGR[] = "/dat/bg/m_bg01.NCGR";
/* 0x0212015C */
char gBgPath_m_bg01_NSCR[] = "/dat/bg/m_bg01.NSCR";
/* 0x02120170 */
char gBgPath_mshp00_NCGR[] = "/dat/bg/mshp00.NCGR";
/* 0x02120184 */
char gBgPath_m_bg04_NCGR[] = "/dat/bg/m_bg04.NCGR";
/* 0x02120198 */
char gBgPath_m_bg01_NSCR_2[] = "/dat/bg/m_bg01.NSCR";
/* 0x021201AC */
char gBgPath_m_snka_NCLR[] = "/dat/bg/m_snka.NCLR";
/* 0x021201C0 */
char gBgPath_m_snka_NSCR[] = "/dat/bg/m_snka.NSCR";
/* 0x021201D4 */
char gBgPath_t_bg01_NCGR[] = "/dat/bg/t_bg01.NCGR";
/* 0x021201E8 */
char gBgPath_w_qa00_NCLR[] = "/dat/bg/w_qa00.NCLR";
/* 0x021201FC */
char gBgPath_m_bg04_NCGR_2[] = "/dat/bg/m_bg04.NCGR";
/* 0x02120210 */
char gBgPath_m_bg04_NSCR_3[] = "/dat/bg/m_bg04.NSCR";
/* 0x02120224 */
char gBgPath_mtm_st_NCLR[] = "/dat/bg/mtm_st.NCLR";
/* 0x02120238 */
char gBgPath_mshp00_NCGR_2[] = "/dat/bg/mshp00.NCGR";
/* 0x0212024C */
char gBgPath_m_bg04_NCGR_3[] = "/dat/bg/m_bg04.NCGR";
/* 0x02120260 */
char gBgPath_t_bg00_NCLR[] = "/dat/bg/t_bg00.NCLR";
/* 0x02120274 */
char gBgPath_t_bg00_NCGR[] = "/dat/bg/t_bg00.NCGR";
/* 0x02120288 */
char gBgPath_df_w00_NSCR_2[] = "/dat/bg/df_w00.NSCR";
/* 0x0212029C */
char gBgPath_df_win_NCGR[] = "/dat/bg/df_win.NCGR";
/* 0x021202B0 */
char gBgPath_t_bg00_NSCR[] = "/dat/bg/t_bg00.NSCR";
/* 0x021202C4 */
char gBgPath_m_snka_NCGR[] = "/dat/bg/m_snka.NCGR";
/* 0x021202D8 */
char gBgPath_m_snka_NSCR_2[] = "/dat/bg/m_snka.NSCR";
/* 0x021202EC */
char gBgPath_b_dwin_NSCR[] = "/dat/bg/b_dwin.NSCR";
/* 0x02120300 */
char gBgPath_m_bg01_NCGR_2[] = "/dat/bg/m_bg01.NCGR";
/* 0x02120314 */
char gBgPath_m_snka_NCGR_2[] = "/dat/bg/m_snka.NCGR";
/* 0x02120328 */
char gBgPath_m_bg01_NCGR_3[] = "/dat/bg/m_bg01.NCGR";
/* 0x0212033C */
char gBgPath_m_bg00_NSCR_2[] = "/dat/bg/m_bg00.NSCR";
/* 0x02120350 */
char gBgPath_t_bg01_NSCR[] = "/dat/bg/t_bg01.NSCR";
/* 0x02120364 */
char gBgPath_m_bg01_NSCR_3[] = "/dat/bg/m_bg01.NSCR";
/* 0x02120378 */
char gBgPath_w_qa_m_NCLR[] = "/dat/bg/w_qa_m.NCLR";
/* 0x0212038C */
char gBgPath_m_bg00_NCGR_2[] = "/dat/bg/m_bg00.NCGR";
/* 0x021203A0 */
char gBgPath_df_win_NCLR_2[] = "/dat/bg/df_win.NCLR";
/* 0x021203B4 */
char gBgPath_rnkup03_NCGR[] = "/dat/bg/rnkup03.NCGR";
/* 0x021203CC */
char gBgPath_rnkup03_NCGR_2[] = "/dat/bg/rnkup03.NCGR";
/* 0x021203E4 */
char gBgPath_rnkup03_NSCR[] = "/dat/bg/rnkup03.NSCR";
/* 0x021203FC */
char gBgPath_rnkup04_NCGR[] = "/dat/bg/rnkup04.NCGR";
/* 0x02120414 */
char gBgPath_rnkup04_NCGR_2[] = "/dat/bg/rnkup04.NCGR";
/* 0x0212042C */
char gBgPath_rnkup04_NSCR[] = "/dat/bg/rnkup04.NSCR";
/* 0x02120444 */
char gBgPath_df_bg01_NCLR[] = "/dat/bg/df_bg01.NCLR";
/* 0x0212045C */
char gBgPath_df_bg00_NCGR[] = "/dat/bg/df_bg00.NCGR";
/* 0x02120474 */
char gBgPath_df_bg00_NCLR[] = "/dat/bg/df_bg00.NCLR";
/* 0x0212048C */
char gBgPath_rnkup00_NCLR[] = "/dat/bg/rnkup00.NCLR";
/* 0x021204A4 */
char gBgPath_mes_hlp_NCLR[] = "/dat/bg/mes_hlp.NCLR";
/* 0x021204BC */
char gBgPath_mes_hlp_NCGR[] = "/dat/bg/mes_hlp.NCGR";
/* 0x021204D4 */
char gBgPath_mes_hlp_NSCR[] = "/dat/bg/mes_hlp.NSCR";
/* 0x021204EC */
char gBgPath_m_win_2_NCLR[] = "/dat/bg/m_win_2.NCLR";
/* 0x02120504 */
char gBgPath_t_kk_rp_NCLR[] = "/dat/bg/t_kk_rp.NCLR";
/* 0x0212051C */
char gBgPath_rnkup04_NSCR_2[] = "/dat/bg/rnkup04.NSCR";
/* 0x02120534 */
char gBgPath_rnkup00_NCGR[] = "/dat/bg/rnkup00.NCGR";
/* 0x0212054C */
char gBgPath_rnkup04_NCLR[] = "/dat/bg/rnkup04.NCLR";
/* 0x02120564 */
char gBgPath_rnkup02_NCGR[] = "/dat/bg/rnkup02.NCGR";
/* 0x0212057C */
char gBgPath_mshpd_m_NCLR[] = "/dat/bg/mshpd_m.NCLR";
/* 0x02120594 */
char gBgPath_rnkup03_NSCR_2[] = "/dat/bg/rnkup03.NSCR";
/* 0x021205AC */
char gBgPath_t_kk_rp_NCGR[] = "/dat/bg/t_kk_rp.NCGR";
/* 0x021205C4 */
char gBgPath_b_win02_NSCR[] = "/dat/bg/b_win02.NSCR";
/* 0x021205DC */
char gBgPath_ec_bg01_NCGR[] = "/dat/bg/ec_bg01.NCGR";
/* 0x021205F4 */
char gBgPath_ec_bg01_NSCR[] = "/dat/bg/ec_bg01.NSCR";
/* 0x0212060C */
char gBgPath_b_win02_NCLR[] = "/dat/bg/b_win02.NCLR";
/* 0x02120624 */
char gBgPath_t_kk_rp_NSCR[] = "/dat/bg/t_kk_rp.NSCR";
/* 0x0212063C */
char gBgPath_rnkup00_NSCR[] = "/dat/bg/rnkup00.NSCR";
/* 0x02120654 */
char gBgPath_m_win02_NCLR[] = "/dat/bg/m_win02.NCLR";
/* 0x0212066C */
char gBgPath_m_win02_NSCR[] = "/dat/bg/m_win02.NSCR";
/* 0x02120684 */
char gBgPath_ec_bg02_NCGR[] = "/dat/bg/ec_bg02.NCGR";
/* 0x0212069C */
char gBgPath_m_win02_NSCR_2[] = "/dat/bg/m_win02.NSCR";
/* 0x021206B4 */
char gBgPath_m_win03_NCLR[] = "/dat/bg/m_win03.NCLR";
/* 0x021206CC */
char gBgPath_ec_bg02_NSCR[] = "/dat/bg/ec_bg02.NSCR";
/* 0x021206E4 */
char gBgPath_ec_bg01_NCLR[] = "/dat/bg/ec_bg01.NCLR";
/* 0x021206FC */
char gBgPath_mdtm_bg_NCLR[] = "/dat/bg/mdtm_bg.NCLR";
/* 0x02120714 */
char gBgPath_mdtm_bg_NCGR[] = "/dat/bg/mdtm_bg.NCGR";
/* 0x0212072C */
char gBgPath_m_win_2_NCGR[] = "/dat/bg/m_win_2.NCGR";
/* 0x02120744 */
char gBgPath_m_win_2_NSCR[] = "/dat/bg/m_win_2.NSCR";
/* 0x0212075C */
char gBgPath_mdtm_bg_NSCR[] = "/dat/bg/mdtm_bg.NSCR";
/* 0x02120774 */
char gBgPath_m_win_2_NSCR_2[] = "/dat/bg/m_win_2.NSCR";
/* 0x0212078C */
char gBgPath_mdtm_bg_NCGR_2[] = "/dat/bg/mdtm_bg.NCGR";
/* 0x021207A4 */
char gBgPath_df_bg01_NCGR[] = "/dat/bg/df_bg01.NCGR";
/* 0x021207BC */
char gBgPath_mdtm_bg_NSCR_2[] = "/dat/bg/mdtm_bg.NSCR";
/* 0x021207D4 */
char gBgPath_rnkup03_NCLR[] = "/dat/bg/rnkup03.NCLR";
/* 0x021207EC */
char gBgPath_fmap_bg_NCLR[] = "/dat/bg/fmap_bg.NCLR";
/* 0x02120804 */
char gBgPath_m_win00_NCLR[] = "/dat/bg/m_win00.NCLR";
/* 0x0212081C */
char gBgPath_m_win00_NCGR[] = "/dat/bg/m_win00.NCGR";
/* 0x02120834 */
char gBgPath_m_win00_NSCR[] = "/dat/bg/m_win00.NSCR";
/* 0x0212084C */
char gBgPath_fmap_bg_NCGR[] = "/dat/bg/fmap_bg.NCGR";
/* 0x02120864 */
char gBgPath_m_win00_NSCR_2[] = "/dat/bg/m_win00.NSCR";
/* 0x0212087C */
char gBgPath_dfke_bg_NCGR[] = "/dat/bg/dfke_bg.NCGR";
/* 0x02120894 */
char gBgPath_fmap_bg_NSCR[] = "/dat/bg/fmap_bg.NSCR";
/* 0x021208AC */
char gBgPath_mtm_top_NCLR[] = "/dat/bg/mtm_top.NCLR";
/* 0x021208C4 */
char gBgPath_mtm_top_NCLR_2[] = "/dat/bg/mtm_top.NCLR";
/* 0x021208DC */
char gBgPath_fmap_bg_NCGR_2[] = "/dat/bg/fmap_bg.NCGR";
/* 0x021208F4 */
char gBgPath_fmap_bg_NSCR_2[] = "/dat/bg/fmap_bg.NSCR";
/* 0x0212090C */
char gBgPath_b_dwaku_NCLR[] = "/dat/bg/b_dwaku.NCLR";
/* 0x02120924 */
char gBgPath_b_dwaku_NSCR[] = "/dat/bg/b_dwaku.NSCR";
/* 0x0212093C */
char gBgPath_b_dwaku_NCLR_2[] = "/dat/bg/b_dwaku.NCLR";
/* 0x02120954 */
char gBgPath_b_win02_NCLR_2[] = "/dat/bg/b_win02.NCLR";
/* 0x0212096C */
char gBgPath_b_win02_NCGR[] = "/dat/bg/b_win02.NCGR";
/* 0x02120984 */
char gBgPath_b_win02_NSCR_2[] = "/dat/bg/b_win02.NSCR";
/* 0x0212099C */
char gBgPath_df_bg00_NSCR[] = "/dat/bg/df_bg00.NSCR";
/* 0x021209B4 */
char gBgPath_m_win03_NSCR[] = "/dat/bg/m_win03.NSCR";
/* 0x021209CC */
char gBgPath_df_bg01_NSCR[] = "/dat/bg/df_bg01.NSCR";
/* 0x021209E4 */
char gBgPath_m_win03_NCGR[] = "/dat/bg/m_win03.NCGR";
/* 0x021209FC */
char gBgPath_m_win03_NSCR_2[] = "/dat/bg/m_win03.NSCR";
/* 0x02120A14 */
char gBgPath_m_win03_NCGR_2[] = "/dat/bg/m_win03.NCGR";
/* 0x02120A2C */
char gBgPath_rnkup00_NCGR_2[] = "/dat/bg/rnkup00.NCGR";
/* 0x02120A44 */
char gBgPath_rnkup00_NSCR_2[] = "/dat/bg/rnkup00.NSCR";
/* 0x02120A5C */
char gBgPath_m_win02_NCGR[] = "/dat/bg/m_win02.NCGR";
/* 0x02120A74 */
char gBgPath_ec_bg02_NCLR[] = "/dat/bg/ec_bg02.NCLR";
/* 0x02120A8C */
char gBgPath_m_win02_NCGR_2[] = "/dat/bg/m_win02.NCGR";
/* 0x02120AA4 */
char gBgPath_rnkup01_NCGR[] = "/dat/bg/rnkup01.NCGR";
/* 0x02120ABC */
char gBgPath_rnkup01_NSCR[] = "/dat/bg/rnkup01.NSCR";
/* 0x02120AD4 */
char gBgPath_df_w00d_NCGR[] = "/dat/bg/df_w00d.NCGR";
/* 0x02120AEC */
char gBgPath_df_w00d_NSCR[] = "/dat/bg/df_w00d.NSCR";
/* 0x02120B04 */
char gBgPath_rnkup01_NCGR_2[] = "/dat/bg/rnkup01.NCGR";
/* 0x02120B1C */
char gBgPath_df_w00d_NCGR_2[] = "/dat/bg/df_w00d.NCGR";
/* 0x02120B34 */
char gBgPath_rnkup02_NCLR[] = "/dat/bg/rnkup02.NCLR";
/* 0x02120B4C */
char gBgPath_b_dwaku_NCGR[] = "/dat/bg/b_dwaku.NCGR";
/* 0x02120B64 */
char gBgPath_rnkup01_NSCR_2[] = "/dat/bg/rnkup01.NSCR";
/* 0x02120B7C */
char gBgPath_df_w00d_NSCR_2[] = "/dat/bg/df_w00d.NSCR";
/* 0x02120B94 */
char gBgPath_rnkup02_NSCR[] = "/dat/bg/rnkup02.NSCR";
/* 0x02120BAC */
char gBgPath_rnkup01_NCLR[] = "/dat/bg/rnkup01.NCLR";
/* 0x02120BC4 */
char gBgPath_rnkup02_NCGR_2[] = "/dat/bg/rnkup02.NCGR";
/* 0x02120BDC */
char gBgPath_b_win02_NCGR_2[] = "/dat/bg/b_win02.NCGR";
/* 0x02120BF4 */
char gBgPath_dfke_bg_NCLR[] = "/dat/bg/dfke_bg.NCLR";
/* 0x02120C0C */
char gBgPath_dfke_bg_NSCR[] = "/dat/bg/dfke_bg.NSCR";
/* 0x02120C24 */
char gBgPath_rnkup02_NSCR_2[] = "/dat/bg/rnkup02.NSCR";
/* 0x02120C3C */
char gBgPath_df_w00d_NCLR[] = "/dat/bg/df_w00d.NCLR";
/* 0x02120C54 */
char gBgPath_sp_nm_00_NSCR[] = "/dat/bg/sp_nm_00.NSCR";
/* 0x02120C6C */
char gBgPath_df_win03_NCGR[] = "/dat/bg/df_win03.NCGR";
/* 0x02120C84 */
char gBgPath_df_win03_NSCR[] = "/dat/bg/df_win03.NSCR";
/* 0x02120C9C */
char gBgPath_t_menubg_NSCR[] = "/dat/bg/t_menubg.NSCR";
/* 0x02120CB4 */
char gBgPath_w_qa01_m_NCLR[] = "/dat/bg/w_qa01_m.NCLR";
/* 0x02120CCC */
char gBgPath_sp_nm_00_NCLR[] = "/dat/bg/sp_nm_00.NCLR";
/* 0x02120CE4 */
char gBgPath_sp_nm_00_NCGR[] = "/dat/bg/sp_nm_00.NCGR";
/* 0x02120CFC */
char gBgPath_t_menubg_NCGR[] = "/dat/bg/t_menubg.NCGR";
/* 0x02120D14 */
char gBgPath_sp_nm_00_NCLR_2[] = "/dat/bg/sp_nm_00.NCLR";
/* 0x02120D2C */
char gBgPath_sp_nm_01_NCGR[] = "/dat/bg/sp_nm_01.NCGR";
/* 0x02120D44 */
char gBgPath_df_win03_NCLR[] = "/dat/bg/df_win03.NCLR";
/* 0x02120D5C */
char gBgPath_sp_nm_01_NSCR[] = "/dat/bg/sp_nm_01.NSCR";
/* 0x02120D74 */
char gBgPath_sp_nm_00_NCLR_3[] = "/dat/bg/sp_nm_00.NCLR";
/* 0x02120D8C */
char gBgPath_sp_nm_02_NCGR[] = "/dat/bg/sp_nm_02.NCGR";
/* 0x02120DA4 */
char gBgPath_m_bg00_1_NCLR[] = "/dat/bg/m_bg00_1.NCLR";
/* 0x02120DBC */
char gBgPath_sp_nm_02_NSCR[] = "/dat/bg/sp_nm_02.NSCR";
/* 0x02120DD4 */
char gBgPath_t_menubg_NSCR_2[] = "/dat/bg/t_menubg.NSCR";
/* 0x02120DEC */
char gBgPath_sp_nm_00_NCLR_4[] = "/dat/bg/sp_nm_00.NCLR";
/* 0x02120E04 */
char gBgPath_sp_nm_03_NCGR[] = "/dat/bg/sp_nm_03.NCGR";
/* 0x02120E1C */
char gBgPath_sp_nm_03_NSCR[] = "/dat/bg/sp_nm_03.NSCR";
/* 0x02120E34 */
char gBgPath_sp_nm_00_NCLR_5[] = "/dat/bg/sp_nm_00.NCLR";
/* 0x02120E4C */
char gBgPath_t_menubg_NCGR_2[] = "/dat/bg/t_menubg.NCGR";
/* 0x02120E64 */
char gBgPath_sp_nm_04_NCGR[] = "/dat/bg/sp_nm_04.NCGR";
/* 0x02120E7C */
char gBgPath_mshp00_1_NCLR[] = "/dat/bg/mshp00_1.NCLR";
/* 0x02120E94 */
char gBgPath_t_menubg_NCLR[] = "/dat/bg/t_menubg.NCLR";
/* 0x02120EAC */
char gBgPath_sp_nm_04_NSCR[] = "/dat/bg/sp_nm_04.NSCR";
/* 0x02120EC4 */
char gBgPath_df_win00_NCLR[] = "/dat/bg/df_win00.NCLR";
/* 0x02120EDC */
char gBgPath_sp_nm_00_NCLR_6[] = "/dat/bg/sp_nm_00.NCLR";
/* 0x02120EF4 */
char gBgPath_sp_nm_05_NCGR[] = "/dat/bg/sp_nm_05.NCGR";
/* 0x02120F0C */
char gBgPath_m_bg02df_NSCR[] = "/dat/bg/m_bg02df.NSCR";
/* 0x02120F24 */
char gBgPath_sp_nm_05_NSCR[] = "/dat/bg/sp_nm_05.NSCR";
/* 0x02120F3C */
char gBgPath_sp_nm_00_NCLR_7[] = "/dat/bg/sp_nm_00.NCLR";
/* 0x02120F54 */
char gBgPath_sp_nm_06_NCGR[] = "/dat/bg/sp_nm_06.NCGR";
/* 0x02120F6C */
char gBgPath_df_w00_m_NCLR[] = "/dat/bg/df_w00_m.NCLR";
/* 0x02120F84 */
char gBgPath_b_hani00_NCLR[] = "/dat/bg/b_hani00.NCLR";
/* 0x02120F9C */
char gBgPath_sp_nm_06_NSCR[] = "/dat/bg/sp_nm_06.NSCR";
/* 0x02120FB4 */
char gBgPath_sp_nm_07_NCGR[] = "/dat/bg/sp_nm_07.NCGR";
/* 0x02120FCC */
char gBgPath_sp_nm_07_NSCR[] = "/dat/bg/sp_nm_07.NSCR";
/* 0x02120FE4 */
char gBgPath_sp_nm_00_NCLR_8[] = "/dat/bg/sp_nm_00.NCLR";
/* 0x02120FFC */
char gBgPath_sp_nm_08_NCGR[] = "/dat/bg/sp_nm_08.NCGR";
/* 0x02121014 */
char gBgPath_m_bg02nw_NCLR[] = "/dat/bg/m_bg02nw.NCLR";
/* 0x0212102C */
char gBgPath_m_bg02nw_NCGR[] = "/dat/bg/m_bg02nw.NCGR";
/* 0x02121044 */
char gBgPath_m_bg02nw_NSCR[] = "/dat/bg/m_bg02nw.NSCR";
/* 0x0212105C */
char gBgPath_sp_nm_08_NSCR[] = "/dat/bg/sp_nm_08.NSCR";
/* 0x02121074 */
char gBgPath_bt_nw_wa_NCLR[] = "/dat/bg/bt_nw_wa.NCLR";
/* 0x0212108C */
char gBgPath_bt_nw_wa_NCGR[] = "/dat/bg/bt_nw_wa.NCGR";
/* 0x021210A4 */
char gBgPath_sp_nm_00_NCLR_9[] = "/dat/bg/sp_nm_00.NCLR";
/* 0x021210BC */
char gBgPath_bt_nw_wa_NSCR[] = "/dat/bg/bt_nw_wa.NSCR";
/* 0x021210D4 */
char gBgPath_sp_nm_09_NCGR[] = "/dat/bg/sp_nm_09.NCGR";
/* 0x021210EC */
char gBgPath_sp_nm_09_NSCR[] = "/dat/bg/sp_nm_09.NSCR";
/* 0x02121104 */
char gBgPath_sp_nm_00_NCLR_10[] = "/dat/bg/sp_nm_00.NCLR";
/* 0x0212111C */
char gBgPath_m_win_00_NCLR[] = "/dat/bg/m_win_00.NCLR";
/* 0x02121134 */
char gBgPath_m_win_00_NCLR_2[] = "/dat/bg/m_win_00.NCLR";
/* 0x0212114C */
char gBgPath_sp_nm_10_NCGR[] = "/dat/bg/sp_nm_10.NCGR";
/* 0x02121164 */
char gBgPath_mu_fl_en_NCGR[] = "/dat/bg/mu_fl_en.NCGR";
/* 0x0212117C */
char gBgPath_m_win_01_NCGR[] = "/dat/bg/m_win_01.NCGR";
/* 0x02121194 */
char gBgPath_mu_fl_en_NSCR[] = "/dat/bg/mu_fl_en.NSCR";
/* 0x021211AC */
char gBgPath_sp_nm_10_NSCR[] = "/dat/bg/sp_nm_10.NSCR";
/* 0x021211C4 */
char gBgPath_sp_nm_00_NCLR_11[] = "/dat/bg/sp_nm_00.NCLR";
/* 0x021211DC */
char gBgPath_m_win_01_NCLR[] = "/dat/bg/m_win_01.NCLR";
/* 0x021211F4 */
char gBgPath_sp_nm_00_NCLR_12[] = "/dat/bg/sp_nm_00.NCLR";
/* 0x0212120C */
char gBgPath_mu_fl_en_NSCR_2[] = "/dat/bg/mu_fl_en.NSCR";
/* 0x02121224 */
char gBgPath_m_win_00_NCLR_3[] = "/dat/bg/m_win_00.NCLR";
/* 0x0212123C */
char gBgPath_sp_nm_11_NCGR[] = "/dat/bg/sp_nm_11.NCGR";
/* 0x02121254 */
char gBgPath_m_win_hc_NCGR[] = "/dat/bg/m_win_hc.NCGR";
/* 0x0212126C */
char gBgPath_sp_nm_11_NSCR[] = "/dat/bg/sp_nm_11.NSCR";
/* 0x02121284 */
char gBgPath_m_win_hc_NSCR[] = "/dat/bg/m_win_hc.NSCR";
/* 0x0212129C */
char gBgPath_m_win03d_NCLR[] = "/dat/bg/m_win03d.NCLR";
/* 0x021212B4 */
char gBgPath_m_win03d_NSCR[] = "/dat/bg/m_win03d.NSCR";
/* 0x021212CC */
char gBgPath_m_win_01_NCLR_2[] = "/dat/bg/m_win_01.NCLR";
/* 0x021212E4 */
char gBgPath_sp_nm_00_NCLR_13[] = "/dat/bg/sp_nm_00.NCLR";
/* 0x021212FC */
char gBgPath_m_win03d_NCGR[] = "/dat/bg/m_win03d.NCGR";
/* 0x02121314 */
char gBgPath_m_win03d_NSCR_2[] = "/dat/bg/m_win03d.NSCR";
/* 0x0212132C */
char gBgPath_m_win_hc_NSCR_2[] = "/dat/bg/m_win_hc.NSCR";
/* 0x02121344 */
char gBgPath_sp_nm_12_NCGR[] = "/dat/bg/sp_nm_12.NCGR";
/* 0x0212135C */
char gBgPath_sp_nm_12_NSCR[] = "/dat/bg/sp_nm_12.NSCR";
/* 0x02121374 */
char gBgPath_sp_nm_00_NCLR_14[] = "/dat/bg/sp_nm_00.NCLR";
/* 0x0212138C */
char gBgPath_sp_nm_13_NCGR[] = "/dat/bg/sp_nm_13.NCGR";
/* 0x021213A4 */
char gBgPath_sp_nm_13_NSCR[] = "/dat/bg/sp_nm_13.NSCR";
/* 0x021213BC */
char gBgPath_t_bg01_m_NSCR[] = "/dat/bg/t_bg01_m.NSCR";
/* 0x021213D4 */
char gBgPath_m_acs_bg_NCLR[] = "/dat/bg/m_acs_bg.NCLR";
/* 0x021213EC */
char gBgPath_m_acs_bg_NCGR[] = "/dat/bg/m_acs_bg.NCGR";
/* 0x02121404 */
char gBgPath_m_acs_bg_NSCR[] = "/dat/bg/m_acs_bg.NSCR";
/* 0x0212141C */
char gBgPath_sp_nm_00_NCLR_15[] = "/dat/bg/sp_nm_00.NCLR";
/* 0x02121434 */
char gBgPath_sp_nm_14_NCGR[] = "/dat/bg/sp_nm_14.NCGR";
/* 0x0212144C */
char gBgPath_m_acs_bg_NSCR_2[] = "/dat/bg/m_acs_bg.NSCR";
/* 0x02121464 */
char gBgPath_ec_bgd01_NCLR[] = "/dat/bg/ec_bgd01.NCLR";
/* 0x0212147C */
char gBgPath_sp_nm_14_NSCR[] = "/dat/bg/sp_nm_14.NSCR";
/* 0x02121494 */
char gBgPath_mqs_bg_m_NCLR[] = "/dat/bg/mqs_bg_m.NCLR";
/* 0x021214AC */
char gBgPath_mqs_bg_m_NCGR[] = "/dat/bg/mqs_bg_m.NCGR";
/* 0x021214C4 */
char gBgPath_ec_bgd01_NCGR[] = "/dat/bg/ec_bgd01.NCGR";
/* 0x021214DC */
char gBgPath_sp_nm_00_NCLR_16[] = "/dat/bg/sp_nm_00.NCLR";
/* 0x021214F4 */
char gBgPath_m_bg05_m_NCLR[] = "/dat/bg/m_bg05_m.NCLR";
/* 0x0212150C */
char gBgPath_sp_nm_15_NCGR[] = "/dat/bg/sp_nm_15.NCGR";
/* 0x02121524 */
char gBgPath_m_bg05_1_NCLR[] = "/dat/bg/m_bg05_1.NCLR";
/* 0x0212153C */
char gBgPath_sp_nm_15_NSCR[] = "/dat/bg/sp_nm_15.NSCR";
/* 0x02121554 */
char gBgPath_ec_bgd01_NSCR[] = "/dat/bg/ec_bgd01.NSCR";
/* 0x0212156C */
char gBgPath_m_bg02df_NCGR[] = "/dat/bg/m_bg02df.NCGR";
/* 0x02121584 */
char gBgPath_m_kaiten_NCLR[] = "/dat/bg/m_kaiten.NCLR";
/* 0x0212159C */
char gBgPath_m_kaiten_NCGR[] = "/dat/bg/m_kaiten.NCGR";
/* 0x021215B4 */
char gBgPath_m_kaiten_NSCR[] = "/dat/bg/m_kaiten.NSCR";
/* 0x021215CC */
char gBgPath_m_kaiten_NCGR_2[] = "/dat/bg/m_kaiten.NCGR";
/* 0x021215E4 */
char gBgPath_m_kaiten_NSCR_2[] = "/dat/bg/m_kaiten.NSCR";
/* 0x021215FC */
char gBgPath_mt_mchbg_NCLR[] = "/dat/bg/mt_mchbg.NCLR";
/* 0x02121614 */
char gBgPath_mt_mchbg_NCGR[] = "/dat/bg/mt_mchbg.NCGR";
/* 0x0212162C */
char gBgPath_mt_mchbg_NSCR[] = "/dat/bg/mt_mchbg.NSCR";
/* 0x02121644 */
char gBgPath_m_bg02df_NCLR[] = "/dat/bg/m_bg02df.NCLR";
/* 0x0212165C */
char gBgPath_m_snka_m_NCLR[] = "/dat/bg/m_snka_m.NCLR";
/* 0x02121674 */
char gBgPath_mt_mchbg_NCGR_2[] = "/dat/bg/mt_mchbg.NCGR";
/* 0x0212168C */
char gBgPath_mt_mchbg_NSCR_2[] = "/dat/bg/mt_mchbg.NSCR";
/* 0x021216A4 */
char gBgPath_mtm_st00_NCGR[] = "/dat/bg/mtm_st00.NCGR";
/* 0x021216BC */
char gBgPath_mtm_st00_NSCR[] = "/dat/bg/mtm_st00.NSCR";
/* 0x021216D4 */
char gBgPath_mtm_st_m_NCLR[] = "/dat/bg/mtm_st_m.NCLR";
/* 0x021216EC */
char gBgPath_mtm_st00_NCGR_2[] = "/dat/bg/mtm_st00.NCGR";
/* 0x02121704 */
char gBgPath_mtm_st00_NSCR_2[] = "/dat/bg/mtm_st00.NSCR";
/* 0x0212171C */
char gBgPath_mtmd_jou_NCLR[] = "/dat/bg/mtmd_jou.NCLR";
/* 0x02121734 */
char gBgPath_t_bg00_m_NCLR[] = "/dat/bg/t_bg00_m.NCLR";
/* 0x0212174C */
char gBgPath_mtmd_jou_NCLR_2[] = "/dat/bg/mtmd_jou.NCLR";
/* 0x02121764 */
char gBgPath_t_bg00_m_NCGR[] = "/dat/bg/t_bg00_m.NCGR";
/* 0x0212177C */
char gBgPath_t_bg00_m_NSCR[] = "/dat/bg/t_bg00_m.NSCR";
/* 0x02121794 */
char gBgPath_df_win02_NCLR[] = "/dat/bg/df_win02.NCLR";
/* 0x021217AC */
char gBgPath_mfm_bg00_NCGR[] = "/dat/bg/mfm_bg00.NCGR";
/* 0x021217C4 */
char gBgPath_b_hani00_NSCR[] = "/dat/bg/b_hani00.NSCR";
/* 0x021217DC */
char gBgPath_mfm_bg00_NSCR[] = "/dat/bg/mfm_bg00.NSCR";
/* 0x021217F4 */
char gBgPath_b_hani01_NCGR[] = "/dat/bg/b_hani01.NCGR";
/* 0x0212180C */
char gBgPath_b_hani01_NSCR[] = "/dat/bg/b_hani01.NSCR";
/* 0x02121824 */
char gBgPath_df_win_m_NCLR[] = "/dat/bg/df_win_m.NCLR";
/* 0x0212183C */
char gBgPath_df_win_m_NCGR[] = "/dat/bg/df_win_m.NCGR";
/* 0x02121854 */
char gBgPath_b_win02a_NCGR[] = "/dat/bg/b_win02a.NCGR";
/* 0x0212186C */
char gBgPath_b_win02a_NSCR[] = "/dat/bg/b_win02a.NSCR";
/* 0x02121884 */
char gBgPath_b_win02a_NCGR_2[] = "/dat/bg/b_win02a.NCGR";
/* 0x0212189C */
char gBgPath_b_win02a_NSCR_2[] = "/dat/bg/b_win02a.NSCR";
/* 0x021218B4 */
char gBgPath_df_win_s_NCGR[] = "/dat/bg/df_win_s.NCGR";
/* 0x021218CC */
char gBgPath_df_win_s_NSCR[] = "/dat/bg/df_win_s.NSCR";
/* 0x021218E4 */
char gBgPath_m_win03d_NCGR_2[] = "/dat/bg/m_win03d.NCGR";
/* 0x021218FC */
char gBgPath_bt_enc_a_NCLR[] = "/dat/bg/bt_enc_a.NCLR";
/* 0x02121914 */
char gBgPath_bt_enc_a_NCGR[] = "/dat/bg/bt_enc_a.NCGR";
/* 0x0212192C */
char gBgPath_bt_enc_a_NSCR[] = "/dat/bg/bt_enc_a.NSCR";
/* 0x02121944 */
char gBgPath_bt_wrn_a_NCLR[] = "/dat/bg/bt_wrn_a.NCLR";
/* 0x0212195C */
char gBgPath_bt_wrn_a_NCGR[] = "/dat/bg/bt_wrn_a.NCGR";
/* 0x02121974 */
char gBgPath_bt_wrn_a_NSCR[] = "/dat/bg/bt_wrn_a.NSCR";
/* 0x0212198C */
char gBgPath_t_bg01_m_NCLR[] = "/dat/bg/t_bg01_m.NCLR";
/* 0x021219A4 */
char gBgPath_t_bg01_m_NCGR[] = "/dat/bg/t_bg01_m.NCGR";
/* 0x021219BC */
char gBgPath_m_win_01_NCLR_3[] = "/dat/bg/m_win_01.NCLR";
/* 0x021219D4 */
char gBgPath_b_hani00_NCGR[] = "/dat/bg/b_hani00.NCGR";
/* 0x021219EC */
char gBgPath_df_win00_NCLR_2[] = "/dat/bg/df_win00.NCLR";
/* 0x02121A04 */
char gBgPath_df_win00_NCGR[] = "/dat/bg/df_win00.NCGR";
/* 0x02121A1C */
char gBgPath_df_win00_NSCR[] = "/dat/bg/df_win00.NSCR";
/* 0x02121A34 */
char gBgPath_df_win00_NCGR_2[] = "/dat/bg/df_win00.NCGR";
/* 0x02121A4C */
char gBgPath_df_win00_NSCR_2[] = "/dat/bg/df_win00.NSCR";
/* 0x02121A64 */
char gBgPath_df_win02_NCLR_2[] = "/dat/bg/df_win02.NCLR";
/* 0x02121A7C */
char gBgPath_df_win02_NCGR[] = "/dat/bg/df_win02.NCGR";
/* 0x02121A94 */
char gBgPath_df_win02_NSCR[] = "/dat/bg/df_win02.NSCR";
/* 0x02121AAC */
char gBgPath_m_win_00_NCGR[] = "/dat/bg/m_win_00.NCGR";
/* 0x02121AC4 */
char gBgPath_df_win02d_NSCR[] = "/dat/bg/df_win02d.NSCR";
/* 0x02121ADC */
char gBgPath_df_win02d_NCGR[] = "/dat/bg/df_win02d.NCGR";
/* 0x02121AF4 */
char gBgPath_df_win02d_NSCR_2[] = "/dat/bg/df_win02d.NSCR";
/* 0x02121B0C */
char gBgPath_rnkup04_m_NCLR[] = "/dat/bg/rnkup04_m.NCLR";
/* 0x02121B24 */
char gBgPath_fmap_bg00_NCLR[] = "/dat/bg/fmap_bg00.NCLR";
/* 0x02121B3C */
char gBgPath_fmap_bg00_NCGR[] = "/dat/bg/fmap_bg00.NCGR";
/* 0x02121B54 */
char gBgPath_fmap_bg00_NSCR[] = "/dat/bg/fmap_bg00.NSCR";
/* 0x02121B6C */
char gBgPath_rnkup03_m_NCLR[] = "/dat/bg/rnkup03_m.NCLR";
/* 0x02121B84 */
char gBgPath_mshp00d_0_NCLR[] = "/dat/bg/mshp00d_0.NCLR";
/* 0x02121B9C */
char gBgPath_df_win02d_NCGR_2[] = "/dat/bg/df_win02d.NCGR";
/* 0x02121BB4 */
char gBgPath_df_win02d_NCLR[] = "/dat/bg/df_win02d.NCLR";
/* 0x02121BCC */
char gBgPath_mshp00d_0_NSCR[] = "/dat/bg/mshp00d_0.NSCR";
/* 0x02121BE4 */
char gBgPath_t_kk02end_NCLR[] = "/dat/bg/t_kk02end.NCLR";
/* 0x02121BFC */
char gBgPath_mshp00d_1_NCLR[] = "/dat/bg/mshp00d_1.NCLR";
/* 0x02121C14 */
char gBgPath_mshp00d_1_NCGR[] = "/dat/bg/mshp00d_1.NCGR";
/* 0x02121C2C */
char gBgPath_mshp00d_1_NSCR[] = "/dat/bg/mshp00d_1.NSCR";
/* 0x02121C44 */
char gBgPath_mshp01d_0_NCLR[] = "/dat/bg/mshp01d_0.NCLR";
/* 0x02121C5C */
char gBgPath_mshp01d_0_NCGR[] = "/dat/bg/mshp01d_0.NCGR";
/* 0x02121C74 */
char gBgPath_mshp01d_0_NSCR[] = "/dat/bg/mshp01d_0.NSCR";
/* 0x02121C8C */
char gBgPath_mshp01d_0_NCGR_2[] = "/dat/bg/mshp01d_0.NCGR";
/* 0x02121CA4 */
char gBgPath_mshp01d_0_NSCR_2[] = "/dat/bg/mshp01d_0.NSCR";
/* 0x02121CBC */
char gBgPath_t_kk02end_NCGR[] = "/dat/bg/t_kk02end.NCGR";
/* 0x02121CD4 */
char gBgPath_t_kk02end_NSCR[] = "/dat/bg/t_kk02end.NSCR";
/* 0x02121CEC */
char gBgPath_m_bg02_01_NCLR[] = "/dat/bg/m_bg02_01.NCLR";
/* 0x02121D04 */
char gBgPath_ec_bg01_m_NCLR[] = "/dat/bg/ec_bg01_m.NCLR";
/* 0x02121D1C */
char gBgPath_m_bg02_01_NCLR_2[] = "/dat/bg/m_bg02_01.NCLR";
/* 0x02121D34 */
char gBgPath_ec_bg01_m_NCGR[] = "/dat/bg/ec_bg01_m.NCGR";
/* 0x02121D4C */
char gBgPath_ec_bg01_m_NSCR[] = "/dat/bg/ec_bg01_m.NSCR";
/* 0x02121D64 */
char gBgPath_m_win03_m_NCLR[] = "/dat/bg/m_win03_m.NCLR";
/* 0x02121D7C */
char gBgPath_m_bg04_01_NCLR[] = "/dat/bg/m_bg04_01.NCLR";
/* 0x02121D94 */
char gBgPath_ec_bg02_m_NCLR[] = "/dat/bg/ec_bg02_m.NCLR";
/* 0x02121DAC */
char gBgPath_m_bg04_02_NCLR[] = "/dat/bg/m_bg04_02.NCLR";
/* 0x02121DC4 */
char gBgPath_ec_bg02_m_NCGR[] = "/dat/bg/ec_bg02_m.NCGR";
/* 0x02121DDC */
char gBgPath_m_labo_bg_NCLR[] = "/dat/bg/m_labo_bg.NCLR";
/* 0x02121DF4 */
char gBgPath_m_labo_bg_NCGR[] = "/dat/bg/m_labo_bg.NCGR";
/* 0x02121E0C */
char gBgPath_m_labo_bg_NSCR[] = "/dat/bg/m_labo_bg.NSCR";
/* 0x02121E24 */
char gBgPath_ec_bg02_m_NSCR[] = "/dat/bg/ec_bg02_m.NSCR";
/* 0x02121E3C */
char gBgPath_m_labo_bg_NSCR_2[] = "/dat/bg/m_labo_bg.NSCR";
/* 0x02121E54 */
char gBgPath_m_labo_bg_NCLR_2[] = "/dat/bg/m_labo_bg.NCLR";
/* 0x02121E6C */
char gBgPath_m_farm_bg_NCGR[] = "/dat/bg/m_farm_bg.NCGR";
/* 0x02121E84 */
char gBgPath_m_farm_bg_NSCR[] = "/dat/bg/m_farm_bg.NSCR";
/* 0x02121E9C */
char gBgPath_m_farm_bg_NSCR_2[] = "/dat/bg/m_farm_bg.NSCR";
/* 0x02121EB4 */
char gBgPath_m_bg05_1m_NCLR[] = "/dat/bg/m_bg05_1m.NCLR";
/* 0x02121ECC */
char gBgPath_m_win_2_m_NCLR[] = "/dat/bg/m_win_2_m.NCLR";
/* 0x02121EE4 */
char gBgPath_m_win_2_m_NCGR[] = "/dat/bg/m_win_2_m.NCGR";
/* 0x02121EFC */
char gBgPath_mdtm_bg_m_NCLR[] = "/dat/bg/mdtm_bg_m.NCLR";
/* 0x02121F14 */
char gBgPath_mshp00d_0_NCGR[] = "/dat/bg/mshp00d_0.NCGR";
/* 0x02121F2C */
char gBgPath_mdtm_bg01_NCLR[] = "/dat/bg/mdtm_bg01.NCLR";
/* 0x02121F44 */
char gBgPath_mdtm_bg01_NCGR[] = "/dat/bg/mdtm_bg01.NCGR";
/* 0x02121F5C */
char gBgPath_mdtm_bg01_NSCR[] = "/dat/bg/mdtm_bg01.NSCR";
/* 0x02121F74 */
char gBgPath_mkakei_bg_NCLR[] = "/dat/bg/mkakei_bg.NCLR";
/* 0x02121F8C */
char gBgPath_mkakei_bg_NCGR[] = "/dat/bg/mkakei_bg.NCGR";
/* 0x02121FA4 */
char gBgPath_mkakei_bg_NSCR[] = "/dat/bg/mkakei_bg.NSCR";
/* 0x02121FBC */
char gBgPath_m_bg01_01_NCLR[] = "/dat/bg/m_bg01_01.NCLR";
/* 0x02121FD4 */
char gBgPath_m_bg01_02_NCLR[] = "/dat/bg/m_bg01_02.NCLR";
/* 0x02121FEC */
char gBgPath_m_win00_m_NCLR[] = "/dat/bg/m_win00_m.NCLR";
/* 0x02122004 */
char gBgPath_m_win00_m_NCGR[] = "/dat/bg/m_win00_m.NCGR";
/* 0x0212201C */
char gBgPath_t_copyrbg_NCLR[] = "/dat/bg/t_copyrbg.NCLR";
/* 0x02122034 */
char gBgPath_t_copyrbg_NCGR[] = "/dat/bg/t_copyrbg.NCGR";
/* 0x0212204C */
char gBgPath_t_copyrbg_NSCR[] = "/dat/bg/t_copyrbg.NSCR";
/* 0x02122064 */
char gBgPath_mtm_st00d_NCGR[] = "/dat/bg/mtm_st00d.NCGR";
/* 0x0212207C */
char gBgPath_mtm_st00d_NSCR[] = "/dat/bg/mtm_st00d.NSCR";
/* 0x02122094 */
char gBgPath_mtm_top_m_NCLR[] = "/dat/bg/mtm_top_m.NCLR";
/* 0x021220AC */
char gBgPath_mtm_st00d_NCGR_2[] = "/dat/bg/mtm_st00d.NCGR";
/* 0x021220C4 */
char gBgPath_mtm_st00d_NSCR_2[] = "/dat/bg/mtm_st00d.NSCR";
/* 0x021220DC */
char gBgPath_mtm_top_m_NCLR_2[] = "/dat/bg/mtm_top_m.NCLR";
/* 0x021220F4 */
char gBgPath_fmap_bg_m_NCLR[] = "/dat/bg/fmap_bg_m.NCLR";
/* 0x0212210C */
char gBgPath_mtm_jou00_NCGR[] = "/dat/bg/mtm_jou00.NCGR";
/* 0x02122124 */
char gBgPath_mtm_jou00_NCGR_2[] = "/dat/bg/mtm_jou00.NCGR";
/* 0x0212213C */
char gBgPath_bt_me_bak_NCGR[] = "/dat/bg/bt_me_bak.NCGR";
/* 0x02122154 */
char gBgPath_b_win02_m_NCLR[] = "/dat/bg/b_win02_m.NCLR";
/* 0x0212216C */
char gBgPath_b_win02_m_NCLR_2[] = "/dat/bg/b_win02_m.NCLR";
/* 0x02122184 */
char gBgPath_bt_scanbg_NCLR[] = "/dat/bg/bt_scanbg.NCLR";
/* 0x0212219C */
char gBgPath_bt_scanbg_NCGR[] = "/dat/bg/bt_scanbg.NCGR";
/* 0x021221B4 */
char gBgPath_bt_scanbg_NSCR[] = "/dat/bg/bt_scanbg.NSCR";
/* 0x021221CC */
char gBgPath_bt_scanbg_NCGR_2[] = "/dat/bg/bt_scanbg.NCGR";
/* 0x021221E4 */
char gBgPath_bt_scanbg_NSCR_2[] = "/dat/bg/bt_scanbg.NSCR";
/* 0x021221FC */
char gBgPath_bt_me_bak_NCLR[] = "/dat/bg/bt_me_bak.NCLR";
/* 0x02122214 */
char gBgPath_bt_me_bak_NSCR[] = "/dat/bg/bt_me_bak.NSCR";
/* 0x0212222C */
char gBgPath_rnkup00_m_NCLR[] = "/dat/bg/rnkup00_m.NCLR";
/* 0x02122244 */
char gBgPath_bt_me_bak_NCGR_2[] = "/dat/bg/bt_me_bak.NCGR";
/* 0x0212225C */
char gBgPath_bt_me_bak_NSCR_2[] = "/dat/bg/bt_me_bak.NSCR";
/* 0x02122274 */
char gBgPath_bt_hlp_pn_NCLR[] = "/dat/bg/bt_hlp_pn.NCLR";
/* 0x0212228C */
char gBgPath_bt_hlp_pn_NCGR[] = "/dat/bg/bt_hlp_pn.NCGR";
/* 0x021222A4 */
char gBgPath_bt_hlp_pn_NSCR[] = "/dat/bg/bt_hlp_pn.NSCR";
/* 0x021222BC */
char gBgPath_bt_hlp_pn_NCGR_2[] = "/dat/bg/bt_hlp_pn.NCGR";
/* 0x021222D4 */
char gBgPath_bt_hlp_pn_NSCR_2[] = "/dat/bg/bt_hlp_pn.NSCR";
/* 0x021222EC */
char gBgPath_bt_ndm_pn_NCLR[] = "/dat/bg/bt_ndm_pn.NCLR";
/* 0x02122304 */
char gBgPath_bt_ndm_pn_NCGR[] = "/dat/bg/bt_ndm_pn.NCGR";
/* 0x0212231C */
char gBgPath_bt_ndm_pn_NSCR[] = "/dat/bg/bt_ndm_pn.NSCR";
/* 0x02122334 */
char gBgPath_bt_ndm_pn_NSCR_2[] = "/dat/bg/bt_ndm_pn.NSCR";
/* 0x0212234C */
char gBgPath_rnkup01_m_NCLR[] = "/dat/bg/rnkup01_m.NCLR";
/* 0x02122364 */
char gBgPath_df_w00d_m_NCLR[] = "/dat/bg/df_w00d_m.NCLR";
/* 0x0212237C */
char gBgPath_df_win00d_NCLR[] = "/dat/bg/df_win00d.NCLR";
/* 0x02122394 */
char gBgPath_df_win00d_NCGR[] = "/dat/bg/df_win00d.NCGR";
/* 0x021223AC */
char gBgPath_rnkup02_m_NCLR[] = "/dat/bg/rnkup02_m.NCLR";
/* 0x021223C4 */
char gBgPath_df_win00d_NSCR[] = "/dat/bg/df_win00d.NSCR";
/* 0x021223DC */
char gBgPath_bt_ndm_pn_NCGR_2[] = "/dat/bg/bt_ndm_pn.NCGR";
/* 0x021223F4 */
char gBgPath_df_win01d_NCLR[] = "/dat/bg/df_win01d.NCLR";
/* 0x0212240C */
char gBgPath_df_win01d_NCGR[] = "/dat/bg/df_win01d.NCGR";
/* 0x02122424 */
char gBgPath_df_win01d_NSCR[] = "/dat/bg/df_win01d.NSCR";
/* 0x0212243C */
char gBgPath_df_win00_1_NSCR[] = "/dat/bg/df_win00_1.NSCR";
/* 0x02122454 */
char gBgPath_df_win00_1_NCGR[] = "/dat/bg/df_win00_1.NCGR";
/* 0x0212246C */
char gBgPath_df_win00_1_NSCR_2[] = "/dat/bg/df_win00_1.NSCR";
/* 0x02122484 */
char gBgPath_df_win00_2_NSCR[] = "/dat/bg/df_win00_2.NSCR";
/* 0x0212249C */
char gBgPath_op_us_dt00_NCLR[] = "/dat/bg/op_us_dt00.NCLR";
/* 0x021224B4 */
char gBgPath_op_us_dt00_NCGR[] = "/dat/bg/op_us_dt00.NCGR";
/* 0x021224CC */
char gBgPath_t_menubg01_NCLR[] = "/dat/bg/t_menubg01.NCLR";
/* 0x021224E4 */
char gBgPath_op_us_dt00_NSCR[] = "/dat/bg/op_us_dt00.NSCR";
/* 0x021224FC */
char gBgPath_t_menubg01_NCGR[] = "/dat/bg/t_menubg01.NCGR";
/* 0x02122514 */
char gBgPath_op_us_dt01_NCLR[] = "/dat/bg/op_us_dt01.NCLR";
/* 0x0212252C */
char gBgPath_op_us_dt01_NCGR[] = "/dat/bg/op_us_dt01.NCGR";
/* 0x02122544 */
char gBgPath_t_menubg01_NSCR[] = "/dat/bg/t_menubg01.NSCR";
/* 0x0212255C */
char gBgPath_op_us_dt01_NSCR[] = "/dat/bg/op_us_dt01.NSCR";
/* 0x02122574 */
char gBgPath_mname_bg00_NCLR[] = "/dat/bg/mname_bg00.NCLR";
/* 0x0212258C */
char gBgPath_mname_bg00_NCGR[] = "/dat/bg/mname_bg00.NCGR";
/* 0x021225A4 */
char gBgPath_mname_bg00_NSCR[] = "/dat/bg/mname_bg00.NSCR";
/* 0x021225BC */
char gBgPath_t_menubg01_NCGR_2[] = "/dat/bg/t_menubg01.NCGR";
/* 0x021225D4 */
char gBgPath_mname_bg00_NCGR_2[] = "/dat/bg/mname_bg00.NCGR";
/* 0x021225EC */
char gBgPath_mname_bg00_NSCR_2[] = "/dat/bg/mname_bg00.NSCR";
/* 0x02122604 */
char gBgPath_t_menubg01_NSCR_2[] = "/dat/bg/t_menubg01.NSCR";
/* 0x0212261C */
char gBgPath_df_win00_2_NCGR[] = "/dat/bg/df_win00_2.NCGR";
/* 0x02122634 */
char gBgPath_df_win00_2_NCLR[] = "/dat/bg/df_win00_2.NCLR";
/* 0x0212264C */
char gBgPath_df_win00_m_NCLR[] = "/dat/bg/df_win00_m.NCLR";
/* 0x02122664 */
char gBgPath_df_win00_1_NCGR_2[] = "/dat/bg/df_win00_1.NCGR";
/* 0x0212267C */
char gBgPath_mtsin_bg00_NCLR[] = "/dat/bg/mtsin_bg00.NCLR";
/* 0x02122694 */
char gBgPath_mtsin_bg00_NCGR[] = "/dat/bg/mtsin_bg00.NCGR";
/* 0x021226AC */
char gBgPath_mtsin_bg00_NSCR[] = "/dat/bg/mtsin_bg00.NSCR";
/* 0x021226C4 */
char gBgPath_t_kk00logo_NCLR[] = "/dat/bg/t_kk00logo.NCLR";
/* 0x021226DC */
char gBgPath_mtsin_bg00_NCGR_2[] = "/dat/bg/mtsin_bg00.NCGR";
/* 0x021226F4 */
char gBgPath_mtsin_bg00_NSCR_2[] = "/dat/bg/mtsin_bg00.NSCR";
/* 0x0212270C */
char gBgPath_mtsin_bg02_NCLR[] = "/dat/bg/mtsin_bg02.NCLR";
/* 0x02122724 */
char gBgPath_t_kk00logo_NCGR[] = "/dat/bg/t_kk00logo.NCGR";
/* 0x0212273C */
char gBgPath_mtsin_bg02_NCGR[] = "/dat/bg/mtsin_bg02.NCGR";
/* 0x02122754 */
char gBgPath_mtsin_bg02_NSCR[] = "/dat/bg/mtsin_bg02.NSCR";
/* 0x0212276C */
char gBgPath_md_flame00_NCLR[] = "/dat/bg/md_flame00.NCLR";
/* 0x02122784 */
char gBgPath_md_flame00_NCGR[] = "/dat/bg/md_flame00.NCGR";
/* 0x0212279C */
char gBgPath_md_flame00_NSCR[] = "/dat/bg/md_flame00.NSCR";
/* 0x021227B4 */
char gBgPath_md_flame00_NCLR_2[] = "/dat/bg/md_flame00.NCLR";
/* 0x021227CC */
char gBgPath_md_flame01_NCLR[] = "/dat/bg/md_flame01.NCLR";
/* 0x021227E4 */
char gBgPath_md_flame_n_NCGR[] = "/dat/bg/md_flame_n.NCGR";
/* 0x021227FC */
char gBgPath_md_flame00_NCGR_2[] = "/dat/bg/md_flame00.NCGR";
/* 0x02122814 */
char gBgPath_md_flame00_NSCR_2[] = "/dat/bg/md_flame00.NSCR";
/* 0x0212282C */
char gBgPath_md_flame_n_NSCR[] = "/dat/bg/md_flame_n.NSCR";
/* 0x02122844 */
char gBgPath_t_kk00logo_NSCR[] = "/dat/bg/t_kk00logo.NSCR";
/* 0x0212285C */
char gBgPath_t_menubg_m_NCLR[] = "/dat/bg/t_menubg_m.NCLR";
/* 0x02122874 */
char gBgPath_md_flame00_NCLR_3[] = "/dat/bg/md_flame00.NCLR";
/* 0x0212288C */
char gBgPath_md_flame00_NCGR_3[] = "/dat/bg/md_flame00.NCGR";
/* 0x021228A4 */
char gBgPath_md_flame00_NSCR_3[] = "/dat/bg/md_flame00.NSCR";
/* 0x021228BC */
char gBgPath_md_flame01_NCLR_2[] = "/dat/bg/md_flame01.NCLR";
/* 0x021228D4 */
char gBgPath_md_flame01_NCLR_3[] = "/dat/bg/md_flame01.NCLR";
/* 0x021228EC */
char gBgPath_md_flame_n_NCGR_2[] = "/dat/bg/md_flame_n.NCGR";
/* 0x02122904 */
char gBgPath_md_flame00_NCGR_4[] = "/dat/bg/md_flame00.NCGR";
/* 0x0212291C */
char gBgPath_md_flame00_NSCR_4[] = "/dat/bg/md_flame00.NSCR";
/* 0x02122934 */
char gBgPath_md_flame_n_NSCR_2[] = "/dat/bg/md_flame_n.NSCR";
/* 0x0212294C */
char gBgPath_m_win02_01_NCLR[] = "/dat/bg/m_win02_01.NCLR";
/* 0x02122964 */
char gBgPath_mu_fl_en_m_NCGR[] = "/dat/bg/mu_fl_en_m.NCGR";
/* 0x0212297C */
char gBgPath_m_win03d_m_NCLR[] = "/dat/bg/m_win03d_m.NCLR";
/* 0x02122994 */
char gBgPath_m_win_hc_m_NCGR[] = "/dat/bg/m_win_hc_m.NCGR";
/* 0x021229AC */
char gBgPath_mtsin_bg_n_NCLR[] = "/dat/bg/mtsin_bg_n.NCLR";
/* 0x021229C4 */
char gBgPath_mtsin_bg_n_NCGR[] = "/dat/bg/mtsin_bg_n.NCGR";
/* 0x021229DC */
char gBgPath_mtsin_bg_n_NSCR[] = "/dat/bg/mtsin_bg_n.NSCR";
/* 0x021229F4 */
char gBgPath_mtsin_bg_n_NCGR_2[] = "/dat/bg/mtsin_bg_n.NCGR";
/* 0x02122A0C */
char gBgPath_mtsin_bg_n_NSCR_2[] = "/dat/bg/mtsin_bg_n.NSCR";
/* 0x02122A24 */
char gBgPath_mtsin_bt00_NCLR[] = "/dat/bg/mtsin_bt00.NCLR";
/* 0x02122A3C */
char gBgPath_mtsin_bt00_NCGR[] = "/dat/bg/mtsin_bt00.NCGR";
/* 0x02122A54 */
char gBgPath_mtsin_bt00_NSCR[] = "/dat/bg/mtsin_bt00.NSCR";
/* 0x02122A6C */
char gBgPath_m_acs_bg_m_NCLR[] = "/dat/bg/m_acs_bg_m.NCLR";
/* 0x02122A84 */
char gBgPath_m_acs_bg_m_NCGR[] = "/dat/bg/m_acs_bg_m.NCGR";
/* 0x02122A9C */
char gBgPath_mtsin_bt01_NCLR[] = "/dat/bg/mtsin_bt01.NCLR";
/* 0x02122AB4 */
char gBgPath_mtsin_bt01_NCGR[] = "/dat/bg/mtsin_bt01.NCGR";
/* 0x02122ACC */
char gBgPath_mtsin_bt01_NSCR[] = "/dat/bg/mtsin_bt01.NSCR";
/* 0x02122AE4 */
char gBgPath_t_kk01text_NCLR[] = "/dat/bg/t_kk01text.NCLR";
/* 0x02122AFC */
char gBgPath_t_copyr_bn_NCLR[] = "/dat/bg/t_copyr_bn.NCLR";
/* 0x02122B14 */
char gBgPath_t_copyr_bn_NCGR[] = "/dat/bg/t_copyr_bn.NCGR";
/* 0x02122B2C */
char gBgPath_m_listbg00_NCLR[] = "/dat/bg/m_listbg00.NCLR";
/* 0x02122B44 */
char gBgPath_m_listbg00_NCGR[] = "/dat/bg/m_listbg00.NCGR";
/* 0x02122B5C */
char gBgPath_m_listbg00_NSCR[] = "/dat/bg/m_listbg00.NSCR";
/* 0x02122B74 */
char gBgPath_t_copyr_bn_NSCR[] = "/dat/bg/t_copyr_bn.NSCR";
/* 0x02122B8C */
char gBgPath_t_kk01text_NCGR[] = "/dat/bg/t_kk01text.NCGR";
/* 0x02122BA4 */
char gBgPath_m_listbg00_NCGR_2[] = "/dat/bg/m_listbg00.NCGR";
/* 0x02122BBC */
char gBgPath_m_listbg00_NSCR_2[] = "/dat/bg/m_listbg00.NSCR";
/* 0x02122BD4 */
char gBgPath_t_copyr_bd_NCLR[] = "/dat/bg/t_copyr_bd.NCLR";
/* 0x02122BEC */
char gBgPath_t_kk01text_NSCR[] = "/dat/bg/t_kk01text.NSCR";
/* 0x02122C04 */
char gBgPath_m_kaiten_m_NCLR[] = "/dat/bg/m_kaiten_m.NCLR";
/* 0x02122C1C */
char gBgPath_t_copyr_bd_NCGR[] = "/dat/bg/t_copyr_bd.NCGR";
/* 0x02122C34 */
char gBgPath_t_copyr_bd_NSCR[] = "/dat/bg/t_copyr_bd.NSCR";
/* 0x02122C4C */
char gBgPath_t_copyr_be_NCLR[] = "/dat/bg/t_copyr_be.NCLR";
/* 0x02122C64 */
char gBgPath_mt_mchbg_m_NCLR[] = "/dat/bg/mt_mchbg_m.NCLR";
/* 0x02122C7C */
char gBgPath_t_copyr_be_NCGR[] = "/dat/bg/t_copyr_be.NCGR";
/* 0x02122C94 */
char gBgPath_t_copyr_be_NSCR[] = "/dat/bg/t_copyr_be.NSCR";
/* 0x02122CAC */
char gBgPath_mt_mchbg00_NCLR[] = "/dat/bg/mt_mchbg00.NCLR";
/* 0x02122CC4 */
char gBgPath_mt_mchbg00_NCGR[] = "/dat/bg/mt_mchbg00.NCGR";
/* 0x02122CDC */
char gBgPath_mt_mchbg00_NSCR[] = "/dat/bg/mt_mchbg00.NSCR";
/* 0x02122CF4 */
char gBgPath_mt_mchbg01_NCLR[] = "/dat/bg/mt_mchbg01.NCLR";
/* 0x02122D0C */
char gBgPath_mt_mchbg01_NCGR[] = "/dat/bg/mt_mchbg01.NCGR";
/* 0x02122D24 */
char gBgPath_mt_mchbg01_NSCR[] = "/dat/bg/mt_mchbg01.NSCR";
/* 0x02122D3C */
char gBgPath_mt_mchbg02_NCLR[] = "/dat/bg/mt_mchbg02.NCLR";
/* 0x02122D54 */
char gBgPath_mt_mchbg02_NCGR[] = "/dat/bg/mt_mchbg02.NCGR";
/* 0x02122D6C */
char gBgPath_mt_mchbg02_NSCR[] = "/dat/bg/mt_mchbg02.NSCR";
/* 0x02122D84 */
char gBgPath_md_flame00_NCGR_5[] = "/dat/bg/md_flame00.NCGR";
/* 0x02122D9C */
char gBgPath_md_flame00_NSCR_5[] = "/dat/bg/md_flame00.NSCR";
/* 0x02122DB4 */
char gBgPath_mt_mchbg03_NCLR[] = "/dat/bg/mt_mchbg03.NCLR";
/* 0x02122DCC */
char gBgPath_mt_mchbg03_NCGR[] = "/dat/bg/mt_mchbg03.NCGR";
/* 0x02122DE4 */
char gBgPath_md_flame00_NCGR_6[] = "/dat/bg/md_flame00.NCGR";
/* 0x02122DFC */
char gBgPath_md_flame00_NSCR_6[] = "/dat/bg/md_flame00.NSCR";
/* 0x02122E14 */
char gBgPath_mt_mchbg03_NSCR[] = "/dat/bg/mt_mchbg03.NSCR";
/* 0x02122E2C */
char gBgPath_mtmd_jou00_NSCR[] = "/dat/bg/mtmd_jou00.NSCR";
/* 0x02122E44 */
char gBgPath_mt_mchbg04_NCLR[] = "/dat/bg/mt_mchbg04.NCLR";
/* 0x02122E5C */
char gBgPath_mtmd_jou_m_NCLR[] = "/dat/bg/mtmd_jou_m.NCLR";
/* 0x02122E74 */
char gBgPath_mt_mchbg04_NCGR[] = "/dat/bg/mt_mchbg04.NCGR";
/* 0x02122E8C */
char gBgPath_mtmd_jou00_NSCR_2[] = "/dat/bg/mtmd_jou00.NSCR";
/* 0x02122EA4 */
char gBgPath_mt_mchbg04_NSCR[] = "/dat/bg/mt_mchbg04.NSCR";
/* 0x02122EBC */
char gBgPath_md_flame00_NCGR_7[] = "/dat/bg/md_flame00.NCGR";
/* 0x02122ED4 */
char gBgPath_md_flame00_NSCR_7[] = "/dat/bg/md_flame00.NSCR";
/* 0x02122EEC */
char gBgPath_mt_mchbg05_NCLR[] = "/dat/bg/mt_mchbg05.NCLR";
/* 0x02122F04 */
char gBgPath_mtmd_jou_m_NCLR_2[] = "/dat/bg/mtmd_jou_m.NCLR";
/* 0x02122F1C */
char gBgPath_mt_mchbg05_NCGR[] = "/dat/bg/mt_mchbg05.NCGR";
/* 0x02122F34 */
char gBgPath_md_flame00_NCGR_8[] = "/dat/bg/md_flame00.NCGR";
/* 0x02122F4C */
char gBgPath_md_flame00_NSCR_8[] = "/dat/bg/md_flame00.NSCR";
/* 0x02122F64 */
char gBgPath_mt_mchbg05_NSCR[] = "/dat/bg/mt_mchbg05.NSCR";
/* 0x02122F7C */
char gBgPath_mt_mchbg06_NCLR[] = "/dat/bg/mt_mchbg06.NCLR";
/* 0x02122F94 */
char gBgPath_mt_mchbg06_NCGR[] = "/dat/bg/mt_mchbg06.NCGR";
/* 0x02122FAC */
char gBgPath_mt_mchbg06_NSCR[] = "/dat/bg/mt_mchbg06.NSCR";
/* 0x02122FC4 */
char gBgPath_mt_mchbg07_NCLR[] = "/dat/bg/mt_mchbg07.NCLR";
/* 0x02122FDC */
char gBgPath_mt_mchbg07_NCGR[] = "/dat/bg/mt_mchbg07.NCGR";
/* 0x02122FF4 */
char gBgPath_mt_mchbg07_NSCR[] = "/dat/bg/mt_mchbg07.NSCR";
/* 0x0212300C */
char gBgPath_bt_rng_box_NCLR[] = "/dat/bg/bt_rng_box.NCLR";
/* 0x02123024 */
char gBgPath_bt_rng_box_NCGR[] = "/dat/bg/bt_rng_box.NCGR";
/* 0x0212303C */
char gBgPath_bt_rng_box_NSCR[] = "/dat/bg/bt_rng_box.NSCR";
/* 0x02123054 */
char gBgPath_t_charaall_NCLR[] = "/dat/bg/t_charaall.NCLR";
/* 0x0212306C */
char gBgPath_t_charaall_NSCR[] = "/dat/bg/t_charaall.NSCR";
/* 0x02123084 */
char gBgPath_bt_lvup_pn_NCGR[] = "/dat/bg/bt_lvup_pn.NCGR";
/* 0x0212309C */
char gBgPath_bt_lvup_pn_NSCR[] = "/dat/bg/bt_lvup_pn.NSCR";
/* 0x021230B4 */
char gBgPath_bt_lvup_pn_NCGR_2[] = "/dat/bg/bt_lvup_pn.NCGR";
/* 0x021230CC */
char gBgPath_bt_lvup_pn_NSCR_2[] = "/dat/bg/bt_lvup_pn.NSCR";
/* 0x021230E4 */
char gBgPath_df_win00_m_NCLR_2[] = "/dat/bg/df_win00_m.NCLR";
/* 0x021230FC */
char gBgPath_t_charaall_NCGR[] = "/dat/bg/t_charaall.NCGR";
/* 0x02123114 */
char gBgPath_bt_all_pn04_NCGR[] = "/dat/bg/bt_all_pn04.NCGR";
/* 0x02123130 */
char gBgPath_bt_all_pn04_NSCR[] = "/dat/bg/bt_all_pn04.NSCR";
/* 0x0212314C */
char gBgPath_bt_all_pn05_NCLR[] = "/dat/bg/bt_all_pn05.NCLR";
/* 0x02123168 */
char gBgPath_bt_all_pn05_NCGR[] = "/dat/bg/bt_all_pn05.NCGR";
/* 0x02123184 */
char gBgPath_bt_all_pn05_NSCR[] = "/dat/bg/bt_all_pn05.NSCR";
/* 0x021231A0 */
char gBgPath_bt_all_pn05_NSCR_2[] = "/dat/bg/bt_all_pn05.NSCR";
/* 0x021231BC */
char gBgPath_df_win02d_m_NCLR[] = "/dat/bg/df_win02d_m.NCLR";
/* 0x021231D8 */
char gBgPath_bt_all_pn06_NCLR[] = "/dat/bg/bt_all_pn06.NCLR";
/* 0x021231F4 */
char gBgPath_bt_all_pn06_NCGR[] = "/dat/bg/bt_all_pn06.NCGR";
/* 0x02123210 */
char gBgPath_bt_all_pn06_NSCR[] = "/dat/bg/bt_all_pn06.NSCR";
/* 0x0212322C */
char gBgPath_bt_all_pn06_NCGR_2[] = "/dat/bg/bt_all_pn06.NCGR";
/* 0x02123248 */
char gBgPath_bt_all_pn06_NSCR_2[] = "/dat/bg/bt_all_pn06.NSCR";
/* 0x02123264 */
char gBgPath_bt_all_pn07_NCLR[] = "/dat/bg/bt_all_pn07.NCLR";
/* 0x02123280 */
char gBgPath_bt_all_pn07_NCGR[] = "/dat/bg/bt_all_pn07.NCGR";
/* 0x0212329C */
char gBgPath_bt_all_pn07_NSCR[] = "/dat/bg/bt_all_pn07.NSCR";
/* 0x021232B8 */
char gBgPath_bt_all_pn07_NCGR_2[] = "/dat/bg/bt_all_pn07.NCGR";
/* 0x021232D4 */
char gBgPath_bt_all_pn07_NSCR_2[] = "/dat/bg/bt_all_pn07.NSCR";
/* 0x021232F0 */
char gBgPath_bt_all_pn08_NCLR[] = "/dat/bg/bt_all_pn08.NCLR";
/* 0x0212330C */
char gBgPath_bt_all_pn08_NCGR[] = "/dat/bg/bt_all_pn08.NCGR";
/* 0x02123328 */
char gBgPath_bt_all_pn08_NSCR[] = "/dat/bg/bt_all_pn08.NSCR";
/* 0x02123344 */
char gBgPath_bt_all_pn08_NCGR_2[] = "/dat/bg/bt_all_pn08.NCGR";
/* 0x02123360 */
char gBgPath_bt_all_pn08_NSCR_2[] = "/dat/bg/bt_all_pn08.NSCR";
/* 0x0212337C */
char gBgPath_bt_all_pn09_NCLR[] = "/dat/bg/bt_all_pn09.NCLR";
/* 0x02123398 */
char gBgPath_bt_all_pn09_NCGR[] = "/dat/bg/bt_all_pn09.NCGR";
/* 0x021233B4 */
char gBgPath_bt_all_pn09_NSCR[] = "/dat/bg/bt_all_pn09.NSCR";
/* 0x021233D0 */
char gBgPath_bt_all_pn09_NCGR_2[] = "/dat/bg/bt_all_pn09.NCGR";
/* 0x021233EC */
char gBgPath_bt_all_pn09_NSCR_2[] = "/dat/bg/bt_all_pn09.NSCR";
/* 0x02123408 */
char gBgPath_bt_all_pn10_NCLR[] = "/dat/bg/bt_all_pn10.NCLR";
/* 0x02123424 */
char gBgPath_bt_all_pn10_NCGR[] = "/dat/bg/bt_all_pn10.NCGR";
/* 0x02123440 */
char gBgPath_bt_all_pn10_NSCR[] = "/dat/bg/bt_all_pn10.NSCR";
/* 0x0212345C */
char gBgPath_bt_all_pn10_NSCR_2[] = "/dat/bg/bt_all_pn10.NSCR";
/* 0x02123478 */
char gBgPath_df_mojisita_NCLR[] = "/dat/bg/df_mojisita.NCLR";
/* 0x02123494 */
char gBgPath_df_mojisita_NCGR[] = "/dat/bg/df_mojisita.NCGR";
/* 0x021234B0 */
char gBgPath_bt_all_pn11_NCGR[] = "/dat/bg/bt_all_pn11.NCGR";
/* 0x021234CC */
char gBgPath_bt_all_pn11_NSCR[] = "/dat/bg/bt_all_pn11.NSCR";
/* 0x021234E8 */
char gBgPath_df_mojisita_NSCR[] = "/dat/bg/df_mojisita.NSCR";
/* 0x02123504 */
char gBgPath_bt_all_pn11_NCGR_2[] = "/dat/bg/bt_all_pn11.NCGR";
/* 0x02123520 */
char gBgPath_bt_all_pn11_NSCR_2[] = "/dat/bg/bt_all_pn11.NSCR";
/* 0x0212353C */
char gBgPath_bt_all_pn12_NCLR[] = "/dat/bg/bt_all_pn12.NCLR";
/* 0x02123558 */
char gBgPath_bt_all_pn12_NCGR[] = "/dat/bg/bt_all_pn12.NCGR";
/* 0x02123574 */
char gBgPath_bt_all_pn12_NSCR[] = "/dat/bg/bt_all_pn12.NSCR";
/* 0x02123590 */
char gBgPath_bt_all_pn12_NCGR_2[] = "/dat/bg/bt_all_pn12.NCGR";
/* 0x021235AC */
char gBgPath_bt_all_pn12_NSCR_2[] = "/dat/bg/bt_all_pn12.NSCR";
/* 0x021235C8 */
char gBgPath_bt_all_pn13_NCLR[] = "/dat/bg/bt_all_pn13.NCLR";
/* 0x021235E4 */
char gBgPath_bt_all_pn13_NCGR[] = "/dat/bg/bt_all_pn13.NCGR";
/* 0x02123600 */
char gBgPath_bt_all_pn13_NSCR[] = "/dat/bg/bt_all_pn13.NSCR";
/* 0x0212361C */
char gBgPath_bt_all_pn13_NCGR_2[] = "/dat/bg/bt_all_pn13.NCGR";
/* 0x02123638 */
char gBgPath_bt_all_pn13_NSCR_2[] = "/dat/bg/bt_all_pn13.NSCR";
/* 0x02123654 */
char gBgPath_bt_all_pn14_NCLR[] = "/dat/bg/bt_all_pn14.NCLR";
/* 0x02123670 */
char gBgPath_bt_all_pn14_NCGR[] = "/dat/bg/bt_all_pn14.NCGR";
/* 0x0212368C */
char gBgPath_bt_all_pn14_NSCR[] = "/dat/bg/bt_all_pn14.NSCR";
/* 0x021236A8 */
char gBgPath_bt_all_pn14_NCGR_2[] = "/dat/bg/bt_all_pn14.NCGR";
/* 0x021236C4 */
char gBgPath_bt_all_pn14_NSCR_2[] = "/dat/bg/bt_all_pn14.NSCR";
/* 0x021236E0 */
char gBgPath_bt_all_pn15_NCLR[] = "/dat/bg/bt_all_pn15.NCLR";
/* 0x021236FC */
char gBgPath_bt_all_pn15_NCGR[] = "/dat/bg/bt_all_pn15.NCGR";
/* 0x02123718 */
char gBgPath_bt_all_pn15_NSCR[] = "/dat/bg/bt_all_pn15.NSCR";
/* 0x02123734 */
char gBgPath_bt_all_pn15_NCGR_2[] = "/dat/bg/bt_all_pn15.NCGR";
/* 0x02123750 */
char gBgPath_bt_all_pn15_NSCR_2[] = "/dat/bg/bt_all_pn15.NSCR";
/* 0x0212376C */
char gBgPath_bt_all_pn16_NCLR[] = "/dat/bg/bt_all_pn16.NCLR";
/* 0x02123788 */
char gBgPath_bt_all_pn16_NCGR[] = "/dat/bg/bt_all_pn16.NCGR";
/* 0x021237A4 */
char gBgPath_bt_all_pn16_NSCR[] = "/dat/bg/bt_all_pn16.NSCR";
/* 0x021237C0 */
char gBgPath_bt_all_pn16_NCGR_2[] = "/dat/bg/bt_all_pn16.NCGR";
/* 0x021237DC */
char gBgPath_bt_all_pn16_NSCR_2[] = "/dat/bg/bt_all_pn16.NSCR";
/* 0x021237F8 */
char gBgPath_bt_all_pn17_NCLR[] = "/dat/bg/bt_all_pn17.NCLR";
/* 0x02123814 */
char gBgPath_bt_all_pn17_NCGR[] = "/dat/bg/bt_all_pn17.NCGR";
/* 0x02123830 */
char gBgPath_bt_all_pn17_NSCR[] = "/dat/bg/bt_all_pn17.NSCR";
/* 0x0212384C */
char gBgPath_bt_all_pn17_NCGR_2[] = "/dat/bg/bt_all_pn17.NCGR";
/* 0x02123868 */
char gBgPath_bt_all_pn17_NSCR_2[] = "/dat/bg/bt_all_pn17.NSCR";
/* 0x02123884 */
char gBgPath_bt_all_pn18_NCLR[] = "/dat/bg/bt_all_pn18.NCLR";
/* 0x021238A0 */
char gBgPath_bt_all_pn18_NCGR[] = "/dat/bg/bt_all_pn18.NCGR";
/* 0x021238BC */
char gBgPath_bt_all_pn18_NSCR[] = "/dat/bg/bt_all_pn18.NSCR";
/* 0x021238D8 */
char gBgPath_bt_all_pn18_NCGR_2[] = "/dat/bg/bt_all_pn18.NCGR";
/* 0x021238F4 */
char gBgPath_bt_all_pn18_NSCR_2[] = "/dat/bg/bt_all_pn18.NSCR";
/* 0x02123910 */
char gBgPath_bt_all_pn11_NCLR[] = "/dat/bg/bt_all_pn11.NCLR";
/* 0x0212392C */
char gBgPath_bt_all_pn19_NCLR[] = "/dat/bg/bt_all_pn19.NCLR";
/* 0x02123948 */
char gBgPath_bt_all_pn19_NCGR[] = "/dat/bg/bt_all_pn19.NCGR";
/* 0x02123964 */
char gBgPath_bt_all_pn10_NCGR_2[] = "/dat/bg/bt_all_pn10.NCGR";
/* 0x02123980 */
char gBgPath_bt_all_pn19_NSCR[] = "/dat/bg/bt_all_pn19.NSCR";
/* 0x0212399C */
char gBgPath_bt_all_pn19_NCGR_2[] = "/dat/bg/bt_all_pn19.NCGR";
/* 0x021239B8 */
char gBgPath_bt_all_pn19_NSCR_2[] = "/dat/bg/bt_all_pn19.NSCR";
/* 0x021239D4 */
char gBgPath_bt_all_pn20_NCLR[] = "/dat/bg/bt_all_pn20.NCLR";
/* 0x021239F0 */
char gBgPath_bt_all_pn20_NCGR[] = "/dat/bg/bt_all_pn20.NCGR";
/* 0x02123A0C */
char gBgPath_bt_all_pn20_NSCR[] = "/dat/bg/bt_all_pn20.NSCR";
/* 0x02123A28 */
char gBgPath_bt_all_pn20_NCGR_2[] = "/dat/bg/bt_all_pn20.NCGR";
/* 0x02123A44 */
char gBgPath_bt_all_pn20_NSCR_2[] = "/dat/bg/bt_all_pn20.NSCR";
/* 0x02123A60 */
char gBgPath_bt_all_pn21_NCLR[] = "/dat/bg/bt_all_pn21.NCLR";
/* 0x02123A7C */
char gBgPath_bt_all_pn21_NCGR[] = "/dat/bg/bt_all_pn21.NCGR";
/* 0x02123A98 */
char gBgPath_bt_all_pn21_NSCR[] = "/dat/bg/bt_all_pn21.NSCR";
/* 0x02123AB4 */
char gBgPath_bt_all_pn21_NCGR_2[] = "/dat/bg/bt_all_pn21.NCGR";
/* 0x02123AD0 */
char gBgPath_bt_all_pn21_NSCR_2[] = "/dat/bg/bt_all_pn21.NSCR";
/* 0x02123AEC */
char gBgPath_bt_all_pn22_NCLR[] = "/dat/bg/bt_all_pn22.NCLR";
/* 0x02123B08 */
char gBgPath_bt_all_pn22_NCGR[] = "/dat/bg/bt_all_pn22.NCGR";
/* 0x02123B24 */
char gBgPath_bt_all_pn22_NSCR[] = "/dat/bg/bt_all_pn22.NSCR";
/* 0x02123B40 */
char gBgPath_bt_all_pn22_NCGR_2[] = "/dat/bg/bt_all_pn22.NCGR";
/* 0x02123B5C */
char gBgPath_bt_all_pn22_NSCR_2[] = "/dat/bg/bt_all_pn22.NSCR";
/* 0x02123B78 */
char gBgPath_bt_all_pn23_NCLR[] = "/dat/bg/bt_all_pn23.NCLR";
/* 0x02123B94 */
char gBgPath_bt_all_pn23_NCGR[] = "/dat/bg/bt_all_pn23.NCGR";
/* 0x02123BB0 */
char gBgPath_bt_all_pn23_NSCR[] = "/dat/bg/bt_all_pn23.NSCR";
/* 0x02123BCC */
char gBgPath_bt_all_pn23_NCGR_2[] = "/dat/bg/bt_all_pn23.NCGR";
/* 0x02123BE8 */
char gBgPath_bt_all_pn23_NSCR_2[] = "/dat/bg/bt_all_pn23.NSCR";
/* 0x02123C04 */
char gBgPath_bt_all_pn24_NCLR[] = "/dat/bg/bt_all_pn24.NCLR";
/* 0x02123C20 */
char gBgPath_bt_all_pn24_NCGR[] = "/dat/bg/bt_all_pn24.NCGR";
/* 0x02123C3C */
char gBgPath_bt_all_pn24_NSCR[] = "/dat/bg/bt_all_pn24.NSCR";
/* 0x02123C58 */
char gBgPath_bt_all_pn24_NCGR_2[] = "/dat/bg/bt_all_pn24.NCGR";
/* 0x02123C74 */
char gBgPath_bt_all_pn24_NSCR_2[] = "/dat/bg/bt_all_pn24.NSCR";
/* 0x02123C90 */
char gBgPath_bt_all_pn25_NCLR[] = "/dat/bg/bt_all_pn25.NCLR";
/* 0x02123CAC */
char gBgPath_bt_all_pn25_NCGR[] = "/dat/bg/bt_all_pn25.NCGR";
/* 0x02123CC8 */
char gBgPath_bt_all_pn25_NSCR[] = "/dat/bg/bt_all_pn25.NSCR";
/* 0x02123CE4 */
char gBgPath_bt_all_pn25_NCGR_2[] = "/dat/bg/bt_all_pn25.NCGR";
/* 0x02123D00 */
char gBgPath_bt_all_pn25_NSCR_2[] = "/dat/bg/bt_all_pn25.NSCR";
/* 0x02123D1C */
char gBgPath_bt_all_pn26_NCLR[] = "/dat/bg/bt_all_pn26.NCLR";
/* 0x02123D38 */
char gBgPath_bt_all_pn26_NCGR[] = "/dat/bg/bt_all_pn26.NCGR";
/* 0x02123D54 */
char gBgPath_bt_all_pn26_NSCR[] = "/dat/bg/bt_all_pn26.NSCR";
/* 0x02123D70 */
char gBgPath_bt_all_pn26_NCGR_2[] = "/dat/bg/bt_all_pn26.NCGR";
/* 0x02123D8C */
char gBgPath_bt_all_pn26_NSCR_2[] = "/dat/bg/bt_all_pn26.NSCR";
/* 0x02123DA8 */
char gBgPath_bt_all_pn27_NCLR[] = "/dat/bg/bt_all_pn27.NCLR";
/* 0x02123DC4 */
char gBgPath_bt_all_pn05_NCGR_2[] = "/dat/bg/bt_all_pn05.NCGR";
/* 0x02123DE0 */
char gBgPath_bt_all_pn27_NCGR[] = "/dat/bg/bt_all_pn27.NCGR";
/* 0x02123DFC */
char gBgPath_bt_all_pn27_NSCR[] = "/dat/bg/bt_all_pn27.NSCR";
/* 0x02123E18 */
char gBgPath_bt_all_pn27_NCGR_2[] = "/dat/bg/bt_all_pn27.NCGR";
/* 0x02123E34 */
char gBgPath_bt_all_pn27_NSCR_2[] = "/dat/bg/bt_all_pn27.NSCR";
/* 0x02123E50 */
char gBgPath_bt_all_pn28_NCLR[] = "/dat/bg/bt_all_pn28.NCLR";
/* 0x02123E6C */
char gBgPath_bt_all_pn28_NCGR[] = "/dat/bg/bt_all_pn28.NCGR";
/* 0x02123E88 */
char gBgPath_bt_all_pn28_NSCR[] = "/dat/bg/bt_all_pn28.NSCR";
/* 0x02123EA4 */
char gBgPath_bt_all_pn28_NCGR_2[] = "/dat/bg/bt_all_pn28.NCGR";
/* 0x02123EC0 */
char gBgPath_bt_all_pn28_NSCR_2[] = "/dat/bg/bt_all_pn28.NSCR";
/* 0x02123EDC */
char gBgPath_bt_all_pn29_NCLR[] = "/dat/bg/bt_all_pn29.NCLR";
/* 0x02123EF8 */
char gBgPath_bt_all_pn29_NCGR[] = "/dat/bg/bt_all_pn29.NCGR";
/* 0x02123F14 */
char gBgPath_bt_all_pn29_NSCR[] = "/dat/bg/bt_all_pn29.NSCR";
/* 0x02123F30 */
char gBgPath_bt_all_pn29_NCGR_2[] = "/dat/bg/bt_all_pn29.NCGR";
/* 0x02123F4C */
char gBgPath_bt_all_pn29_NSCR_2[] = "/dat/bg/bt_all_pn29.NSCR";
/* 0x02123F68 */
char gBgPath_mshp01d_0_m_NCLR[] = "/dat/bg/mshp01d_0_m.NCLR";
/* 0x02123F84 */
char gBgPath_bt_all_pn30_NCLR[] = "/dat/bg/bt_all_pn30.NCLR";
/* 0x02123FA0 */
char gBgPath_bt_all_pn30_NCGR[] = "/dat/bg/bt_all_pn30.NCGR";
/* 0x02123FBC */
char gBgPath_bt_all_pn30_NSCR[] = "/dat/bg/bt_all_pn30.NSCR";
/* 0x02123FD8 */
char gBgPath_bt_all_pn30_NCGR_2[] = "/dat/bg/bt_all_pn30.NCGR";
/* 0x02123FF4 */
char gBgPath_bt_all_pn30_NSCR_2[] = "/dat/bg/bt_all_pn30.NSCR";
/* 0x02124010 */
char gBgPath_bt_all_pn31_NCLR[] = "/dat/bg/bt_all_pn31.NCLR";
/* 0x0212402C */
char gBgPath_bt_all_pn31_NCGR[] = "/dat/bg/bt_all_pn31.NCGR";
/* 0x02124048 */
char gBgPath_bt_all_pn31_NSCR[] = "/dat/bg/bt_all_pn31.NSCR";
/* 0x02124064 */
char gBgPath_bt_all_pn31_NCGR_2[] = "/dat/bg/bt_all_pn31.NCGR";
/* 0x02124080 */
char gBgPath_bt_all_pn31_NSCR_2[] = "/dat/bg/bt_all_pn31.NSCR";
/* 0x0212409C */
char gBgPath_bt_all_pn32_NCLR[] = "/dat/bg/bt_all_pn32.NCLR";
/* 0x021240B8 */
char gBgPath_bt_all_pn32_NCGR[] = "/dat/bg/bt_all_pn32.NCGR";
/* 0x021240D4 */
char gBgPath_bt_all_pn32_NSCR[] = "/dat/bg/bt_all_pn32.NSCR";
/* 0x021240F0 */
char gBgPath_bt_all_pn32_NCGR_2[] = "/dat/bg/bt_all_pn32.NCGR";
/* 0x0212410C */
char gBgPath_bt_all_pn32_NSCR_2[] = "/dat/bg/bt_all_pn32.NSCR";
/* 0x02124128 */
char gBgPath_m_labo_bg_m_NCLR[] = "/dat/bg/m_labo_bg_m.NCLR";
/* 0x02124144 */
char gBgPath_m_labo_bg_m_NCGR[] = "/dat/bg/m_labo_bg_m.NCGR";
/* 0x02124160 */
char gBgPath_m_labo_bg_m_NCLR_2[] = "/dat/bg/m_labo_bg_m.NCLR";
/* 0x0212417C */
char gBgPath_m_farm_bg_m_NCGR[] = "/dat/bg/m_farm_bg_m.NCGR";
/* 0x02124198 */
char gBgPath_bt_scanbg_m_NCLR[] = "/dat/bg/bt_scanbg_m.NCLR";
/* 0x021241B4 */
char gBgPath_bt_me_bak_m_NCLR[] = "/dat/bg/bt_me_bak_m.NCLR";
/* 0x021241D0 */
char gBgPath_bt_hlp_pn_m_NCLR[] = "/dat/bg/bt_hlp_pn_m.NCLR";
/* 0x021241EC */
char gBgPath_bt_ndm_pn_m_NCLR[] = "/dat/bg/bt_ndm_pn_m.NCLR";
/* 0x02124208 */
char gBgPath_bt_exp_pn00_NCLR[] = "/dat/bg/bt_exp_pn00.NCLR";
/* 0x02124224 */
char gBgPath_bt_exp_pn00_NCGR[] = "/dat/bg/bt_exp_pn00.NCGR";
/* 0x02124240 */
char gBgPath_bt_exp_pn00_NSCR[] = "/dat/bg/bt_exp_pn00.NSCR";
/* 0x0212425C */
char gBgPath_bt_exp_pn00_NCGR_2[] = "/dat/bg/bt_exp_pn00.NCGR";
/* 0x02124278 */
char gBgPath_bt_exp_pn00_NSCR_2[] = "/dat/bg/bt_exp_pn00.NSCR";
/* 0x02124294 */
char gBgPath_bt_exp_pn01_NCLR[] = "/dat/bg/bt_exp_pn01.NCLR";
/* 0x021242B0 */
char gBgPath_bt_exp_pn01_NCGR[] = "/dat/bg/bt_exp_pn01.NCGR";
/* 0x021242CC */
char gBgPath_bt_exp_pn01_NSCR[] = "/dat/bg/bt_exp_pn01.NSCR";
/* 0x021242E8 */
char gBgPath_bt_exp_pn01_NCGR_2[] = "/dat/bg/bt_exp_pn01.NCGR";
/* 0x02124304 */
char gBgPath_bt_exp_pn01_NSCR_2[] = "/dat/bg/bt_exp_pn01.NSCR";
/* 0x02124320 */
char gBgPath_bt_exp_pn01_NCLR_2[] = "/dat/bg/bt_exp_pn01.NCLR";
/* 0x0212433C */
char gBgPath_bt_all_pn01_NCLR[] = "/dat/bg/bt_all_pn01.NCLR";
/* 0x02124358 */
char gBgPath_bt_all_pn01_NCGR[] = "/dat/bg/bt_all_pn01.NCGR";
/* 0x02124374 */
char gBgPath_bt_all_pn01_NSCR[] = "/dat/bg/bt_all_pn01.NSCR";
/* 0x02124390 */
char gBgPath_bt_all_pn01_NCGR_2[] = "/dat/bg/bt_all_pn01.NCGR";
/* 0x021243AC */
char gBgPath_bt_all_pn01_NSCR_2[] = "/dat/bg/bt_all_pn01.NSCR";
/* 0x021243C8 */
char gBgPath_bt_all_pn02_NCLR[] = "/dat/bg/bt_all_pn02.NCLR";
/* 0x021243E4 */
char gBgPath_bt_all_pn02_NCGR[] = "/dat/bg/bt_all_pn02.NCGR";
/* 0x02124400 */
char gBgPath_bt_all_pn02_NSCR[] = "/dat/bg/bt_all_pn02.NSCR";
/* 0x0212441C */
char gBgPath_bt_all_pn02_NCGR_2[] = "/dat/bg/bt_all_pn02.NCGR";
/* 0x02124438 */
char gBgPath_bt_all_pn02_NSCR_2[] = "/dat/bg/bt_all_pn02.NSCR";
/* 0x02124454 */
char gBgPath_bt_all_pn03_NCLR[] = "/dat/bg/bt_all_pn03.NCLR";
/* 0x02124470 */
char gBgPath_bt_all_pn03_NCGR[] = "/dat/bg/bt_all_pn03.NCGR";
/* 0x0212448C */
char gBgPath_bt_all_pn03_NSCR[] = "/dat/bg/bt_all_pn03.NSCR";
/* 0x021244A8 */
char gBgPath_bt_all_pn03_NCGR_2[] = "/dat/bg/bt_all_pn03.NCGR";
/* 0x021244C4 */
char gBgPath_bt_all_pn03_NSCR_2[] = "/dat/bg/bt_all_pn03.NSCR";
/* 0x021244E0 */
char gBgPath_bt_all_pn04_NCLR[] = "/dat/bg/bt_all_pn04.NCLR";
/* 0x021244FC */
char gBgPath_bt_all_pn04_NCGR_2[] = "/dat/bg/bt_all_pn04.NCGR";
/* 0x02124518 */
char gBgPath_bt_all_pn04_NSCR_2[] = "/dat/bg/bt_all_pn04.NSCR";
/* 0x02124534 */
char gBgPath_t_menubg01_m_NCLR[] = "/dat/bg/t_menubg01_m.NCLR";
/* 0x02124550 */
char gBgPath_mname_bg00_m_NCLR[] = "/dat/bg/mname_bg00_m.NCLR";
/* 0x0212456C */
char gBgPath_mtsin_bg00_m_NCLR[] = "/dat/bg/mtsin_bg00_m.NCLR";
/* 0x02124588 */
char gBgPath_t_kk00logo_m_NCLR[] = "/dat/bg/t_kk00logo_m.NCLR";
/* 0x021245A4 */
char gBgPath_t_kk00logo_m_NCGR[] = "/dat/bg/t_kk00logo_m.NCGR";
/* 0x021245C0 */
char gBgPath_mtsin_bg_n_m_NCLR[] = "/dat/bg/mtsin_bg_n_m.NCLR";
/* 0x021245DC */
char gBgPath_t_kk00logo_m_NSCR[] = "/dat/bg/t_kk00logo_m.NSCR";
/* 0x021245F8 */
char gBgPath_mtsin_bt00_m_NCLR[] = "/dat/bg/mtsin_bt00_m.NCLR";
/* 0x02124614 */
char gBgPath_mtsin_bt00_m_NCGR[] = "/dat/bg/mtsin_bt00_m.NCGR";
/* 0x02124630 */
char gBgPath_mtsin_bt00_m_NSCR[] = "/dat/bg/mtsin_bt00_m.NSCR";
/* 0x0212464C */
char gBgPath_mtsin_bt01_m_NCLR[] = "/dat/bg/mtsin_bt01_m.NCLR";
/* 0x02124668 */
char gBgPath_mtsin_bt01_m_NCGR[] = "/dat/bg/mtsin_bt01_m.NCGR";
/* 0x02124684 */
char gBgPath_mtsin_bt01_m_NSCR[] = "/dat/bg/mtsin_bt01_m.NSCR";
/* 0x021246A0 */
char gBgPath_m_listbg00_m_NCLR[] = "/dat/bg/m_listbg00_m.NCLR";
/* 0x021246BC */
char gBgPath_t_kk01text_m_NCLR[] = "/dat/bg/t_kk01text_m.NCLR";
/* 0x021246D8 */
char gBgPath_t_kk01text_m_NCGR[] = "/dat/bg/t_kk01text_m.NCGR";
/* 0x021246F4 */
char gBgPath_t_kk01text_m_NSCR[] = "/dat/bg/t_kk01text_m.NSCR";
/* 0x02124710 */
char gBgPath_t_charaall_m_NCLR[] = "/dat/bg/t_charaall_m.NCLR";
/* 0x0212472C */
char gBgPath_t_charaall_m_NCGR[] = "/dat/bg/t_charaall_m.NCGR";
/* 0x02124748 */
char gBgPath_t_charaall_m_NSCR[] = "/dat/bg/t_charaall_m.NSCR";
/* 0x02124764 */
char gBgPath_bt_all_pn04_m_NCLR[] = "/dat/bg/bt_all_pn04_m.NCLR";
/* 0x02124780 */
char gBgPath_bt_all_pn05_m_NCLR[] = "/dat/bg/bt_all_pn05_m.NCLR";
/* 0x0212479C */
char gBgPath_bt_all_pn06_m_NCLR[] = "/dat/bg/bt_all_pn06_m.NCLR";
/* 0x021247B8 */
char gBgPath_bt_all_pn07_m_NCLR[] = "/dat/bg/bt_all_pn07_m.NCLR";
/* 0x021247D4 */
char gBgPath_bt_all_pn08_m_NCLR[] = "/dat/bg/bt_all_pn08_m.NCLR";
/* 0x021247F0 */
char gBgPath_bt_all_pn09_m_NCLR[] = "/dat/bg/bt_all_pn09_m.NCLR";
/* 0x0212480C */
char gBgPath_bt_all_pn10_m_NCLR[] = "/dat/bg/bt_all_pn10_m.NCLR";
/* 0x02124828 */
char gBgPath_bt_all_pn11_m_NCLR[] = "/dat/bg/bt_all_pn11_m.NCLR";
/* 0x02124844 */
char gBgPath_t_jftaiken_b3_NCLR[] = "/dat/bg/t_jftaiken_b3.NCLR";
/* 0x02124860 */
char gBgPath_bt_all_pn12_m_NCLR[] = "/dat/bg/bt_all_pn12_m.NCLR";
/* 0x0212487C */
char gBgPath_bt_all_pn13_m_NCLR[] = "/dat/bg/bt_all_pn13_m.NCLR";
/* 0x02124898 */
char gBgPath_bt_all_pn14_m_NCLR[] = "/dat/bg/bt_all_pn14_m.NCLR";
/* 0x021248B4 */
char gBgPath_bt_all_pn15_m_NCLR[] = "/dat/bg/bt_all_pn15_m.NCLR";
/* 0x021248D0 */
char gBgPath_t_jftaiken_b3_NCGR[] = "/dat/bg/t_jftaiken_b3.NCGR";
/* 0x021248EC */
char gBgPath_bt_all_pn16_m_NCLR[] = "/dat/bg/bt_all_pn16_m.NCLR";
/* 0x02124908 */
char gBgPath_bt_all_pn17_m_NCLR[] = "/dat/bg/bt_all_pn17_m.NCLR";
/* 0x02124924 */
char gBgPath_bt_all_pn18_m_NCLR[] = "/dat/bg/bt_all_pn18_m.NCLR";
/* 0x02124940 */
char gBgPath_bt_all_pn19_m_NCLR[] = "/dat/bg/bt_all_pn19_m.NCLR";
/* 0x0212495C */
char gBgPath_t_jftaiken_b3_NSCR[] = "/dat/bg/t_jftaiken_b3.NSCR";
/* 0x02124978 */
char gBgPath_bt_all_pn20_m_NCLR[] = "/dat/bg/bt_all_pn20_m.NCLR";
/* 0x02124994 */
char gBgPath_bt_all_pn21_m_NCLR[] = "/dat/bg/bt_all_pn21_m.NCLR";
/* 0x021249B0 */
char gBgPath_bt_all_pn22_m_NCLR[] = "/dat/bg/bt_all_pn22_m.NCLR";
/* 0x021249CC */
char gBgPath_bt_all_pn23_m_NCLR[] = "/dat/bg/bt_all_pn23_m.NCLR";
/* 0x021249E8 */
char gBgPath_bt_all_pn24_m_NCLR[] = "/dat/bg/bt_all_pn24_m.NCLR";
/* 0x02124A04 */
char gBgPath_bt_all_pn25_m_NCLR[] = "/dat/bg/bt_all_pn25_m.NCLR";
/* 0x02124A20 */
char gBgPath_bt_all_pn26_m_NCLR[] = "/dat/bg/bt_all_pn26_m.NCLR";
/* 0x02124A3C */
char gBgPath_bt_all_pn27_m_NCLR[] = "/dat/bg/bt_all_pn27_m.NCLR";
/* 0x02124A58 */
char gBgPath_bt_all_pn28_m_NCLR[] = "/dat/bg/bt_all_pn28_m.NCLR";
/* 0x02124A74 */
char gBgPath_bt_all_pn29_m_NCLR[] = "/dat/bg/bt_all_pn29_m.NCLR";
/* 0x02124A90 */
char gBgPath_bt_all_pn30_m_NCLR[] = "/dat/bg/bt_all_pn30_m.NCLR";
/* 0x02124AAC */
char gBgPath_bt_all_pn31_m_NCLR[] = "/dat/bg/bt_all_pn31_m.NCLR";
/* 0x02124AC8 */
char gBgPath_bt_all_pn32_m_NCLR[] = "/dat/bg/bt_all_pn32_m.NCLR";
/* 0x02124AE4 */
char gBgPath_t_00taiken_a1_NCLR[] = "/dat/bg/t_00taiken_a1.NCLR";
/* 0x02124B00 */
char gBgPath_t_00taiken_a1_NCGR[] = "/dat/bg/t_00taiken_a1.NCGR";
/* 0x02124B1C */
char gBgPath_t_00taiken_a1_NSCR[] = "/dat/bg/t_00taiken_a1.NSCR";
/* 0x02124B38 */
char gBgPath_t_00taiken_b1_NCLR[] = "/dat/bg/t_00taiken_b1.NCLR";
/* 0x02124B54 */
char gBgPath_t_jftaiken_a3_NCLR[] = "/dat/bg/t_jftaiken_a3.NCLR";
/* 0x02124B70 */
char gBgPath_t_00taiken_b1_NCGR[] = "/dat/bg/t_00taiken_b1.NCGR";
/* 0x02124B8C */
char gBgPath_bt_exp_pn00_m_NCLR[] = "/dat/bg/bt_exp_pn00_m.NCLR";
/* 0x02124BA8 */
char gBgPath_bt_exp_pn01_m_NCLR[] = "/dat/bg/bt_exp_pn01_m.NCLR";
/* 0x02124BC4 */
char gBgPath_t_jftaiken_a3_NCGR[] = "/dat/bg/t_jftaiken_a3.NCGR";
/* 0x02124BE0 */
char gBgPath_bt_exp_pn01_m_NCLR_2[] = "/dat/bg/bt_exp_pn01_m.NCLR";
/* 0x02124BFC */
char gBgPath_bt_all_pn01_m_NCLR[] = "/dat/bg/bt_all_pn01_m.NCLR";
/* 0x02124C18 */
char gBgPath_bt_all_pn02_m_NCLR[] = "/dat/bg/bt_all_pn02_m.NCLR";
/* 0x02124C34 */
char gBgPath_bt_all_pn03_m_NCLR[] = "/dat/bg/bt_all_pn03_m.NCLR";
/* 0x02124C50 */
char gBgPath_t_jftaiken_a3_NSCR[] = "/dat/bg/t_jftaiken_a3.NSCR";
/* 0x02124C6C */
char gBgPath_t_00taiken_b1_NSCR[] = "/dat/bg/t_00taiken_b1.NSCR";

/* palette, characters, screen */
/* 0x02118320 */
char *const gBgFiles_177[3] = { gBgPath_m_bg00_1_NCLR, gBgPath_m_bg00_NCGR_2, gBgPath_m_bg00_NSCR };
/* 0x0211832C */
char *const gBgFiles_106[3] = { gBgPath_m_bg04_NCLR, gBgPath_m_bg04_NCGR_3, gBgPath_m_bg04_NSCR };
/* 0x02118338 */
char *const gBgFiles_162[3] = { gBgPath_df_win00_NCLR, gBgPath_df_win00_1_NCGR_2, gBgPath_df_win00_1_NSCR };
/* 0x02118344 */
char *const gBgFiles_264[3] = { gBgPath_ec_bg02_NCLR, gBgPath_ec_bg02_NCGR, gBgPath_ec_bg02_NSCR };
/* 0x02118350 */
char *const gBgFiles_196[3] = { gBgPath_m_win_01_NCLR_2, gBgPath_m_win_hc_m_NCGR, gBgPath_m_win_hc_NSCR_2 };
/* 0x0211835C */
char *const gBgFiles_254[3] = { gBgPath_t_charaall_NCLR, gBgPath_t_charaall_NCGR, gBgPath_t_charaall_NSCR };
/* 0x02118368 */
char *const gBgFiles_089[3] = { gBgPath_m_bg02_NCLR_2, gBgPath_m_bg02_NCGR_4, gBgPath_m_bg02_NSCR_3 };
/* 0x02118374 */
char *const gBgFiles_190[3] = { gBgPath_bt_nw_wa_NCLR, gBgPath_bt_nw_wa_NCGR, gBgPath_bt_nw_wa_NSCR };
/* 0x02118380 */
char *const gBgFiles_014[3] = { gBgPath_bt_me_bak_m_NCLR, gBgPath_bt_me_bak_NCGR_2, gBgPath_bt_me_bak_NSCR_2 };
/* 0x0211838C */
char *const gBgFiles_215[3] = { gBgPath_mt_mchbg05_NCLR, gBgPath_mt_mchbg05_NCGR, gBgPath_mt_mchbg05_NSCR };
/* 0x02118398 */
char *const gBgFiles_068[3] = { gBgPath_bt_all_pn22_m_NCLR, gBgPath_bt_all_pn22_NCGR_2, gBgPath_bt_all_pn22_NSCR_2 };
/* 0x021183A4 */
char *const gBgFiles_108[3] = { gBgPath_m_bg04_02_NCLR, gBgPath_m_bg04_NCGR, gBgPath_m_bg04_NSCR_2 };
/* 0x021183B0 */
char *const gBgFiles_037[3] = { gBgPath_bt_all_pn07_NCLR, gBgPath_bt_all_pn07_NCGR, gBgPath_bt_all_pn07_NSCR };
/* 0x021183BC */
char *const gBgFiles_092[3] = { gBgPath_m_bg02_NCLR_3, gBgPath_m_bg02_NCGR_5, gBgPath_m_bg02_NSCR_4 };
/* 0x021183C8 */
char *const gBgFiles_210[3] = { gBgPath_mt_mchbg00_NCLR, gBgPath_mt_mchbg00_NCGR, gBgPath_mt_mchbg00_NSCR };
/* 0x021183D4 */
char *const gBgFiles_133[3] = { gBgPath_m_win00_m_NCLR, gBgPath_m_win00_m_NCGR, gBgPath_m_win00_NSCR_2 };
/* 0x021183E0 */
char *const gBgFiles_164[3] = { gBgPath_df_win00_2_NCLR, gBgPath_df_win00_2_NCGR, gBgPath_df_win00_2_NSCR };
/* 0x021183EC */
char *const gBgFiles_267[3] = { gBgPath_wmap_NCLR, gBgPath_wmap_NCGR, gBgPath_wmap_NSCR };
/* 0x021183F8 */
char *const gBgFiles_209[3] = { gBgPath_mt_mchbg_m_NCLR, gBgPath_mt_mchbg_NCGR_2, gBgPath_mt_mchbg_NSCR_2 };
/* 0x02118404 */
char *const gBgFiles_178[3] = { gBgPath_mshpd_NCLR, gBgPath_mshpd_NCGR, gBgPath_mshpd_NSCR };
/* 0x02118410 */
char *const gBgFiles_112[3] = { gBgPath_m_labo_bg_m_NCLR_2, gBgPath_m_farm_bg_m_NCGR, gBgPath_m_farm_bg_NSCR_2 };
/* 0x0211841C */
char *const gBgFiles_082[3] = { gBgPath_bt_all_pn29_m_NCLR, gBgPath_bt_all_pn29_NCGR_2, gBgPath_bt_all_pn29_NSCR_2 };
/* 0x02118428 */
char *const gBgFiles_279[3] = { gBgPath_t_jftaiken_a3_NCLR, gBgPath_t_jftaiken_a3_NCGR, gBgPath_t_jftaiken_a3_NSCR };
/* 0x02118434 */
char *const gBgFiles_086[3] = { gBgPath_bt_all_pn31_m_NCLR, gBgPath_bt_all_pn31_NCGR_2, gBgPath_bt_all_pn31_NSCR_2 };
/* 0x02118440 */
char *const gBgFiles_134[3] = { gBgPath_mtm_st_NCLR, gBgPath_mtm_st00_NCGR, gBgPath_mtm_st00_NSCR };
/* 0x0211844C */
char *const gBgFiles_266[3] = { gBgPath_ec_bgd01_NCLR, gBgPath_ec_bgd01_NCGR, gBgPath_ec_bgd01_NSCR };
/* 0x02118458 */
char *const gBgFiles_119[3] = { gBgPath_m_bg05_1_NCLR, gBgPath_m_bg05_NCGR_2, gBgPath_m_bg05_NSCR_3 };
/* 0x02118464 */
char *const gBgFiles_271[3] = { gBgPath_w_qa_m_NCLR, gBgPath_w_qa_NCGR_2, gBgPath_w_qa_NSCR };
/* 0x02118470 */
char *const gBgFiles_283[3] = { gBgPath_t_00taiken_b1_NCLR, gBgPath_t_00taiken_b1_NCGR, gBgPath_t_00taiken_b1_NSCR };
/* 0x0211847C */
char *const gBgFiles_102[3] = { gBgPath_m_win03_NCLR, gBgPath_m_win03_NCGR_2, gBgPath_m_win03_NSCR };
/* 0x02118488 */
char *const gBgFiles_054[3] = { gBgPath_bt_all_pn15_m_NCLR, gBgPath_bt_all_pn15_NCGR_2, gBgPath_bt_all_pn15_NSCR_2 };
/* 0x02118494 */
char *const gBgFiles_236[3] = { gBgPath_sp_nm_00_NCLR_7, gBgPath_sp_nm_06_NCGR, gBgPath_sp_nm_06_NSCR };
/* 0x021184A0 */
char *const gBgFiles_263[3] = { gBgPath_ec_bg01_m_NCLR, gBgPath_ec_bg01_m_NCGR, gBgPath_ec_bg01_m_NSCR };
/* 0x021184AC */
char *const gBgFiles_247[3] = { gBgPath_t_copyr_bd_NCLR, gBgPath_t_copyr_bd_NCGR, gBgPath_t_copyr_bd_NSCR };
/* 0x021184B8 */
char *const gBgFiles_180[3] = { gBgPath_mshp00_NCLR, gBgPath_mshp00_NCGR_2, gBgPath_mshp00_NSCR };
/* 0x021184C4 */
char *const gBgFiles_120[3] = { gBgPath_m_bg05_1m_NCLR, gBgPath_m_bg05_NCGR, gBgPath_m_bg05_NSCR_4 };
/* 0x021184D0 */
char *const gBgFiles_242[3] = { gBgPath_sp_nm_00_NCLR_13, gBgPath_sp_nm_12_NCGR, gBgPath_sp_nm_12_NSCR };
/* 0x021184DC */
char *const gBgFiles_105[3] = { gBgPath_m_win03d_m_NCLR, gBgPath_m_win03d_NCGR, gBgPath_m_win03d_NSCR_2 };
/* 0x021184E8 */
char *const gBgFiles_216[3] = { gBgPath_mt_mchbg06_NCLR, gBgPath_mt_mchbg06_NCGR, gBgPath_mt_mchbg06_NSCR };
/* 0x021184F4 */
char *const gBgFiles_165[3] = { gBgPath_df_win03_NCLR, gBgPath_df_win03_NCGR, gBgPath_df_win03_NSCR };
/* 0x02118500 */
char *const gBgFiles_079[3] = { gBgPath_bt_all_pn28_NCLR, gBgPath_bt_all_pn28_NCGR, gBgPath_bt_all_pn28_NSCR };
/* 0x0211850C */
char *const gBgFiles_214[3] = { gBgPath_mt_mchbg04_NCLR, gBgPath_mt_mchbg04_NCGR, gBgPath_mt_mchbg04_NSCR };
/* 0x02118518 */
char *const gBgFiles_141[3] = { gBgPath_mtmd_jou_m_NCLR, gBgPath_mtm_jou00_NCGR_2, gBgPath_mtmd_jou00_NSCR_2 };
/* 0x02118524 */
char *const gBgFiles_109[3] = { gBgPath_m_labo_bg_NCLR, gBgPath_m_labo_bg_NCGR, gBgPath_m_labo_bg_NSCR };
/* 0x02118530 */
char *const gBgFiles_033[3] = { gBgPath_bt_all_pn05_NCLR, gBgPath_bt_all_pn05_NCGR, gBgPath_bt_all_pn05_NSCR };
/* 0x0211853C */
char *const gBgFiles_276[3] = { gBgPath_t_kk00logo_m_NCLR, gBgPath_t_kk00logo_m_NCGR, gBgPath_t_kk00logo_m_NSCR };
/* 0x02118548 */
char *const gBgFiles_085[3] = { gBgPath_bt_all_pn31_NCLR, gBgPath_bt_all_pn31_NCGR, gBgPath_bt_all_pn31_NSCR };
/* 0x02118554 */
char *const gBgFiles_150[3] = { gBgPath_dfke_bg_NCLR, gBgPath_dfke_bg_NCGR, gBgPath_dfke_bg_NSCR };
/* 0x02118560 */
char *const gBgFiles_041[3] = { gBgPath_bt_all_pn09_NCLR, gBgPath_bt_all_pn09_NCGR, gBgPath_bt_all_pn09_NSCR };
/* 0x0211856C */
char *const gBgFiles_006[3] = { gBgPath_b_win02_m_NCLR_2, gBgPath_b_win02a_NCGR_2, gBgPath_b_win02a_NSCR_2 };
/* 0x02118578 */
char *const gBgFiles_040[3] = { gBgPath_bt_all_pn08_m_NCLR, gBgPath_bt_all_pn08_NCGR_2, gBgPath_bt_all_pn08_NSCR_2 };
/* 0x02118584 */
char *const gBgFiles_249[3] = { gBgPath_t_copyrbg_NCLR, gBgPath_t_copyrbg_NCGR, gBgPath_t_copyrbg_NSCR };
/* 0x02118590 */
char *const gBgFiles_245[3] = { gBgPath_sp_nm_00_NCLR_16, gBgPath_sp_nm_15_NCGR, gBgPath_sp_nm_15_NSCR };
/* 0x0211859C */
char *const gBgFiles_132[3] = { gBgPath_m_win00_NCLR, gBgPath_m_win00_NCGR, gBgPath_m_win00_NSCR };
/* 0x021185A8 */
char *const gBgFiles_038[3] = { gBgPath_bt_all_pn07_m_NCLR, gBgPath_bt_all_pn07_NCGR_2, gBgPath_bt_all_pn07_NSCR_2 };
/* 0x021185B4 */
char *const gBgFiles_003[3] = { gBgPath_b_win02_NCLR_2, gBgPath_b_win02_NCGR, gBgPath_b_win02_NSCR_2 };
/* 0x021185C0 */
char *const gBgFiles_111[3] = { gBgPath_m_labo_bg_NCLR_2, gBgPath_m_farm_bg_NCGR, gBgPath_m_farm_bg_NSCR };
/* 0x021185CC */
char *const gBgFiles_135[3] = { gBgPath_mtm_st_m_NCLR, gBgPath_mtm_st00_NCGR_2, gBgPath_mtm_st00_NSCR_2 };
/* 0x021185D8 */
char *const gBgFiles_159[3] = { gBgPath_df_win01d_NCLR, gBgPath_df_win01d_NCGR, gBgPath_df_win01d_NSCR };
/* 0x021185E4 */
char *const gBgFiles_261[3] = { gBgPath_m_bg02df_NCLR, gBgPath_m_bg02df_NCGR, gBgPath_m_bg02df_NSCR };
/* 0x021185F0 */
char *const gBgFiles_166[3] = { gBgPath_df_mojisita_NCLR, gBgPath_df_mojisita_NCGR, gBgPath_df_mojisita_NSCR };
/* 0x021185FC */
char *const gBgFiles_188[3] = { gBgPath_mtsin_bg02_NCLR, gBgPath_mtsin_bg02_NCGR, gBgPath_mtsin_bg02_NSCR };
/* 0x02118608 */
char *const gBgFiles_149[3] = { gBgPath_df_bg01_NCLR, gBgPath_df_bg01_NCGR, gBgPath_df_bg01_NSCR };
/* 0x02118614 */
char *const gBgFiles_026[3] = { gBgPath_bt_all_pn01_m_NCLR, gBgPath_bt_all_pn01_NCGR_2, gBgPath_bt_all_pn01_NSCR_2 };
/* 0x02118620 */
char *const gBgFiles_170[3] = { gBgPath_w_dbg_NCLR, gBgPath_w_dbg_NCGR, gBgPath_w_dbg_NSCR };
/* 0x0211862C */
char *const gBgFiles_062[3] = { gBgPath_bt_all_pn19_m_NCLR, gBgPath_bt_all_pn19_NCGR_2, gBgPath_bt_all_pn19_NSCR_2 };
/* 0x02118638 */
char *const gBgFiles_099[3] = { gBgPath_m_win_01_NCLR_3, gBgPath_m_win_01_NCGR, gBgPath_m_win_NSCR };
/* 0x02118644 */
char *const gBgFiles_116[3] = { gBgPath_mqs_bg_m_NCLR, gBgPath_mqs_bg_m_NCGR, gBgPath_mqs_bg_NSCR_2 };
/* 0x02118650 */
char *const gBgFiles_262[3] = { gBgPath_ec_bg01_NCLR, gBgPath_ec_bg01_NCGR, gBgPath_ec_bg01_NSCR };
/* 0x0211865C */
char *const gBgFiles_131[3] = { gBgPath_m_snka_m_NCLR, gBgPath_m_snka_NCGR, gBgPath_m_snka_NSCR_2 };
/* 0x02118668 */
char *const gBgFiles_237[3] = { gBgPath_sp_nm_00_NCLR_11, gBgPath_sp_nm_07_NCGR, gBgPath_sp_nm_07_NSCR };
/* 0x02118674 */
char *const gBgFiles_202[3] = { gBgPath_mtsin_bt01_m_NCLR, gBgPath_mtsin_bt01_m_NCGR, gBgPath_mtsin_bt01_m_NSCR };
/* 0x02118680 */
char *const gBgFiles_017[3] = { gBgPath_bt_ndm_pn_NCLR, gBgPath_bt_ndm_pn_NCGR, gBgPath_bt_ndm_pn_NSCR };
/* 0x0211868C */
char *const gBgFiles_269[3] = { gBgPath_fmap_bg_m_NCLR, gBgPath_fmap_bg_NCGR_2, gBgPath_fmap_bg_NSCR_2 };
/* 0x02118698 */
char *const gBgFiles_275[3] = { gBgPath_t_kk00logo_NCLR, gBgPath_t_kk00logo_NCGR, gBgPath_t_kk00logo_NSCR };
/* 0x021186A4 */
char *const gBgFiles_029[3] = { gBgPath_bt_all_pn03_NCLR, gBgPath_bt_all_pn03_NCGR, gBgPath_bt_all_pn03_NSCR };
/* 0x021186B0 */
char *const gBgFiles_157[3] = { gBgPath_df_win02_NCLR_2, gBgPath_df_win02_NCGR, gBgPath_df_win02_NSCR };
/* 0x021186BC */
char *const gBgFiles_255[3] = { gBgPath_t_charaall_m_NCLR, gBgPath_t_charaall_m_NCGR, gBgPath_t_charaall_m_NSCR };
/* 0x021186C8 */
char *const gBgFiles_027[3] = { gBgPath_bt_all_pn02_NCLR, gBgPath_bt_all_pn02_NCGR, gBgPath_bt_all_pn02_NSCR };
/* 0x021186D4 */
char *const gBgFiles_147[3] = { gBgPath_df_win_NCLR_2, gBgPath_df_win_s_NCGR, gBgPath_df_win_s_NSCR };
/* 0x021186E0 */
char *const gBgFiles_083[3] = { gBgPath_bt_all_pn30_NCLR, gBgPath_bt_all_pn30_NCGR, gBgPath_bt_all_pn30_NSCR };
/* 0x021186EC */
char *const gBgFiles_278[3] = { gBgPath_t_kk01text_m_NCLR, gBgPath_t_kk01text_m_NCGR, gBgPath_t_kk01text_m_NSCR };
/* 0x021186F8 */
char *const gBgFiles_065[3] = { gBgPath_bt_all_pn21_NCLR, gBgPath_bt_all_pn21_NCGR, gBgPath_bt_all_pn21_NSCR };
/* 0x02118704 */
char *const gBgFiles_208[3] = { gBgPath_mt_mchbg_NCLR, gBgPath_mt_mchbg_NCGR, gBgPath_mt_mchbg_NSCR };
/* 0x02118710 */
char *const gBgFiles_069[3] = { gBgPath_bt_all_pn23_NCLR, gBgPath_bt_all_pn23_NCGR, gBgPath_bt_all_pn23_NSCR };
/* 0x0211871C */
char *const gBgFiles_000[3] = { gBgPath_b_dwaku_NCLR, gBgPath_b_dwaku_NCGR, gBgPath_b_dwaku_NSCR };
/* 0x02118728 */
char *const gBgFiles_067[3] = { gBgPath_bt_all_pn22_NCLR, gBgPath_bt_all_pn22_NCGR, gBgPath_bt_all_pn22_NSCR };
/* 0x02118734 */
char *const gBgFiles_284[3] = { gBgPath_t_kk_rp_NCLR, gBgPath_t_kk_rp_NCGR, gBgPath_t_kk_rp_NSCR };
/* 0x02118740 */
char *const gBgFiles_186[3] = { gBgPath_mtsin_bg00_NCLR, gBgPath_mtsin_bg00_NCGR, gBgPath_mtsin_bg00_NSCR };
/* 0x0211874C */
char *const gBgFiles_100[3] = { gBgPath_m_win02_NCLR, gBgPath_m_win02_NCGR_2, gBgPath_m_win02_NSCR };
/* 0x02118758 */
char *const gBgFiles_076[3] = { gBgPath_bt_all_pn26_m_NCLR, gBgPath_bt_all_pn26_NCGR_2, gBgPath_bt_all_pn26_NSCR_2 };
/* 0x02118764 */
char *const gBgFiles_195[3] = { gBgPath_m_win_00_NCLR_3, gBgPath_m_win_hc_NCGR, gBgPath_m_win_hc_NSCR };
/* 0x02118770 */
char *const gBgFiles_066[3] = { gBgPath_bt_all_pn21_m_NCLR, gBgPath_bt_all_pn21_NCGR_2, gBgPath_bt_all_pn21_NSCR_2 };
/* 0x0211877C */
char *const gBgFiles_144[3] = { gBgPath_df_win02_NCLR, gBgPath_mfm_bg00_NCGR, gBgPath_mfm_bg00_NSCR };
/* 0x02118788 */
char *const gBgFiles_023[3] = { gBgPath_bt_exp_pn01_NCLR_2, gBgPath_bt_lvup_pn_NCGR, gBgPath_bt_lvup_pn_NSCR };
/* 0x02118794 */
char *const gBgFiles_183[3] = { gBgPath_mshp00d_1_NCLR, gBgPath_mshp00d_1_NCGR, gBgPath_mshp00d_1_NSCR };
/* 0x021187A0 */
char *const gBgFiles_104[3] = { gBgPath_m_win03d_NCLR, gBgPath_m_win03d_NCGR_2, gBgPath_m_win03d_NSCR };
/* 0x021187AC */
char *const gBgFiles_265[3] = { gBgPath_ec_bg02_m_NCLR, gBgPath_ec_bg02_m_NCGR, gBgPath_ec_bg02_m_NSCR };
/* 0x021187B8 */
char *const gBgFiles_232[3] = { gBgPath_sp_nm_00_NCLR_3, gBgPath_sp_nm_02_NCGR, gBgPath_sp_nm_02_NSCR };
/* 0x021187C4 */
char *const gBgFiles_243[3] = { gBgPath_sp_nm_00_NCLR_14, gBgPath_sp_nm_13_NCGR, gBgPath_sp_nm_13_NSCR };
/* 0x021187D0 */
char *const gBgFiles_022[3] = { gBgPath_bt_exp_pn01_m_NCLR, gBgPath_bt_exp_pn01_NCGR_2, gBgPath_bt_exp_pn01_NSCR_2 };
/* 0x021187DC */
char *const gBgFiles_213[3] = { gBgPath_mt_mchbg03_NCLR, gBgPath_mt_mchbg03_NCGR, gBgPath_mt_mchbg03_NSCR };
/* 0x021187E8 */
char *const gBgFiles_250[3] = { gBgPath_t_bg00_NCLR, gBgPath_t_bg00_NCGR, gBgPath_t_bg00_NSCR };
/* 0x021187F4 */
char *const gBgFiles_146[3] = { gBgPath_df_win_m_NCLR, gBgPath_df_win_m_NCGR, gBgPath_df_win_NSCR };
/* 0x02118800 */
char *const gBgFiles_093[3] = { gBgPath_m_bg02_01_NCLR_2, gBgPath_m_bg02_NCGR, gBgPath_m_bg02_NSCR };
/* 0x0211880C */
char *const gBgFiles_198[3] = { gBgPath_mtsin_bg_n_m_NCLR, gBgPath_mtsin_bg_n_NCGR_2, gBgPath_mtsin_bg_n_NSCR_2 };
/* 0x02118818 */
char *const gBgFiles_137[3] = { gBgPath_mtm_top_m_NCLR, gBgPath_mtm_st00d_NCGR_2, gBgPath_mtm_st00d_NSCR_2 };
/* 0x02118824 */
char *const gBgFiles_071[3] = { gBgPath_bt_all_pn24_NCLR, gBgPath_bt_all_pn24_NCGR, gBgPath_bt_all_pn24_NSCR };
/* 0x02118830 */
char *const gBgFiles_220[3] = { gBgPath_rnkup01_NCLR, gBgPath_rnkup01_NCGR, gBgPath_rnkup01_NSCR_2 };
/* 0x0211883C */
char *const gBgFiles_223[3] = { gBgPath_rnkup02_m_NCLR, gBgPath_rnkup02_NCGR_2, gBgPath_rnkup02_NSCR_2 };
/* 0x02118848 */
char *const gBgFiles_030[3] = { gBgPath_bt_all_pn03_m_NCLR, gBgPath_bt_all_pn03_NCGR_2, gBgPath_bt_all_pn03_NSCR_2 };
/* 0x02118854 */
char *const gBgFiles_155[3] = { gBgPath_df_win00_NCLR_2, gBgPath_df_win00_NCGR, gBgPath_df_win00_NSCR };
/* 0x02118860 */
char *const gBgFiles_009[3] = { gBgPath_bt_wrn_a_NCLR, gBgPath_bt_wrn_a_NCGR, gBgPath_bt_wrn_a_NSCR };
/* 0x0211886C */
char *const gBgFiles_151[3] = { gBgPath_df_w00_NCLR, gBgPath_df_w00_NCGR_2, gBgPath_df_w00_NSCR };
/* 0x02118878 */
char *const gBgFiles_025[3] = { gBgPath_bt_all_pn01_NCLR, gBgPath_bt_all_pn01_NCGR, gBgPath_bt_all_pn01_NSCR };
/* 0x02118884 */
char *const gBgFiles_218[3] = { gBgPath_rnkup00_NCLR, gBgPath_rnkup00_NCGR, gBgPath_rnkup00_NSCR };
/* 0x02118890 */
char *const gBgFiles_096[3] = { gBgPath_md_flame00_NCLR_3, gBgPath_md_flame00_NCGR_3, gBgPath_md_flame00_NSCR_3 };
/* 0x0211889C */
char *const gBgFiles_048[3] = { gBgPath_bt_all_pn12_m_NCLR, gBgPath_bt_all_pn12_NCGR_2, gBgPath_bt_all_pn12_NSCR_2 };
/* 0x021188A8 */
char *const gBgFiles_235[3] = { gBgPath_sp_nm_00_NCLR_6, gBgPath_sp_nm_05_NCGR, gBgPath_sp_nm_05_NSCR };
/* 0x021188B4 */
char *const gBgFiles_046[3] = { gBgPath_bt_all_pn11_m_NCLR, gBgPath_bt_all_pn11_NCGR_2, gBgPath_bt_all_pn11_NSCR_2 };
/* 0x021188C0 */
char *const gBgFiles_203[3] = { gBgPath_m_bg03_NCLR, gBgPath_m_bg03_NCGR, gBgPath_m_bg03_NSCR };
/* 0x021188CC */
char *const gBgFiles_239[3] = { gBgPath_sp_nm_00_NCLR_9, gBgPath_sp_nm_09_NCGR, gBgPath_sp_nm_09_NSCR };
/* 0x021188D8 */
char *const gBgFiles_282[3] = { gBgPath_t_00taiken_a1_NCLR, gBgPath_t_00taiken_a1_NCGR, gBgPath_t_00taiken_a1_NSCR };
/* 0x021188E4 */
char *const gBgFiles_246[3] = { gBgPath_t_copyr_bn_NCLR, gBgPath_t_copyr_bn_NCGR, gBgPath_t_copyr_bn_NSCR };
/* 0x021188F0 */
char *const gBgFiles_179[3] = { gBgPath_mshpd_m_NCLR, gBgPath_mshpd_NCGR_2, gBgPath_mshpd_NSCR_2 };
/* 0x021188FC */
char *const gBgFiles_107[3] = { gBgPath_m_bg04_01_NCLR, gBgPath_m_bg04_NCGR_2, gBgPath_m_bg04_NSCR_3 };
/* 0x02118908 */
char *const gBgFiles_057[3] = { gBgPath_bt_all_pn17_NCLR, gBgPath_bt_all_pn17_NCGR, gBgPath_bt_all_pn17_NSCR };
/* 0x02118914 */
char *const gBgFiles_172[3] = { gBgPath_mes_hlp_NCLR, gBgPath_mes_hlp_NCGR, gBgPath_mes_hlp_NSCR };
/* 0x02118920 */
char *const gBgFiles_225[3] = { gBgPath_rnkup03_m_NCLR, gBgPath_rnkup03_NCGR_2, gBgPath_rnkup03_NSCR };
/* 0x0211892C */
char *const gBgFiles_059[3] = { gBgPath_bt_all_pn18_NCLR, gBgPath_bt_all_pn18_NCGR, gBgPath_bt_all_pn18_NSCR };
/* 0x02118938 */
char *const gBgFiles_077[3] = { gBgPath_bt_all_pn27_NCLR, gBgPath_bt_all_pn27_NCGR, gBgPath_bt_all_pn27_NSCR };
/* 0x02118944 */
char *const gBgFiles_055[3] = { gBgPath_bt_all_pn16_NCLR, gBgPath_bt_all_pn16_NCGR, gBgPath_bt_all_pn16_NSCR };
/* 0x02118950 */
char *const gBgFiles_277[3] = { gBgPath_t_kk01text_NCLR, gBgPath_t_kk01text_NCGR, gBgPath_t_kk01text_NSCR };
/* 0x0211895C */
char *const gBgFiles_226[3] = { gBgPath_rnkup04_NCLR, gBgPath_rnkup04_NCGR, gBgPath_rnkup04_NSCR_2 };
/* 0x02118968 */
char *const gBgFiles_257[3] = { gBgPath_t_menubg_m_NCLR, gBgPath_t_menubg_NCGR, gBgPath_t_menubg_NSCR };
/* 0x02118974 */
char *const gBgFiles_052[3] = { gBgPath_bt_all_pn14_m_NCLR, gBgPath_bt_all_pn14_NCGR_2, gBgPath_bt_all_pn14_NSCR_2 };
/* 0x02118980 */
char *const gBgFiles_256[3] = { gBgPath_t_menubg_NCLR, gBgPath_t_menubg_NCGR_2, gBgPath_t_menubg_NSCR_2 };
/* 0x0211898C */
char *const gBgFiles_013[3] = { gBgPath_bt_me_bak_NCLR, gBgPath_bt_me_bak_NCGR, gBgPath_bt_me_bak_NSCR };
/* 0x02118998 */
char *const gBgFiles_169[3] = { gBgPath_w_qa01_m_NCLR, gBgPath_w_qa01_NCGR, gBgPath_w_qa01_NSCR };
/* 0x021189A4 */
char *const gBgFiles_117[3] = { gBgPath_m_bg05_NCLR, gBgPath_m_bg05_NCGR_3, gBgPath_m_bg05_NSCR_2 };
/* 0x021189B0 */
char *const gBgFiles_152[3] = { gBgPath_df_w00_m_NCLR, gBgPath_df_w00_NCGR, gBgPath_df_w00_NSCR_2 };
/* 0x021189BC */
char *const gBgFiles_081[3] = { gBgPath_bt_all_pn29_NCLR, gBgPath_bt_all_pn29_NCGR, gBgPath_bt_all_pn29_NSCR };
/* 0x021189C8 */
char *const gBgFiles_160[3] = { gBgPath_df_win02d_NCLR, gBgPath_df_win02d_NCGR_2, gBgPath_df_win02d_NSCR };
/* 0x021189D4 */
char *const gBgFiles_034[3] = { gBgPath_bt_all_pn05_m_NCLR, gBgPath_bt_all_pn05_NCGR_2, gBgPath_bt_all_pn05_NSCR_2 };
/* 0x021189E0 */
char *const gBgFiles_090[3] = { gBgPath_m_bg02_01_NCLR, gBgPath_m_bg02_NCGR_3, gBgPath_m_bg02_NSCR_2 };
/* 0x021189EC */
char *const gBgFiles_143[3] = { gBgPath_mtmd_jou_m_NCLR_2, gBgPath_md_flame00_NCGR_8, gBgPath_md_flame00_NSCR_8 };
/* 0x021189F8 */
char *const gBgFiles_228[3] = { gBgPath_op_us_dt00_NCLR, gBgPath_op_us_dt00_NCGR, gBgPath_op_us_dt00_NSCR };
/* 0x02118A04 */
char *const gBgFiles_002[3] = { gBgPath_b_dwaku_NCLR_2, gBgPath_b_hani01_NCGR, gBgPath_b_hani01_NSCR };
/* 0x02118A10 */
char *const gBgFiles_130[3] = { gBgPath_m_snka_NCLR, gBgPath_m_snka_NCGR_2, gBgPath_m_snka_NSCR };
/* 0x02118A1C */
char *const gBgFiles_229[3] = { gBgPath_op_us_dt01_NCLR, gBgPath_op_us_dt01_NCGR, gBgPath_op_us_dt01_NSCR };
/* 0x02118A28 */
char *const gBgFiles_201[3] = { gBgPath_mtsin_bt01_NCLR, gBgPath_mtsin_bt01_NCGR, gBgPath_mtsin_bt01_NSCR };
/* 0x02118A34 */
char *const gBgFiles_024[3] = { gBgPath_bt_exp_pn01_m_NCLR_2, gBgPath_bt_lvup_pn_NCGR_2, gBgPath_bt_lvup_pn_NSCR_2 };
/* 0x02118A40 */
char *const gBgFiles_073[3] = { gBgPath_bt_all_pn25_NCLR, gBgPath_bt_all_pn25_NCGR, gBgPath_bt_all_pn25_NSCR };
/* 0x02118A4C */
char *const gBgFiles_244[3] = { gBgPath_sp_nm_00_NCLR_15, gBgPath_sp_nm_14_NCGR, gBgPath_sp_nm_14_NSCR };
/* 0x02118A58 */
char *const gBgFiles_020[3] = { gBgPath_bt_exp_pn00_m_NCLR, gBgPath_bt_exp_pn00_NCGR_2, gBgPath_bt_exp_pn00_NSCR_2 };
/* 0x02118A64 */
char *const gBgFiles_122[3] = { gBgPath_m_win_2_m_NCLR, gBgPath_m_win_2_m_NCGR, gBgPath_m_win_2_NSCR_2 };
/* 0x02118A70 */
char *const gBgFiles_087[3] = { gBgPath_bt_all_pn32_NCLR, gBgPath_bt_all_pn32_NCGR, gBgPath_bt_all_pn32_NSCR };
/* 0x02118A7C */
char *const gBgFiles_080[3] = { gBgPath_bt_all_pn28_m_NCLR, gBgPath_bt_all_pn28_NCGR_2, gBgPath_bt_all_pn28_NSCR_2 };
/* 0x02118A88 */
char *const gBgFiles_211[3] = { gBgPath_mt_mchbg01_NCLR, gBgPath_mt_mchbg01_NCGR, gBgPath_mt_mchbg01_NSCR };
/* 0x02118A94 */
char *const gBgFiles_074[3] = { gBgPath_bt_all_pn25_m_NCLR, gBgPath_bt_all_pn25_NCGR_2, gBgPath_bt_all_pn25_NSCR_2 };
/* 0x02118AA0 */
char *const gBgFiles_192[3] = { gBgPath_md_flame01_NCLR_2, gBgPath_md_flame_n_NCGR_2, gBgPath_md_flame_n_NSCR_2 };
/* 0x02118AAC */
char *const gBgFiles_199[3] = { gBgPath_mtsin_bt00_NCLR, gBgPath_mtsin_bt00_NCGR, gBgPath_mtsin_bt00_NSCR };
/* 0x02118AB8 */
char *const gBgFiles_230[3] = { gBgPath_sp_nm_00_NCLR, gBgPath_sp_nm_00_NCGR, gBgPath_sp_nm_00_NSCR };
/* 0x02118AC4 */
char *const gBgFiles_043[3] = { gBgPath_bt_all_pn10_NCLR, gBgPath_bt_all_pn10_NCGR, gBgPath_bt_all_pn10_NSCR };
/* 0x02118AD0 */
char *const gBgFiles_140[3] = { gBgPath_mtmd_jou_NCLR, gBgPath_mtm_jou00_NCGR, gBgPath_mtmd_jou00_NSCR };
/* 0x02118ADC */
char *const gBgFiles_274[3] = { gBgPath_dm_w_NCLR_2, gBgPath_dm_w_NCGR_2, gBgPath_dm_w_m_NSCR };
/* 0x02118AE8 */
char *const gBgFiles_153[3] = { gBgPath_df_w00d_NCLR, gBgPath_df_w00d_NCGR, gBgPath_df_w00d_NSCR_2 };
/* 0x02118AF4 */
char *const gBgFiles_039[3] = { gBgPath_bt_all_pn08_NCLR, gBgPath_bt_all_pn08_NCGR, gBgPath_bt_all_pn08_NSCR };
/* 0x02118B00 */
char *const gBgFiles_238[3] = { gBgPath_sp_nm_00_NCLR_8, gBgPath_sp_nm_08_NCGR, gBgPath_sp_nm_08_NSCR };
/* 0x02118B0C */
char *const gBgFiles_138[3] = { gBgPath_mtm_top_NCLR_2, gBgPath_md_flame00_NCGR_5, gBgPath_md_flame00_NSCR_5 };
/* 0x02118B18 */
char *const gBgFiles_139[3] = { gBgPath_mtm_top_m_NCLR_2, gBgPath_md_flame00_NCGR_6, gBgPath_md_flame00_NSCR_6 };
/* 0x02118B24 */
char *const gBgFiles_280[3] = { gBgPath_t_jftaiken_b3_NCLR, gBgPath_t_jftaiken_b3_NCGR, gBgPath_t_jftaiken_b3_NSCR };
/* 0x02118B30 */
char *const gBgFiles_114[3] = { gBgPath_m_acs_bg_m_NCLR, gBgPath_m_acs_bg_m_NCGR, gBgPath_m_acs_bg_NSCR_2 };
/* 0x02118B3C */
char *const gBgFiles_200[3] = { gBgPath_mtsin_bt00_m_NCLR, gBgPath_mtsin_bt00_m_NCGR, gBgPath_mtsin_bt00_m_NSCR };
/* 0x02118B48 */
char *const gBgFiles_113[3] = { gBgPath_m_acs_bg_NCLR, gBgPath_m_acs_bg_NCGR, gBgPath_m_acs_bg_NSCR };
/* 0x02118B54 */
char *const gBgFiles_241[3] = { gBgPath_sp_nm_00_NCLR_12, gBgPath_sp_nm_11_NCGR, gBgPath_sp_nm_11_NSCR };
/* 0x02118B60 */
char *const gBgFiles_142[3] = { gBgPath_mtmd_jou_NCLR_2, gBgPath_md_flame00_NCGR_7, gBgPath_md_flame00_NSCR_7 };
/* 0x02118B6C */
char *const gBgFiles_129[3] = { gBgPath_m_bg01_02_NCLR, gBgPath_m_bg01_NCGR_2, gBgPath_m_bg01_NSCR_2 };
/* 0x02118B78 */
char *const gBgFiles_163[3] = { gBgPath_df_win00_m_NCLR, gBgPath_df_win00_1_NCGR, gBgPath_df_win00_1_NSCR_2 };
/* 0x02118B84 */
char *const gBgFiles_012[3] = { gBgPath_bt_rng_box_NCLR, gBgPath_bt_rng_box_NCGR, gBgPath_bt_rng_box_NSCR };
/* 0x02118B90 */
char *const gBgFiles_176[3] = { gBgPath_m_bg00_NCLR, gBgPath_m_bg00_NCGR, gBgPath_m_bg00_NSCR_2 };
/* 0x02118B9C */
char *const gBgFiles_128[3] = { gBgPath_m_bg01_01_NCLR, gBgPath_m_bg01_NCGR_3, gBgPath_m_bg01_NSCR_3 };
/* 0x02118BA8 */
char *const gBgFiles_148[3] = { gBgPath_df_bg00_NCLR, gBgPath_df_bg00_NCGR, gBgPath_df_bg00_NSCR };
/* 0x02118BB4 */
char *const gBgFiles_231[3] = { gBgPath_sp_nm_00_NCLR_2, gBgPath_sp_nm_01_NCGR, gBgPath_sp_nm_01_NSCR };
/* 0x02118BC0 */
char *const gBgFiles_156[3] = { gBgPath_df_win00_m_NCLR_2, gBgPath_df_win00_NCGR_2, gBgPath_df_win00_NSCR_2 };
/* 0x02118BCC */
char *const gBgFiles_126[3] = { gBgPath_m_kaiten_m_NCLR, gBgPath_m_kaiten_NCGR_2, gBgPath_m_kaiten_NSCR_2 };
/* 0x02118BD8 */
char *const gBgFiles_018[3] = { gBgPath_bt_ndm_pn_m_NCLR, gBgPath_bt_ndm_pn_NCGR_2, gBgPath_bt_ndm_pn_NSCR_2 };
/* 0x02118BE4 */
char *const gBgFiles_084[3] = { gBgPath_bt_all_pn30_m_NCLR, gBgPath_bt_all_pn30_NCGR_2, gBgPath_bt_all_pn30_NSCR_2 };
/* 0x02118BF0 */
char *const gBgFiles_187[3] = { gBgPath_mtsin_bg00_m_NCLR, gBgPath_mtsin_bg00_NCGR_2, gBgPath_mtsin_bg00_NSCR_2 };
/* 0x02118BFC */
char *const gBgFiles_004[3] = { gBgPath_b_win02_m_NCLR, gBgPath_b_win02_NCGR_2, gBgPath_b_win02_NSCR };
/* 0x02118C08 */
char *const gBgFiles_097[3] = { gBgPath_md_flame01_NCLR_3, gBgPath_md_flame00_NCGR_4, gBgPath_md_flame00_NSCR_4 };
/* 0x02118C14 */
char *const gBgFiles_233[3] = { gBgPath_sp_nm_00_NCLR_4, gBgPath_sp_nm_03_NCGR, gBgPath_sp_nm_03_NSCR };
/* 0x02118C20 */
char *const gBgFiles_078[3] = { gBgPath_bt_all_pn27_m_NCLR, gBgPath_bt_all_pn27_NCGR_2, gBgPath_bt_all_pn27_NSCR_2 };
/* 0x02118C2C */
char *const gBgFiles_281[3] = { gBgPath_t_kk02end_NCLR, gBgPath_t_kk02end_NCGR, gBgPath_t_kk02end_NSCR };
/* 0x02118C38 */
char *const gBgFiles_015[3] = { gBgPath_bt_hlp_pn_NCLR, gBgPath_bt_hlp_pn_NCGR, gBgPath_bt_hlp_pn_NSCR };
/* 0x02118C44 */
char *const gBgFiles_088[3] = { gBgPath_bt_all_pn32_m_NCLR, gBgPath_bt_all_pn32_NCGR_2, gBgPath_bt_all_pn32_NSCR_2 };
/* 0x02118C50 */
char *const gBgFiles_158[3] = { gBgPath_df_win00d_NCLR, gBgPath_df_win00d_NCGR, gBgPath_df_win00d_NSCR };
/* 0x02118C5C */
char *const gBgFiles_064[3] = { gBgPath_bt_all_pn20_m_NCLR, gBgPath_bt_all_pn20_NCGR_2, gBgPath_bt_all_pn20_NSCR_2 };
/* 0x02118C68 */
char *const gBgFiles_060[3] = { gBgPath_bt_all_pn18_m_NCLR, gBgPath_bt_all_pn18_NCGR_2, gBgPath_bt_all_pn18_NSCR_2 };
/* 0x02118C74 */
char *const gBgFiles_221[3] = { gBgPath_rnkup01_m_NCLR, gBgPath_rnkup01_NCGR_2, gBgPath_rnkup01_NSCR };
/* 0x02118C80 */
char *const gBgFiles_001[3] = { gBgPath_b_hani00_NCLR, gBgPath_b_hani00_NCGR, gBgPath_b_hani00_NSCR };
/* 0x02118C8C */
char *const gBgFiles_219[3] = { gBgPath_rnkup00_m_NCLR, gBgPath_rnkup00_NCGR_2, gBgPath_rnkup00_NSCR_2 };
/* 0x02118C98 */
char *const gBgFiles_145[3] = { gBgPath_df_win_NCLR, gBgPath_df_win_NCGR, gBgPath_df_win_NSCR_2 };
/* 0x02118CA4 */
char *const gBgFiles_193[3] = { gBgPath_m_win_00_NCLR_2, gBgPath_mu_fl_en_NCGR, gBgPath_mu_fl_en_NSCR };
/* 0x02118CB0 */
char *const gBgFiles_184[3] = { gBgPath_mshp01d_0_NCLR, gBgPath_mshp01d_0_NCGR, gBgPath_mshp01d_0_NSCR };
/* 0x02118CBC */
char *const gBgFiles_259[3] = { gBgPath_t_menubg01_m_NCLR, gBgPath_t_menubg01_NCGR_2, gBgPath_t_menubg01_NSCR_2 };
/* 0x02118CC8 */
char *const gBgFiles_175[3] = { gBgPath_fmap_bg00_NCLR, gBgPath_fmap_bg00_NCGR, gBgPath_fmap_bg00_NSCR };
/* 0x02118CD4 */
char *const gBgFiles_110[3] = { gBgPath_m_labo_bg_m_NCLR, gBgPath_m_labo_bg_m_NCGR, gBgPath_m_labo_bg_NSCR_2 };
/* 0x02118CE0 */
char *const gBgFiles_035[3] = { gBgPath_bt_all_pn06_NCLR, gBgPath_bt_all_pn06_NCGR, gBgPath_bt_all_pn06_NSCR };
/* 0x02118CEC */
char *const gBgFiles_251[3] = { gBgPath_t_bg00_m_NCLR, gBgPath_t_bg00_m_NCGR, gBgPath_t_bg00_m_NSCR };
/* 0x02118CF8 */
char *const gBgFiles_032[3] = { gBgPath_bt_all_pn04_m_NCLR, gBgPath_bt_all_pn04_NCGR, gBgPath_bt_all_pn04_NSCR };
/* 0x02118D04 */
char *const gBgFiles_005[3] = { gBgPath_b_win02_NCLR, gBgPath_b_win02a_NCGR, gBgPath_b_win02a_NSCR };
/* 0x02118D10 */
char *const gBgFiles_136[3] = { gBgPath_mtm_top_NCLR, gBgPath_mtm_st00d_NCGR, gBgPath_mtm_st00d_NSCR };
/* 0x02118D1C */
char *const gBgFiles_115[3] = { gBgPath_mqs_bg_NCLR, gBgPath_mqs_bg_NCGR, gBgPath_mqs_bg_NSCR };
/* 0x02118D28 */
char *const gBgFiles_070[3] = { gBgPath_bt_all_pn23_m_NCLR, gBgPath_bt_all_pn23_NCGR_2, gBgPath_bt_all_pn23_NSCR_2 };
/* 0x02118D34 */
char *const gBgFiles_268[3] = { gBgPath_fmap_bg_NCLR, gBgPath_fmap_bg_NCGR, gBgPath_fmap_bg_NSCR };
/* 0x02118D40 */
char *const gBgFiles_091[3] = { gBgPath_m_bg02_NCLR, gBgPath_m_bg02_NCGR_2, gBgPath_m_bg02_NSCR_5 };
/* 0x02118D4C */
char *const gBgFiles_260[3] = { gBgPath_white_NCLR, gBgPath_white_NCGR, gBgPath_white_NSCR };
/* 0x02118D58 */
char *const gBgFiles_010[3] = { gBgPath_bt_scanbg_NCLR, gBgPath_bt_scanbg_NCGR, gBgPath_bt_scanbg_NSCR };
/* 0x02118D64 */
char *const gBgFiles_212[3] = { gBgPath_mt_mchbg02_NCLR, gBgPath_mt_mchbg02_NCGR, gBgPath_mt_mchbg02_NSCR };
/* 0x02118D70 */
char *const gBgFiles_191[3] = { gBgPath_md_flame00_NCLR_2, gBgPath_md_flame_n_NCGR, gBgPath_md_flame_n_NSCR };
/* 0x02118D7C */
char *const gBgFiles_121[3] = { gBgPath_m_win_2_NCLR, gBgPath_m_win_2_NCGR, gBgPath_m_win_2_NSCR };
/* 0x02118D88 */
char *const gBgFiles_036[3] = { gBgPath_bt_all_pn06_m_NCLR, gBgPath_bt_all_pn06_NCGR_2, gBgPath_bt_all_pn06_NSCR_2 };
/* 0x02118D94 */
char *const gBgFiles_098[3] = { gBgPath_m_win_00_NCLR, gBgPath_m_win_00_NCGR, gBgPath_m_win_NSCR_2 };
/* 0x02118DA0 */
char *const gBgFiles_021[3] = { gBgPath_bt_exp_pn01_NCLR, gBgPath_bt_exp_pn01_NCGR, gBgPath_bt_exp_pn01_NSCR };
/* 0x02118DAC */
char *const gBgFiles_253[3] = { gBgPath_t_bg01_m_NCLR, gBgPath_t_bg01_m_NCGR, gBgPath_t_bg01_m_NSCR };
/* 0x02118DB8 */
char *const gBgFiles_161[3] = { gBgPath_df_win02d_m_NCLR, gBgPath_df_win02d_NCGR, gBgPath_df_win02d_NSCR_2 };
/* 0x02118DC4 */
char *const gBgFiles_240[3] = { gBgPath_sp_nm_00_NCLR_10, gBgPath_sp_nm_10_NCGR, gBgPath_sp_nm_10_NSCR };
/* 0x02118DD0 */
char *const gBgFiles_234[3] = { gBgPath_sp_nm_00_NCLR_5, gBgPath_sp_nm_04_NCGR, gBgPath_sp_nm_04_NSCR };
/* 0x02118DDC */
char *const gBgFiles_063[3] = { gBgPath_bt_all_pn20_NCLR, gBgPath_bt_all_pn20_NCGR, gBgPath_bt_all_pn20_NSCR };
/* 0x02118DE8 */
char *const gBgFiles_124[3] = { gBgPath_m_listbg00_m_NCLR, gBgPath_m_listbg00_NCGR_2, gBgPath_m_listbg00_NSCR_2 };
/* 0x02118DF4 */
char *const gBgFiles_075[3] = { gBgPath_bt_all_pn26_NCLR, gBgPath_bt_all_pn26_NCGR, gBgPath_bt_all_pn26_NSCR };
/* 0x02118E00 */
char *const gBgFiles_222[3] = { gBgPath_rnkup02_NCLR, gBgPath_rnkup02_NCGR, gBgPath_rnkup02_NSCR };
/* 0x02118E0C */
char *const gBgFiles_031[3] = { gBgPath_bt_all_pn04_NCLR, gBgPath_bt_all_pn04_NCGR_2, gBgPath_bt_all_pn04_NSCR_2 };
/* 0x02118E18 */
char *const gBgFiles_051[3] = { gBgPath_bt_all_pn14_NCLR, gBgPath_bt_all_pn14_NCGR, gBgPath_bt_all_pn14_NSCR };
/* 0x02118E24 */
char *const gBgFiles_049[3] = { gBgPath_bt_all_pn13_NCLR, gBgPath_bt_all_pn13_NCGR, gBgPath_bt_all_pn13_NSCR };
/* 0x02118E30 */
char *const gBgFiles_072[3] = { gBgPath_bt_all_pn24_m_NCLR, gBgPath_bt_all_pn24_NCGR_2, gBgPath_bt_all_pn24_NSCR_2 };
/* 0x02118E3C */
char *const gBgFiles_042[3] = { gBgPath_bt_all_pn09_m_NCLR, gBgPath_bt_all_pn09_NCGR_2, gBgPath_bt_all_pn09_NSCR_2 };
/* 0x02118E48 */
char *const gBgFiles_053[3] = { gBgPath_bt_all_pn15_NCLR, gBgPath_bt_all_pn15_NCGR, gBgPath_bt_all_pn15_NSCR };
/* 0x02118E54 */
char *const gBgFiles_047[3] = { gBgPath_bt_all_pn12_NCLR, gBgPath_bt_all_pn12_NCGR, gBgPath_bt_all_pn12_NSCR };
/* 0x02118E60 */
char *const gBgFiles_285[3] = { gBgPath_black_NCLR, gBgPath_black_NCGR, gBgPath_black_NSCR };
/* 0x02118E6C */
char *const gBgFiles_118[3] = { gBgPath_m_bg05_m_NCLR, gBgPath_m_bg05_NCGR_4, gBgPath_m_bg05_NSCR };
/* 0x02118E78 */
char *const gBgFiles_045[3] = { gBgPath_bt_all_pn11_NCLR, gBgPath_bt_all_pn11_NCGR, gBgPath_bt_all_pn11_NSCR };
/* 0x02118E84 */
char *const gBgFiles_056[3] = { gBgPath_bt_all_pn16_m_NCLR, gBgPath_bt_all_pn16_NCGR_2, gBgPath_bt_all_pn16_NSCR_2 };
/* 0x02118E90 */
char *const gBgFiles_174[3] = { gBgPath_mname_bg00_m_NCLR, gBgPath_mname_bg00_NCGR_2, gBgPath_mname_bg00_NSCR_2 };
/* 0x02118E9C */
char *const gBgFiles_204[3] = { gBgPath_mdtm_bg_NCLR, gBgPath_mdtm_bg_NCGR, gBgPath_mdtm_bg_NSCR };
/* 0x02118EA8 */
char *const gBgFiles_007[3] = { gBgPath_b_dwin_NCLR, gBgPath_b_dwin_NCGR, gBgPath_b_dwin_NSCR };
/* 0x02118EB4 */
char *const gBgFiles_185[3] = { gBgPath_mshp01d_0_m_NCLR, gBgPath_mshp01d_0_NCGR_2, gBgPath_mshp01d_0_NSCR_2 };
/* 0x02118EC0 */
char *const gBgFiles_016[3] = { gBgPath_bt_hlp_pn_m_NCLR, gBgPath_bt_hlp_pn_NCGR_2, gBgPath_bt_hlp_pn_NSCR_2 };
/* 0x02118ECC */
char *const gBgFiles_189[3] = { gBgPath_m_bg02nw_NCLR, gBgPath_m_bg02nw_NCGR, gBgPath_m_bg02nw_NSCR };
/* 0x02118ED8 */
char *const gBgFiles_028[3] = { gBgPath_bt_all_pn02_m_NCLR, gBgPath_bt_all_pn02_NCGR_2, gBgPath_bt_all_pn02_NSCR_2 };
/* 0x02118EE4 */
char *const gBgFiles_061[3] = { gBgPath_bt_all_pn19_NCLR, gBgPath_bt_all_pn19_NCGR, gBgPath_bt_all_pn19_NSCR };
/* 0x02118EF0 */
char *const gBgFiles_182[3] = { gBgPath_mshp00d_0_NCLR, gBgPath_mshp00d_0_NCGR, gBgPath_mshp00d_0_NSCR };
/* 0x02118EFC */
char *const gBgFiles_248[3] = { gBgPath_t_copyr_be_NCLR, gBgPath_t_copyr_be_NCGR, gBgPath_t_copyr_be_NSCR };
/* 0x02118F08 */
char *const gBgFiles_173[3] = { gBgPath_mname_bg00_NCLR, gBgPath_mname_bg00_NCGR, gBgPath_mname_bg00_NSCR };
/* 0x02118F14 */
char *const gBgFiles_224[3] = { gBgPath_rnkup03_NCLR, gBgPath_rnkup03_NCGR, gBgPath_rnkup03_NSCR_2 };
/* 0x02118F20 */
char *const gBgFiles_044[3] = { gBgPath_bt_all_pn10_m_NCLR, gBgPath_bt_all_pn10_NCGR_2, gBgPath_bt_all_pn10_NSCR_2 };
/* 0x02118F2C */
char *const gBgFiles_252[3] = { gBgPath_t_bg01_NCLR, gBgPath_t_bg01_NCGR, gBgPath_t_bg01_NSCR };
/* 0x02118F38 */
char *const gBgFiles_058[3] = { gBgPath_bt_all_pn17_m_NCLR, gBgPath_bt_all_pn17_NCGR_2, gBgPath_bt_all_pn17_NSCR_2 };
/* 0x02118F44 */
char *const gBgFiles_019[3] = { gBgPath_bt_exp_pn00_NCLR, gBgPath_bt_exp_pn00_NCGR, gBgPath_bt_exp_pn00_NSCR };
/* 0x02118F50 */
char *const gBgFiles_181[3] = { gBgPath_mshp00_1_NCLR, gBgPath_mshp00_NCGR, gBgPath_mshp00_NSCR_2 };
/* 0x02118F5C */
char *const gBgFiles_205[3] = { gBgPath_mdtm_bg_m_NCLR, gBgPath_mdtm_bg_NCGR_2, gBgPath_mdtm_bg_NSCR_2 };
/* 0x02118F68 */
char *const gBgFiles_123[3] = { gBgPath_m_listbg00_NCLR, gBgPath_m_listbg00_NCGR, gBgPath_m_listbg00_NSCR };
/* 0x02118F74 */
char *const gBgFiles_154[3] = { gBgPath_df_w00d_m_NCLR, gBgPath_df_w00d_NCGR_2, gBgPath_df_w00d_NSCR };
/* 0x02118F80 */
char *const gBgFiles_171[3] = { gBgPath_mes_w_NCLR, gBgPath_mes_w_NCGR, gBgPath_mes_w_NSCR };
/* 0x02118F8C */
char *const gBgFiles_011[3] = { gBgPath_bt_scanbg_m_NCLR, gBgPath_bt_scanbg_NCGR_2, gBgPath_bt_scanbg_NSCR_2 };
/* 0x02118F98 */
char *const gBgFiles_258[3] = { gBgPath_t_menubg01_NCLR, gBgPath_t_menubg01_NCGR, gBgPath_t_menubg01_NSCR };
/* 0x02118FA4 */
char *const gBgFiles_167[3] = { gBgPath_w_qa00_NCLR, gBgPath_w_qa00_NCGR, gBgPath_w_qa00_NSCR };
/* 0x02118FB0 */
char *const gBgFiles_103[3] = { gBgPath_m_win03_m_NCLR, gBgPath_m_win03_NCGR, gBgPath_m_win03_NSCR_2 };
/* 0x02118FBC */
char *const gBgFiles_270[3] = { gBgPath_w_qa_NCLR, gBgPath_w_qa_NCGR, gBgPath_w_qa_NSCR_2 };
/* 0x02118FC8 */
char *const gBgFiles_101[3] = { gBgPath_m_win02_01_NCLR, gBgPath_m_win02_NCGR, gBgPath_m_win02_NSCR_2 };
/* 0x02118FD4 */
char *const gBgFiles_194[3] = { gBgPath_m_win_01_NCLR, gBgPath_mu_fl_en_m_NCGR, gBgPath_mu_fl_en_NSCR_2 };
/* 0x02118FE0 */
char *const gBgFiles_008[3] = { gBgPath_bt_enc_a_NCLR, gBgPath_bt_enc_a_NCGR, gBgPath_bt_enc_a_NSCR };
/* 0x02118FEC */
char *const gBgFiles_217[3] = { gBgPath_mt_mchbg07_NCLR, gBgPath_mt_mchbg07_NCGR, gBgPath_mt_mchbg07_NSCR };
/* 0x02118FF8 */
char *const gBgFiles_206[3] = { gBgPath_mdtm_bg01_NCLR, gBgPath_mdtm_bg01_NCGR, gBgPath_mdtm_bg01_NSCR };
/* 0x02119004 */
char *const gBgFiles_125[3] = { gBgPath_m_kaiten_NCLR, gBgPath_m_kaiten_NCGR, gBgPath_m_kaiten_NSCR };
/* 0x02119010 */
char *const gBgFiles_094[3] = { gBgPath_md_flame00_NCLR, gBgPath_md_flame00_NCGR, gBgPath_md_flame00_NSCR };
/* 0x0211901C */
char *const gBgFiles_095[3] = { gBgPath_md_flame01_NCLR, gBgPath_md_flame00_NCGR_2, gBgPath_md_flame00_NSCR_2 };
/* 0x02119028 */
char *const gBgFiles_127[3] = { gBgPath_m_bg01_NCLR, gBgPath_m_bg01_NCGR, gBgPath_m_bg01_NSCR };
/* 0x02119034 */
char *const gBgFiles_207[3] = { gBgPath_mkakei_bg_NCLR, gBgPath_mkakei_bg_NCGR, gBgPath_mkakei_bg_NSCR };
/* 0x02119040 */
char *const gBgFiles_272[3] = { gBgPath_dm_sky_NCLR, gBgPath_dm_sky_NCGR, gBgPath_dm_sky_NSCR };
/* 0x0211904C */
char *const gBgFiles_227[3] = { gBgPath_rnkup04_m_NCLR, gBgPath_rnkup04_NCGR_2, gBgPath_rnkup04_NSCR };
/* 0x02119058 */
char *const gBgFiles_168[3] = { gBgPath_w_qa01_NCLR, gBgPath_w_qa01_NCGR_2, gBgPath_w_qa01_NSCR_2 };
/* 0x02119064 */
char *const gBgFiles_050[3] = { gBgPath_bt_all_pn13_m_NCLR, gBgPath_bt_all_pn13_NCGR_2, gBgPath_bt_all_pn13_NSCR_2 };
/* 0x02119070 */
char *const gBgFiles_197[3] = { gBgPath_mtsin_bg_n_NCLR, gBgPath_mtsin_bg_n_NCGR, gBgPath_mtsin_bg_n_NSCR };
/* 0x0211907C */
char *const gBgFiles_273[3] = { gBgPath_dm_w_NCLR, gBgPath_dm_w_NCGR, gBgPath_dm_w_NSCR };

/* 0x02119088 numbers of backgrounds, rising, 0xffff = end; no code reads it. Each is the first of a pair:
 * the next number is the same picture with the palette whose file name ends in _m */
const u16 gBackgroundPairStarts[104] = {
    3, 5, 10, 13, 15, 17, 19, 21, 23, 25, 27, 29, 31,
    33, 35, 37, 39, 41, 43, 45, 47, 49, 51, 53, 55, 57,
    59, 61, 63, 65, 67, 69, 71, 73, 75, 77, 79, 81, 83,
    85, 87, 89, 92, 94, 96, 98, 102, 104, 109, 111, 113, 115,
    117, 119, 121, 123, 125, 130, 132, 134, 136, 138, 140, 142, 145,
    151, 153, 155, 160, 162, 168, 173, 178, 184, 186, 191, 193, 195,
    197, 199, 201, 204, 208, 218, 220, 222, 224, 226, 250, 252, 254,
    256, 258, 262, 264, 268, 270, 273, 275, 277, 279, 282, 65535, 0,
};

/* 0x02124C88 */
char *const *gBackgroundFiles[286] = {
    gBgFiles_000, gBgFiles_001, gBgFiles_002, gBgFiles_003, gBgFiles_004,
    gBgFiles_005, gBgFiles_006, gBgFiles_007, gBgFiles_008, gBgFiles_009,
    gBgFiles_010, gBgFiles_011, gBgFiles_012, gBgFiles_013, gBgFiles_014,
    gBgFiles_015, gBgFiles_016, gBgFiles_017, gBgFiles_018, gBgFiles_019,
    gBgFiles_020, gBgFiles_021, gBgFiles_022, gBgFiles_023, gBgFiles_024,
    gBgFiles_025, gBgFiles_026, gBgFiles_027, gBgFiles_028, gBgFiles_029,
    gBgFiles_030, gBgFiles_031, gBgFiles_032, gBgFiles_033, gBgFiles_034,
    gBgFiles_035, gBgFiles_036, gBgFiles_037, gBgFiles_038, gBgFiles_039,
    gBgFiles_040, gBgFiles_041, gBgFiles_042, gBgFiles_043, gBgFiles_044,
    gBgFiles_045, gBgFiles_046, gBgFiles_047, gBgFiles_048, gBgFiles_049,
    gBgFiles_050, gBgFiles_051, gBgFiles_052, gBgFiles_053, gBgFiles_054,
    gBgFiles_055, gBgFiles_056, gBgFiles_057, gBgFiles_058, gBgFiles_059,
    gBgFiles_060, gBgFiles_061, gBgFiles_062, gBgFiles_063, gBgFiles_064,
    gBgFiles_065, gBgFiles_066, gBgFiles_067, gBgFiles_068, gBgFiles_069,
    gBgFiles_070, gBgFiles_071, gBgFiles_072, gBgFiles_073, gBgFiles_074,
    gBgFiles_075, gBgFiles_076, gBgFiles_077, gBgFiles_078, gBgFiles_079,
    gBgFiles_080, gBgFiles_081, gBgFiles_082, gBgFiles_083, gBgFiles_084,
    gBgFiles_085, gBgFiles_086, gBgFiles_087, gBgFiles_088, gBgFiles_089,
    gBgFiles_090, gBgFiles_091, gBgFiles_092, gBgFiles_093, gBgFiles_094,
    gBgFiles_095, gBgFiles_096, gBgFiles_097, gBgFiles_098, gBgFiles_099,
    gBgFiles_100, gBgFiles_101, gBgFiles_102, gBgFiles_103, gBgFiles_104,
    gBgFiles_105, gBgFiles_106, gBgFiles_107, gBgFiles_108, gBgFiles_109,
    gBgFiles_110, gBgFiles_111, gBgFiles_112, gBgFiles_113, gBgFiles_114,
    gBgFiles_115, gBgFiles_116, gBgFiles_117, gBgFiles_118, gBgFiles_119,
    gBgFiles_120, gBgFiles_121, gBgFiles_122, gBgFiles_123, gBgFiles_124,
    gBgFiles_125, gBgFiles_126, gBgFiles_127, gBgFiles_128, gBgFiles_129,
    gBgFiles_130, gBgFiles_131, gBgFiles_132, gBgFiles_133, gBgFiles_134,
    gBgFiles_135, gBgFiles_136, gBgFiles_137, gBgFiles_138, gBgFiles_139,
    gBgFiles_140, gBgFiles_141, gBgFiles_142, gBgFiles_143, gBgFiles_144,
    gBgFiles_145, gBgFiles_146, gBgFiles_147, gBgFiles_148, gBgFiles_149,
    gBgFiles_150, gBgFiles_151, gBgFiles_152, gBgFiles_153, gBgFiles_154,
    gBgFiles_155, gBgFiles_156, gBgFiles_157, gBgFiles_158, gBgFiles_159,
    gBgFiles_160, gBgFiles_161, gBgFiles_162, gBgFiles_163, gBgFiles_164,
    gBgFiles_165, gBgFiles_166, gBgFiles_167, gBgFiles_168, gBgFiles_169,
    gBgFiles_170, gBgFiles_171, gBgFiles_172, gBgFiles_173, gBgFiles_174,
    gBgFiles_175, gBgFiles_176, gBgFiles_177, gBgFiles_178, gBgFiles_179,
    gBgFiles_180, gBgFiles_181, gBgFiles_182, gBgFiles_183, gBgFiles_184,
    gBgFiles_185, gBgFiles_186, gBgFiles_187, gBgFiles_188, gBgFiles_189,
    gBgFiles_190, gBgFiles_191, gBgFiles_192, gBgFiles_193, gBgFiles_194,
    gBgFiles_195, gBgFiles_196, gBgFiles_197, gBgFiles_198, gBgFiles_199,
    gBgFiles_200, gBgFiles_201, gBgFiles_202, gBgFiles_203, gBgFiles_204,
    gBgFiles_205, gBgFiles_206, gBgFiles_207, gBgFiles_208, gBgFiles_209,
    gBgFiles_210, gBgFiles_211, gBgFiles_212, gBgFiles_213, gBgFiles_214,
    gBgFiles_215, gBgFiles_216, gBgFiles_217, gBgFiles_218, gBgFiles_219,
    gBgFiles_220, gBgFiles_221, gBgFiles_222, gBgFiles_223, gBgFiles_224,
    gBgFiles_225, gBgFiles_226, gBgFiles_227, gBgFiles_228, gBgFiles_229,
    gBgFiles_230, gBgFiles_231, gBgFiles_232, gBgFiles_233, gBgFiles_234,
    gBgFiles_235, gBgFiles_236, gBgFiles_237, gBgFiles_238, gBgFiles_239,
    gBgFiles_240, gBgFiles_241, gBgFiles_242, gBgFiles_243, gBgFiles_244,
    gBgFiles_245, gBgFiles_246, gBgFiles_247, gBgFiles_248, gBgFiles_249,
    gBgFiles_250, gBgFiles_251, gBgFiles_252, gBgFiles_253, gBgFiles_254,
    gBgFiles_255, gBgFiles_256, gBgFiles_257, gBgFiles_258, gBgFiles_259,
    gBgFiles_260, gBgFiles_261, gBgFiles_262, gBgFiles_263, gBgFiles_264,
    gBgFiles_265, gBgFiles_266, gBgFiles_267, gBgFiles_268, gBgFiles_269,
    gBgFiles_270, gBgFiles_271, gBgFiles_272, gBgFiles_273, gBgFiles_274,
    gBgFiles_275, gBgFiles_276, gBgFiles_277, gBgFiles_278, gBgFiles_279,
    gBgFiles_280, gBgFiles_281, gBgFiles_282, gBgFiles_283, gBgFiles_284,
    gBgFiles_285,
};
