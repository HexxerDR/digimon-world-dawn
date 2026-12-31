/* Merged source file: arm9 0x0205AD1C-0x0205B398, 29 functions, with the file's data.
 *   .text   0x0205AD1C-0x0205B398
 *   .rodata 0x02118320-0x02119158   286 records of three file names, then a u16 list
 *   .data   0x0211FA18-0x02125100   the file names and the table of the records
 *   .bss    0x02170E70-0x02170ED8   the changed flags and the affine parameters of both screens' backgrounds 2 and 3
 * Setters store the parameters and set a flag; two callbacks write the flagged ones to the affine registers. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib_f.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_d.h"
#include "shared/arm9_game_f.h"
#include "shared/globals.h"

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
extern char *const *data_02124C88[];

void func_arm9_0205B02C(void);
void func_arm9_0205B140(void);

/* index 0 = BG2, 1 = BG3. The two flag arrays lie 4 bytes apart (0x02170E70, 0x02170E74): the linker started every
 * variable's section on a word. With four elements each, 0x0205AD1C does not match. */
static u8 sSubChanged_02170E70[2] = { 0 };
static u8 sMainChanged_02170E74[2] = { 0 };
static BgAffine sMainAffine_02170E78[2] = { 0 };
static BgAffine sSubAffine_02170EA8[2] = { 0 };

void func_arm9_0205AD1C(void)
{
    s32 i;

    ((Task *)sub_02082320(func_arm9_0205B02C, 0x125))->end = NULL;
    ((Task *)sub_02082320(func_arm9_0205B140, 0x125))->end = NULL;
    for (i = 0; i < 2; i++) {
        sMainChanged_02170E74[i] = 0;
        sSubChanged_02170E70[i] = 0;
        __builtin__clear(&sMainAffine_02170E78[i], sizeof(BgAffine));
        __builtin__clear(&sSubAffine_02170EA8[i], sizeof(BgAffine));
    }
    sub_0207e33c();
}

char *const *func_arm9_0205ADF0(s32 idx)
{
    if (idx >= 0x11E) {
        return 0;
    }
    return data_02124C88[idx];
}

/* main screen: background 2 is affine in this mode */
s32 func_arm9_0205AE10(void)
{
    DispCnt d = *(DispCnt *)REG_DISPCNT_ADDR;

    if (d.mode == 2 || d.mode - 4 <= 1) {
        return 1;
    }
    return 0;
}

/* main screen: background 3 is affine in this mode */
s32 func_arm9_0205AE60(void)
{
    DispCnt d;

    d = *(volatile DispCnt *)REG_DISPCNT_ADDR;
    return (s32)((d.mode - 1) <= 4);
}

/* sub screen: background 2 */
s32 func_arm9_0205AE98(void)
{
    DispCnt d = *(DispCnt *)REG_DB_DISPCNT_ADDR;

    if (d.mode == 2 || d.mode - 4 <= 1) {
        return 1;
    }
    return 0;
}

/* sub screen: background 3 */
s32 func_arm9_0205AEEC(void)
{
    DispCnt d;

    d = *(volatile DispCnt *)REG_DB_DISPCNT_ADDR;
    return (s32)((d.mode - 1) <= 4);
}

void func_arm9_0205AF28(void)
{
    s32 matrix[4];

    if (sMainChanged_02170E74[0] != 0) {
        sMainChanged_02170E74[0] = 0;
        matrix[0] = sMainAffine_02170E78[0].matrix[0] << 4;
        matrix[1] = sMainAffine_02170E78[0].matrix[1] << 4;
        matrix[2] = sMainAffine_02170E78[0].matrix[2] << 4;
        matrix[3] = sMainAffine_02170E78[0].matrix[3] << 4;
        sub_0200287c(REG_BG2PA_ADDR, matrix, sMainAffine_02170E78[0].centerX, sMainAffine_02170E78[0].centerY, sMainAffine_02170E78[0].x,
                     sMainAffine_02170E78[0].y);
    }
    if (sMainChanged_02170E74[1] != 0) {
        sMainChanged_02170E74[1] = 0;
        matrix[0] = sMainAffine_02170E78[1].matrix[0] << 4;
        matrix[1] = sMainAffine_02170E78[1].matrix[1] << 4;
        matrix[2] = sMainAffine_02170E78[1].matrix[2] << 4;
        matrix[3] = sMainAffine_02170E78[1].matrix[3] << 4;
        sub_0200287c(REG_BG3PA_ADDR, matrix, sMainAffine_02170E78[1].centerX, sMainAffine_02170E78[1].centerY, sMainAffine_02170E78[1].x,
                     sMainAffine_02170E78[1].y);
    }
}

void func_arm9_0205B02C(void)
{
    sub_02049b28(func_arm9_0205AF28);
}

/* the ROM writes the sub screen's BG2 parameters to BG3's registers as well */
void func_arm9_0205B040(void)
{
    s32 matrix[4];

    if (sSubChanged_02170E70[0] != 0) {
        sSubChanged_02170E70[0] = 0;
        matrix[0] = sSubAffine_02170EA8[0].matrix[0] << 4;
        matrix[1] = sSubAffine_02170EA8[0].matrix[1] << 4;
        matrix[2] = sSubAffine_02170EA8[0].matrix[2] << 4;
        matrix[3] = sSubAffine_02170EA8[0].matrix[3] << 4;
        sub_0200287c(REG_DB_BG3PA_ADDR, matrix, sSubAffine_02170EA8[0].centerX, sSubAffine_02170EA8[0].centerY, sSubAffine_02170EA8[0].x,
                     sSubAffine_02170EA8[0].y);
    }
    if (sSubChanged_02170E70[1] != 0) {
        sSubChanged_02170E70[1] = 0;
        matrix[0] = sSubAffine_02170EA8[1].matrix[0] << 4;
        matrix[1] = sSubAffine_02170EA8[1].matrix[1] << 4;
        matrix[2] = sSubAffine_02170EA8[1].matrix[2] << 4;
        matrix[3] = sSubAffine_02170EA8[1].matrix[3] << 4;
        sub_0200287c(REG_DB_BG3PA_ADDR, matrix, sSubAffine_02170EA8[1].centerX, sSubAffine_02170EA8[1].centerY, sSubAffine_02170EA8[1].x,
                     sSubAffine_02170EA8[1].y);
    }
}

void func_arm9_0205B140(void)
{
    sub_02049b28(func_arm9_0205B040);
}

/* scroll position of the main screen's BG3 */
void func_arm9_0205B154(s32 x, s32 y)
{
    sMainChanged_02170E74[1] = 1;
    sMainAffine_02170E78[1].x = -x;
    sMainAffine_02170E78[1].y = -y;
}

/* scroll position of the sub screen's BG3 (not negated in the ROM) */
void func_arm9_0205B180(s32 x, s32 y)
{
    sSubChanged_02170E70[1] = 1;
    sSubAffine_02170EA8[1].x = x;
    sSubAffine_02170EA8[1].y = y;
}

void func_arm9_0205B1A4(s32 x, s32 y)
{
    sMainChanged_02170E74[1] = 1;
    sMainAffine_02170E78[1].centerX = x;
    sMainAffine_02170E78[1].centerY = y;
}

void func_arm9_0205B1C8(s32 x, s32 y)
{
    sSubChanged_02170E70[1] = 1;
    sSubAffine_02170EA8[1].centerX = x;
    sSubAffine_02170EA8[1].centerY = y;
}

/* Rotates the main screen's BG3 (DWDS rotateMainBg3). */
void func_arm9_0205B1EC(u8 angle)
{
    sMainChanged_02170E74[1] = 1;
    sMainAffine_02170E78[1].matrix[3] = data_02100B08[angle];
    sMainAffine_02170E78[1].matrix[0] = sMainAffine_02170E78[1].matrix[3];
    sMainAffine_02170E78[1].matrix[2] = data_02100D08[angle];
    sMainAffine_02170E78[1].matrix[1] = -data_02100D08[angle];
}

/* Rotates and scales the sub screen's BG3. */
void func_arm9_0205B238(s16 scale, u8 angle)
{
    s16 cosine = data_02100B08[angle];

    sSubChanged_02170E70[1] = 1;
    sSubAffine_02170EA8[1].matrix[3] = (cosine << 8) / scale;
    sSubAffine_02170EA8[1].matrix[0] = sSubAffine_02170EA8[1].matrix[3];
    sSubAffine_02170EA8[1].matrix[1] = (data_02100D08[angle] << 8) / scale;
    sSubAffine_02170EA8[1].matrix[2] = -sSubAffine_02170EA8[1].matrix[1];
}

/* What is shown for a Digimon's condition bits (GUESS). The bits come from 0x02034060, which reads its argument. */
s32 func_arm9_0205B2B8(void *mon)
{
    u32 k = sub_02034060(mon);
    if (k != 0) {
        if (k & 0x10) return 2;
        if (k & 0x20) return 3;
        if (k & 8) return 4;
        if (k & 2) return 5;
        if (k & 4) return 5;
    }
    return 0;
}

/* a: set by the caller, not used here */
void func_arm9_0205B30C(s32 a)
{
}

s32 func_arm9_0205B310(void)
{
    return 1;
}

s32 func_arm9_0205B318(void)
{
    return 1;
}

s32 func_arm9_0205B320(void)
{
    return 0;
}

void func_arm9_0205B328(void)
{
}

void func_arm9_0205B32C(void)
{
}

u32 func_arm9_0205B330(void)
{
    u8 *p = sub_020d9b24();
    return *(u32 *)(p + 0x14);
}

u8 *func_arm9_0205B340(void)
{
    u8 *p = sub_020d9b24();
    return p + 4;
}

void func_arm9_0205B350(s32 p0, s32 p1)
{
    sub_020d8ddc(8, 0, p1 + (p0 << 4));
}

void func_arm9_0205B368(s32 p0, s32 p1)
{
    sub_020d8ddc(9, 0, p1 + (p0 << 4));
}

void func_arm9_0205B380(void)
{
    sub_020d8ecc();
}

void func_arm9_0205B38C(void)
{
    sub_020d8ecc();
}

/* Pure data tables, generated from the ROM (a script).
 * Strings and records stand in the order they are defined, equal sizes keep it. */

char data_0211FA18[] = "/dat/bg/dm_w.NCLR";
char data_0211FA2C[] = "/dat/bg/dm_w.NCGR";
char data_0211FA40[] = "/dat/bg/w_qa.NSCR";
char data_0211FA54[] = "/dat/bg/dm_w.NCLR";
char data_0211FA68[] = "/dat/bg/w_qa.NCGR";
char data_0211FA7C[] = "/dat/bg/w_qa.NSCR";
char data_0211FA90[] = "/dat/bg/wmap.NCLR";
char data_0211FAA4[] = "/dat/bg/wmap.NCGR";
char data_0211FAB8[] = "/dat/bg/w_qa.NCGR";
char data_0211FACC[] = "/dat/bg/wmap.NSCR";
char data_0211FAE0[] = "/dat/bg/dm_w.NCGR";
char data_0211FAF4[] = "/dat/bg/w_qa.NCLR";
char data_0211FB08[] = "/dat/bg/dm_w.NSCR";
char data_0211FB1C[] = "/dat/bg/w_dbg.NCLR";
char data_0211FB30[] = "/dat/bg/mes_w.NCGR";
char data_0211FB44[] = "/dat/bg/w_dbg.NSCR";
char data_0211FB58[] = "/dat/bg/mes_w.NSCR";
char data_0211FB6C[] = "/dat/bg/mshpd.NCLR";
char data_0211FB80[] = "/dat/bg/mshpd.NCGR";
char data_0211FB94[] = "/dat/bg/mshpd.NSCR";
char data_0211FBA8[] = "/dat/bg/mshpd.NCGR";
char data_0211FBBC[] = "/dat/bg/mshpd.NSCR";
char data_0211FBD0[] = "/dat/bg/white.NCLR";
char data_0211FBE4[] = "/dat/bg/black.NCLR";
char data_0211FBF8[] = "/dat/bg/mes_w.NCLR";
char data_0211FC0C[] = "/dat/bg/white.NSCR";
char data_0211FC20[] = "/dat/bg/w_dbg.NCGR";
char data_0211FC34[] = "/dat/bg/white.NCGR";
char data_0211FC48[] = "/dat/bg/black.NCGR";
char data_0211FC5C[] = "/dat/bg/m_win.NSCR";
char data_0211FC70[] = "/dat/bg/m_win.NSCR";
char data_0211FC84[] = "/dat/bg/black.NSCR";
char data_0211FC98[] = "/dat/bg/dm_sky.NSCR";
char data_0211FCAC[] = "/dat/bg/dm_sky.NCGR";
char data_0211FCC0[] = "/dat/bg/df_w00.NCGR";
char data_0211FCD4[] = "/dat/bg/w_qa00.NCGR";
char data_0211FCE8[] = "/dat/bg/w_qa01.NCGR";
char data_0211FCFC[] = "/dat/bg/w_qa01.NSCR";
char data_0211FD10[] = "/dat/bg/w_qa01.NCGR";
char data_0211FD24[] = "/dat/bg/w_qa01.NCLR";
char data_0211FD38[] = "/dat/bg/w_qa01.NSCR";
char data_0211FD4C[] = "/dat/bg/w_qa00.NSCR";
char data_0211FD60[] = "/dat/bg/m_bg02.NCLR";
char data_0211FD74[] = "/dat/bg/m_bg02.NCGR";
char data_0211FD88[] = "/dat/bg/m_bg02.NSCR";
char data_0211FD9C[] = "/dat/bg/m_bg00.NCLR";
char data_0211FDB0[] = "/dat/bg/m_bg02.NCGR";
char data_0211FDC4[] = "/dat/bg/dm_sky.NCLR";
char data_0211FDD8[] = "/dat/bg/m_bg00.NSCR";
char data_0211FDEC[] = "/dat/bg/df_win.NCLR";
char data_0211FE00[] = "/dat/bg/m_bg05.NCGR";
char data_0211FE14[] = "/dat/bg/mshp00.NCLR";
char data_0211FE28[] = "/dat/bg/mshp00.NSCR";
char data_0211FE3C[] = "/dat/bg/df_win.NSCR";
char data_0211FE50[] = "/dat/bg/mshp00.NSCR";
char data_0211FE64[] = "/dat/bg/m_bg05.NCGR";
char data_0211FE78[] = "/dat/bg/m_bg05.NSCR";
char data_0211FE8C[] = "/dat/bg/b_dwin.NCLR";
char data_0211FEA0[] = "/dat/bg/dm_w_m.NSCR";
char data_0211FEB4[] = "/dat/bg/m_bg05.NCGR";
char data_0211FEC8[] = "/dat/bg/t_bg01.NCLR";
char data_0211FEDC[] = "/dat/bg/m_bg02.NSCR";
char data_0211FEF0[] = "/dat/bg/m_bg02.NCGR";
char data_0211FF04[] = "/dat/bg/m_bg02.NSCR";
char data_0211FF18[] = "/dat/bg/b_dwin.NCGR";
char data_0211FF2C[] = "/dat/bg/m_bg02.NCLR";
char data_0211FF40[] = "/dat/bg/m_bg02.NCLR";
char data_0211FF54[] = "/dat/bg/m_bg02.NSCR";
char data_0211FF68[] = "/dat/bg/m_bg05.NCGR";
char data_0211FF7C[] = "/dat/bg/m_bg02.NCGR";
char data_0211FF90[] = "/dat/bg/m_bg02.NCGR";
char data_0211FFA4[] = "/dat/bg/m_bg00.NCGR";
char data_0211FFB8[] = "/dat/bg/m_bg04.NCLR";
char data_0211FFCC[] = "/dat/bg/m_bg04.NSCR";
char data_0211FFE0[] = "/dat/bg/m_bg04.NSCR";
char data_0211FFF4[] = "/dat/bg/mqs_bg.NCGR";
char data_02120008[] = "/dat/bg/df_w00.NSCR";
char data_0212001C[] = "/dat/bg/m_bg02.NSCR";
char data_02120030[] = "/dat/bg/df_w00.NCLR";
char data_02120044[] = "/dat/bg/mqs_bg.NCLR";
char data_02120058[] = "/dat/bg/mqs_bg.NSCR";
char data_0212006C[] = "/dat/bg/df_w00.NCGR";
char data_02120080[] = "/dat/bg/mqs_bg.NSCR";
char data_02120094[] = "/dat/bg/m_bg05.NCLR";
char data_021200A8[] = "/dat/bg/m_bg05.NSCR";
char data_021200BC[] = "/dat/bg/m_bg03.NCLR";
char data_021200D0[] = "/dat/bg/m_bg03.NCGR";
char data_021200E4[] = "/dat/bg/m_bg05.NSCR";
char data_021200F8[] = "/dat/bg/m_bg03.NSCR";
char data_0212010C[] = "/dat/bg/m_bg05.NSCR";
char data_02120120[] = "/dat/bg/df_win.NSCR";
char data_02120134[] = "/dat/bg/m_bg01.NCLR";
char data_02120148[] = "/dat/bg/m_bg01.NCGR";
char data_0212015C[] = "/dat/bg/m_bg01.NSCR";
char data_02120170[] = "/dat/bg/mshp00.NCGR";
char data_02120184[] = "/dat/bg/m_bg04.NCGR";
char data_02120198[] = "/dat/bg/m_bg01.NSCR";
char data_021201AC[] = "/dat/bg/m_snka.NCLR";
char data_021201C0[] = "/dat/bg/m_snka.NSCR";
char data_021201D4[] = "/dat/bg/t_bg01.NCGR";
char data_021201E8[] = "/dat/bg/w_qa00.NCLR";
char data_021201FC[] = "/dat/bg/m_bg04.NCGR";
char data_02120210[] = "/dat/bg/m_bg04.NSCR";
char data_02120224[] = "/dat/bg/mtm_st.NCLR";
char data_02120238[] = "/dat/bg/mshp00.NCGR";
char data_0212024C[] = "/dat/bg/m_bg04.NCGR";
char data_02120260[] = "/dat/bg/t_bg00.NCLR";
char data_02120274[] = "/dat/bg/t_bg00.NCGR";
char data_02120288[] = "/dat/bg/df_w00.NSCR";
char data_0212029C[] = "/dat/bg/df_win.NCGR";
char data_021202B0[] = "/dat/bg/t_bg00.NSCR";
char data_021202C4[] = "/dat/bg/m_snka.NCGR";
char data_021202D8[] = "/dat/bg/m_snka.NSCR";
char data_021202EC[] = "/dat/bg/b_dwin.NSCR";
char data_02120300[] = "/dat/bg/m_bg01.NCGR";
char data_02120314[] = "/dat/bg/m_snka.NCGR";
char data_02120328[] = "/dat/bg/m_bg01.NCGR";
char data_0212033C[] = "/dat/bg/m_bg00.NSCR";
char data_02120350[] = "/dat/bg/t_bg01.NSCR";
char data_02120364[] = "/dat/bg/m_bg01.NSCR";
char data_02120378[] = "/dat/bg/w_qa_m.NCLR";
char data_0212038C[] = "/dat/bg/m_bg00.NCGR";
char data_021203A0[] = "/dat/bg/df_win.NCLR";
char data_021203B4[] = "/dat/bg/rnkup03.NCGR";
char data_021203CC[] = "/dat/bg/rnkup03.NCGR";
char data_021203E4[] = "/dat/bg/rnkup03.NSCR";
char data_021203FC[] = "/dat/bg/rnkup04.NCGR";
char data_02120414[] = "/dat/bg/rnkup04.NCGR";
char data_0212042C[] = "/dat/bg/rnkup04.NSCR";
char data_02120444[] = "/dat/bg/df_bg01.NCLR";
char data_0212045C[] = "/dat/bg/df_bg00.NCGR";
char data_02120474[] = "/dat/bg/df_bg00.NCLR";
char data_0212048C[] = "/dat/bg/rnkup00.NCLR";
char data_021204A4[] = "/dat/bg/mes_hlp.NCLR";
char data_021204BC[] = "/dat/bg/mes_hlp.NCGR";
char data_021204D4[] = "/dat/bg/mes_hlp.NSCR";
char data_021204EC[] = "/dat/bg/m_win_2.NCLR";
char data_02120504[] = "/dat/bg/t_kk_rp.NCLR";
char data_0212051C[] = "/dat/bg/rnkup04.NSCR";
char data_02120534[] = "/dat/bg/rnkup00.NCGR";
char data_0212054C[] = "/dat/bg/rnkup04.NCLR";
char data_02120564[] = "/dat/bg/rnkup02.NCGR";
char data_0212057C[] = "/dat/bg/mshpd_m.NCLR";
char data_02120594[] = "/dat/bg/rnkup03.NSCR";
char data_021205AC[] = "/dat/bg/t_kk_rp.NCGR";
char data_021205C4[] = "/dat/bg/b_win02.NSCR";
char data_021205DC[] = "/dat/bg/ec_bg01.NCGR";
char data_021205F4[] = "/dat/bg/ec_bg01.NSCR";
char data_0212060C[] = "/dat/bg/b_win02.NCLR";
char data_02120624[] = "/dat/bg/t_kk_rp.NSCR";
char data_0212063C[] = "/dat/bg/rnkup00.NSCR";
char data_02120654[] = "/dat/bg/m_win02.NCLR";
char data_0212066C[] = "/dat/bg/m_win02.NSCR";
char data_02120684[] = "/dat/bg/ec_bg02.NCGR";
char data_0212069C[] = "/dat/bg/m_win02.NSCR";
char data_021206B4[] = "/dat/bg/m_win03.NCLR";
char data_021206CC[] = "/dat/bg/ec_bg02.NSCR";
char data_021206E4[] = "/dat/bg/ec_bg01.NCLR";
char data_021206FC[] = "/dat/bg/mdtm_bg.NCLR";
char data_02120714[] = "/dat/bg/mdtm_bg.NCGR";
char data_0212072C[] = "/dat/bg/m_win_2.NCGR";
char data_02120744[] = "/dat/bg/m_win_2.NSCR";
char data_0212075C[] = "/dat/bg/mdtm_bg.NSCR";
char data_02120774[] = "/dat/bg/m_win_2.NSCR";
char data_0212078C[] = "/dat/bg/mdtm_bg.NCGR";
char data_021207A4[] = "/dat/bg/df_bg01.NCGR";
char data_021207BC[] = "/dat/bg/mdtm_bg.NSCR";
char data_021207D4[] = "/dat/bg/rnkup03.NCLR";
char data_021207EC[] = "/dat/bg/fmap_bg.NCLR";
char data_02120804[] = "/dat/bg/m_win00.NCLR";
char data_0212081C[] = "/dat/bg/m_win00.NCGR";
char data_02120834[] = "/dat/bg/m_win00.NSCR";
char data_0212084C[] = "/dat/bg/fmap_bg.NCGR";
char data_02120864[] = "/dat/bg/m_win00.NSCR";
char data_0212087C[] = "/dat/bg/dfke_bg.NCGR";
char data_02120894[] = "/dat/bg/fmap_bg.NSCR";
char data_021208AC[] = "/dat/bg/mtm_top.NCLR";
char data_021208C4[] = "/dat/bg/mtm_top.NCLR";
char data_021208DC[] = "/dat/bg/fmap_bg.NCGR";
char data_021208F4[] = "/dat/bg/fmap_bg.NSCR";
char data_0212090C[] = "/dat/bg/b_dwaku.NCLR";
char data_02120924[] = "/dat/bg/b_dwaku.NSCR";
char data_0212093C[] = "/dat/bg/b_dwaku.NCLR";
char data_02120954[] = "/dat/bg/b_win02.NCLR";
char data_0212096C[] = "/dat/bg/b_win02.NCGR";
char data_02120984[] = "/dat/bg/b_win02.NSCR";
char data_0212099C[] = "/dat/bg/df_bg00.NSCR";
char data_021209B4[] = "/dat/bg/m_win03.NSCR";
char data_021209CC[] = "/dat/bg/df_bg01.NSCR";
char data_021209E4[] = "/dat/bg/m_win03.NCGR";
char data_021209FC[] = "/dat/bg/m_win03.NSCR";
char data_02120A14[] = "/dat/bg/m_win03.NCGR";
char data_02120A2C[] = "/dat/bg/rnkup00.NCGR";
char data_02120A44[] = "/dat/bg/rnkup00.NSCR";
char data_02120A5C[] = "/dat/bg/m_win02.NCGR";
char data_02120A74[] = "/dat/bg/ec_bg02.NCLR";
char data_02120A8C[] = "/dat/bg/m_win02.NCGR";
char data_02120AA4[] = "/dat/bg/rnkup01.NCGR";
char data_02120ABC[] = "/dat/bg/rnkup01.NSCR";
char data_02120AD4[] = "/dat/bg/df_w00d.NCGR";
char data_02120AEC[] = "/dat/bg/df_w00d.NSCR";
char data_02120B04[] = "/dat/bg/rnkup01.NCGR";
char data_02120B1C[] = "/dat/bg/df_w00d.NCGR";
char data_02120B34[] = "/dat/bg/rnkup02.NCLR";
char data_02120B4C[] = "/dat/bg/b_dwaku.NCGR";
char data_02120B64[] = "/dat/bg/rnkup01.NSCR";
char data_02120B7C[] = "/dat/bg/df_w00d.NSCR";
char data_02120B94[] = "/dat/bg/rnkup02.NSCR";
char data_02120BAC[] = "/dat/bg/rnkup01.NCLR";
char data_02120BC4[] = "/dat/bg/rnkup02.NCGR";
char data_02120BDC[] = "/dat/bg/b_win02.NCGR";
char data_02120BF4[] = "/dat/bg/dfke_bg.NCLR";
char data_02120C0C[] = "/dat/bg/dfke_bg.NSCR";
char data_02120C24[] = "/dat/bg/rnkup02.NSCR";
char data_02120C3C[] = "/dat/bg/df_w00d.NCLR";
char data_02120C54[] = "/dat/bg/sp_nm_00.NSCR";
char data_02120C6C[] = "/dat/bg/df_win03.NCGR";
char data_02120C84[] = "/dat/bg/df_win03.NSCR";
char data_02120C9C[] = "/dat/bg/t_menubg.NSCR";
char data_02120CB4[] = "/dat/bg/w_qa01_m.NCLR";
char data_02120CCC[] = "/dat/bg/sp_nm_00.NCLR";
char data_02120CE4[] = "/dat/bg/sp_nm_00.NCGR";
char data_02120CFC[] = "/dat/bg/t_menubg.NCGR";
char data_02120D14[] = "/dat/bg/sp_nm_00.NCLR";
char data_02120D2C[] = "/dat/bg/sp_nm_01.NCGR";
char data_02120D44[] = "/dat/bg/df_win03.NCLR";
char data_02120D5C[] = "/dat/bg/sp_nm_01.NSCR";
char data_02120D74[] = "/dat/bg/sp_nm_00.NCLR";
char data_02120D8C[] = "/dat/bg/sp_nm_02.NCGR";
char data_02120DA4[] = "/dat/bg/m_bg00_1.NCLR";
char data_02120DBC[] = "/dat/bg/sp_nm_02.NSCR";
char data_02120DD4[] = "/dat/bg/t_menubg.NSCR";
char data_02120DEC[] = "/dat/bg/sp_nm_00.NCLR";
char data_02120E04[] = "/dat/bg/sp_nm_03.NCGR";
char data_02120E1C[] = "/dat/bg/sp_nm_03.NSCR";
char data_02120E34[] = "/dat/bg/sp_nm_00.NCLR";
char data_02120E4C[] = "/dat/bg/t_menubg.NCGR";
char data_02120E64[] = "/dat/bg/sp_nm_04.NCGR";
char data_02120E7C[] = "/dat/bg/mshp00_1.NCLR";
char data_02120E94[] = "/dat/bg/t_menubg.NCLR";
char data_02120EAC[] = "/dat/bg/sp_nm_04.NSCR";
char data_02120EC4[] = "/dat/bg/df_win00.NCLR";
char data_02120EDC[] = "/dat/bg/sp_nm_00.NCLR";
char data_02120EF4[] = "/dat/bg/sp_nm_05.NCGR";
char data_02120F0C[] = "/dat/bg/m_bg02df.NSCR";
char data_02120F24[] = "/dat/bg/sp_nm_05.NSCR";
char data_02120F3C[] = "/dat/bg/sp_nm_00.NCLR";
char data_02120F54[] = "/dat/bg/sp_nm_06.NCGR";
char data_02120F6C[] = "/dat/bg/df_w00_m.NCLR";
char data_02120F84[] = "/dat/bg/b_hani00.NCLR";
char data_02120F9C[] = "/dat/bg/sp_nm_06.NSCR";
char data_02120FB4[] = "/dat/bg/sp_nm_07.NCGR";
char data_02120FCC[] = "/dat/bg/sp_nm_07.NSCR";
char data_02120FE4[] = "/dat/bg/sp_nm_00.NCLR";
char data_02120FFC[] = "/dat/bg/sp_nm_08.NCGR";
char data_02121014[] = "/dat/bg/m_bg02nw.NCLR";
char data_0212102C[] = "/dat/bg/m_bg02nw.NCGR";
char data_02121044[] = "/dat/bg/m_bg02nw.NSCR";
char data_0212105C[] = "/dat/bg/sp_nm_08.NSCR";
char data_02121074[] = "/dat/bg/bt_nw_wa.NCLR";
char data_0212108C[] = "/dat/bg/bt_nw_wa.NCGR";
char data_021210A4[] = "/dat/bg/sp_nm_00.NCLR";
char data_021210BC[] = "/dat/bg/bt_nw_wa.NSCR";
char data_021210D4[] = "/dat/bg/sp_nm_09.NCGR";
char data_021210EC[] = "/dat/bg/sp_nm_09.NSCR";
char data_02121104[] = "/dat/bg/sp_nm_00.NCLR";
char data_0212111C[] = "/dat/bg/m_win_00.NCLR";
char data_02121134[] = "/dat/bg/m_win_00.NCLR";
char data_0212114C[] = "/dat/bg/sp_nm_10.NCGR";
char data_02121164[] = "/dat/bg/mu_fl_en.NCGR";
char data_0212117C[] = "/dat/bg/m_win_01.NCGR";
char data_02121194[] = "/dat/bg/mu_fl_en.NSCR";
char data_021211AC[] = "/dat/bg/sp_nm_10.NSCR";
char data_021211C4[] = "/dat/bg/sp_nm_00.NCLR";
char data_021211DC[] = "/dat/bg/m_win_01.NCLR";
char data_021211F4[] = "/dat/bg/sp_nm_00.NCLR";
char data_0212120C[] = "/dat/bg/mu_fl_en.NSCR";
char data_02121224[] = "/dat/bg/m_win_00.NCLR";
char data_0212123C[] = "/dat/bg/sp_nm_11.NCGR";
char data_02121254[] = "/dat/bg/m_win_hc.NCGR";
char data_0212126C[] = "/dat/bg/sp_nm_11.NSCR";
char data_02121284[] = "/dat/bg/m_win_hc.NSCR";
char data_0212129C[] = "/dat/bg/m_win03d.NCLR";
char data_021212B4[] = "/dat/bg/m_win03d.NSCR";
char data_021212CC[] = "/dat/bg/m_win_01.NCLR";
char data_021212E4[] = "/dat/bg/sp_nm_00.NCLR";
char data_021212FC[] = "/dat/bg/m_win03d.NCGR";
char data_02121314[] = "/dat/bg/m_win03d.NSCR";
char data_0212132C[] = "/dat/bg/m_win_hc.NSCR";
char data_02121344[] = "/dat/bg/sp_nm_12.NCGR";
char data_0212135C[] = "/dat/bg/sp_nm_12.NSCR";
char data_02121374[] = "/dat/bg/sp_nm_00.NCLR";
char data_0212138C[] = "/dat/bg/sp_nm_13.NCGR";
char data_021213A4[] = "/dat/bg/sp_nm_13.NSCR";
char data_021213BC[] = "/dat/bg/t_bg01_m.NSCR";
char data_021213D4[] = "/dat/bg/m_acs_bg.NCLR";
char data_021213EC[] = "/dat/bg/m_acs_bg.NCGR";
char data_02121404[] = "/dat/bg/m_acs_bg.NSCR";
char data_0212141C[] = "/dat/bg/sp_nm_00.NCLR";
char data_02121434[] = "/dat/bg/sp_nm_14.NCGR";
char data_0212144C[] = "/dat/bg/m_acs_bg.NSCR";
char data_02121464[] = "/dat/bg/ec_bgd01.NCLR";
char data_0212147C[] = "/dat/bg/sp_nm_14.NSCR";
char data_02121494[] = "/dat/bg/mqs_bg_m.NCLR";
char data_021214AC[] = "/dat/bg/mqs_bg_m.NCGR";
char data_021214C4[] = "/dat/bg/ec_bgd01.NCGR";
char data_021214DC[] = "/dat/bg/sp_nm_00.NCLR";
char data_021214F4[] = "/dat/bg/m_bg05_m.NCLR";
char data_0212150C[] = "/dat/bg/sp_nm_15.NCGR";
char data_02121524[] = "/dat/bg/m_bg05_1.NCLR";
char data_0212153C[] = "/dat/bg/sp_nm_15.NSCR";
char data_02121554[] = "/dat/bg/ec_bgd01.NSCR";
char data_0212156C[] = "/dat/bg/m_bg02df.NCGR";
char data_02121584[] = "/dat/bg/m_kaiten.NCLR";
char data_0212159C[] = "/dat/bg/m_kaiten.NCGR";
char data_021215B4[] = "/dat/bg/m_kaiten.NSCR";
char data_021215CC[] = "/dat/bg/m_kaiten.NCGR";
char data_021215E4[] = "/dat/bg/m_kaiten.NSCR";
char data_021215FC[] = "/dat/bg/mt_mchbg.NCLR";
char data_02121614[] = "/dat/bg/mt_mchbg.NCGR";
char data_0212162C[] = "/dat/bg/mt_mchbg.NSCR";
char data_02121644[] = "/dat/bg/m_bg02df.NCLR";
char data_0212165C[] = "/dat/bg/m_snka_m.NCLR";
char data_02121674[] = "/dat/bg/mt_mchbg.NCGR";
char data_0212168C[] = "/dat/bg/mt_mchbg.NSCR";
char data_021216A4[] = "/dat/bg/mtm_st00.NCGR";
char data_021216BC[] = "/dat/bg/mtm_st00.NSCR";
char data_021216D4[] = "/dat/bg/mtm_st_m.NCLR";
char data_021216EC[] = "/dat/bg/mtm_st00.NCGR";
char data_02121704[] = "/dat/bg/mtm_st00.NSCR";
char data_0212171C[] = "/dat/bg/mtmd_jou.NCLR";
char data_02121734[] = "/dat/bg/t_bg00_m.NCLR";
char data_0212174C[] = "/dat/bg/mtmd_jou.NCLR";
char data_02121764[] = "/dat/bg/t_bg00_m.NCGR";
char data_0212177C[] = "/dat/bg/t_bg00_m.NSCR";
char data_02121794[] = "/dat/bg/df_win02.NCLR";
char data_021217AC[] = "/dat/bg/mfm_bg00.NCGR";
char data_021217C4[] = "/dat/bg/b_hani00.NSCR";
char data_021217DC[] = "/dat/bg/mfm_bg00.NSCR";
char data_021217F4[] = "/dat/bg/b_hani01.NCGR";
char data_0212180C[] = "/dat/bg/b_hani01.NSCR";
char data_02121824[] = "/dat/bg/df_win_m.NCLR";
char data_0212183C[] = "/dat/bg/df_win_m.NCGR";
char data_02121854[] = "/dat/bg/b_win02a.NCGR";
char data_0212186C[] = "/dat/bg/b_win02a.NSCR";
char data_02121884[] = "/dat/bg/b_win02a.NCGR";
char data_0212189C[] = "/dat/bg/b_win02a.NSCR";
char data_021218B4[] = "/dat/bg/df_win_s.NCGR";
char data_021218CC[] = "/dat/bg/df_win_s.NSCR";
char data_021218E4[] = "/dat/bg/m_win03d.NCGR";
char data_021218FC[] = "/dat/bg/bt_enc_a.NCLR";
char data_02121914[] = "/dat/bg/bt_enc_a.NCGR";
char data_0212192C[] = "/dat/bg/bt_enc_a.NSCR";
char data_02121944[] = "/dat/bg/bt_wrn_a.NCLR";
char data_0212195C[] = "/dat/bg/bt_wrn_a.NCGR";
char data_02121974[] = "/dat/bg/bt_wrn_a.NSCR";
char data_0212198C[] = "/dat/bg/t_bg01_m.NCLR";
char data_021219A4[] = "/dat/bg/t_bg01_m.NCGR";
char data_021219BC[] = "/dat/bg/m_win_01.NCLR";
char data_021219D4[] = "/dat/bg/b_hani00.NCGR";
char data_021219EC[] = "/dat/bg/df_win00.NCLR";
char data_02121A04[] = "/dat/bg/df_win00.NCGR";
char data_02121A1C[] = "/dat/bg/df_win00.NSCR";
char data_02121A34[] = "/dat/bg/df_win00.NCGR";
char data_02121A4C[] = "/dat/bg/df_win00.NSCR";
char data_02121A64[] = "/dat/bg/df_win02.NCLR";
char data_02121A7C[] = "/dat/bg/df_win02.NCGR";
char data_02121A94[] = "/dat/bg/df_win02.NSCR";
char data_02121AAC[] = "/dat/bg/m_win_00.NCGR";
char data_02121AC4[] = "/dat/bg/df_win02d.NSCR";
char data_02121ADC[] = "/dat/bg/df_win02d.NCGR";
char data_02121AF4[] = "/dat/bg/df_win02d.NSCR";
char data_02121B0C[] = "/dat/bg/rnkup04_m.NCLR";
char data_02121B24[] = "/dat/bg/fmap_bg00.NCLR";
char data_02121B3C[] = "/dat/bg/fmap_bg00.NCGR";
char data_02121B54[] = "/dat/bg/fmap_bg00.NSCR";
char data_02121B6C[] = "/dat/bg/rnkup03_m.NCLR";
char data_02121B84[] = "/dat/bg/mshp00d_0.NCLR";
char data_02121B9C[] = "/dat/bg/df_win02d.NCGR";
char data_02121BB4[] = "/dat/bg/df_win02d.NCLR";
char data_02121BCC[] = "/dat/bg/mshp00d_0.NSCR";
char data_02121BE4[] = "/dat/bg/t_kk02end.NCLR";
char data_02121BFC[] = "/dat/bg/mshp00d_1.NCLR";
char data_02121C14[] = "/dat/bg/mshp00d_1.NCGR";
char data_02121C2C[] = "/dat/bg/mshp00d_1.NSCR";
char data_02121C44[] = "/dat/bg/mshp01d_0.NCLR";
char data_02121C5C[] = "/dat/bg/mshp01d_0.NCGR";
char data_02121C74[] = "/dat/bg/mshp01d_0.NSCR";
char data_02121C8C[] = "/dat/bg/mshp01d_0.NCGR";
char data_02121CA4[] = "/dat/bg/mshp01d_0.NSCR";
char data_02121CBC[] = "/dat/bg/t_kk02end.NCGR";
char data_02121CD4[] = "/dat/bg/t_kk02end.NSCR";
char data_02121CEC[] = "/dat/bg/m_bg02_01.NCLR";
char data_02121D04[] = "/dat/bg/ec_bg01_m.NCLR";
char data_02121D1C[] = "/dat/bg/m_bg02_01.NCLR";
char data_02121D34[] = "/dat/bg/ec_bg01_m.NCGR";
char data_02121D4C[] = "/dat/bg/ec_bg01_m.NSCR";
char data_02121D64[] = "/dat/bg/m_win03_m.NCLR";
char data_02121D7C[] = "/dat/bg/m_bg04_01.NCLR";
char data_02121D94[] = "/dat/bg/ec_bg02_m.NCLR";
char data_02121DAC[] = "/dat/bg/m_bg04_02.NCLR";
char data_02121DC4[] = "/dat/bg/ec_bg02_m.NCGR";
char data_02121DDC[] = "/dat/bg/m_labo_bg.NCLR";
char data_02121DF4[] = "/dat/bg/m_labo_bg.NCGR";
char data_02121E0C[] = "/dat/bg/m_labo_bg.NSCR";
char data_02121E24[] = "/dat/bg/ec_bg02_m.NSCR";
char data_02121E3C[] = "/dat/bg/m_labo_bg.NSCR";
char data_02121E54[] = "/dat/bg/m_labo_bg.NCLR";
char data_02121E6C[] = "/dat/bg/m_farm_bg.NCGR";
char data_02121E84[] = "/dat/bg/m_farm_bg.NSCR";
char data_02121E9C[] = "/dat/bg/m_farm_bg.NSCR";
char data_02121EB4[] = "/dat/bg/m_bg05_1m.NCLR";
char data_02121ECC[] = "/dat/bg/m_win_2_m.NCLR";
char data_02121EE4[] = "/dat/bg/m_win_2_m.NCGR";
char data_02121EFC[] = "/dat/bg/mdtm_bg_m.NCLR";
char data_02121F14[] = "/dat/bg/mshp00d_0.NCGR";
char data_02121F2C[] = "/dat/bg/mdtm_bg01.NCLR";
char data_02121F44[] = "/dat/bg/mdtm_bg01.NCGR";
char data_02121F5C[] = "/dat/bg/mdtm_bg01.NSCR";
char data_02121F74[] = "/dat/bg/mkakei_bg.NCLR";
char data_02121F8C[] = "/dat/bg/mkakei_bg.NCGR";
char data_02121FA4[] = "/dat/bg/mkakei_bg.NSCR";
char data_02121FBC[] = "/dat/bg/m_bg01_01.NCLR";
char data_02121FD4[] = "/dat/bg/m_bg01_02.NCLR";
char data_02121FEC[] = "/dat/bg/m_win00_m.NCLR";
char data_02122004[] = "/dat/bg/m_win00_m.NCGR";
char data_0212201C[] = "/dat/bg/t_copyrbg.NCLR";
char data_02122034[] = "/dat/bg/t_copyrbg.NCGR";
char data_0212204C[] = "/dat/bg/t_copyrbg.NSCR";
char data_02122064[] = "/dat/bg/mtm_st00d.NCGR";
char data_0212207C[] = "/dat/bg/mtm_st00d.NSCR";
char data_02122094[] = "/dat/bg/mtm_top_m.NCLR";
char data_021220AC[] = "/dat/bg/mtm_st00d.NCGR";
char data_021220C4[] = "/dat/bg/mtm_st00d.NSCR";
char data_021220DC[] = "/dat/bg/mtm_top_m.NCLR";
char data_021220F4[] = "/dat/bg/fmap_bg_m.NCLR";
char data_0212210C[] = "/dat/bg/mtm_jou00.NCGR";
char data_02122124[] = "/dat/bg/mtm_jou00.NCGR";
char data_0212213C[] = "/dat/bg/bt_me_bak.NCGR";
char data_02122154[] = "/dat/bg/b_win02_m.NCLR";
char data_0212216C[] = "/dat/bg/b_win02_m.NCLR";
char data_02122184[] = "/dat/bg/bt_scanbg.NCLR";
char data_0212219C[] = "/dat/bg/bt_scanbg.NCGR";
char data_021221B4[] = "/dat/bg/bt_scanbg.NSCR";
char data_021221CC[] = "/dat/bg/bt_scanbg.NCGR";
char data_021221E4[] = "/dat/bg/bt_scanbg.NSCR";
char data_021221FC[] = "/dat/bg/bt_me_bak.NCLR";
char data_02122214[] = "/dat/bg/bt_me_bak.NSCR";
char data_0212222C[] = "/dat/bg/rnkup00_m.NCLR";
char data_02122244[] = "/dat/bg/bt_me_bak.NCGR";
char data_0212225C[] = "/dat/bg/bt_me_bak.NSCR";
char data_02122274[] = "/dat/bg/bt_hlp_pn.NCLR";
char data_0212228C[] = "/dat/bg/bt_hlp_pn.NCGR";
char data_021222A4[] = "/dat/bg/bt_hlp_pn.NSCR";
char data_021222BC[] = "/dat/bg/bt_hlp_pn.NCGR";
char data_021222D4[] = "/dat/bg/bt_hlp_pn.NSCR";
char data_021222EC[] = "/dat/bg/bt_ndm_pn.NCLR";
char data_02122304[] = "/dat/bg/bt_ndm_pn.NCGR";
char data_0212231C[] = "/dat/bg/bt_ndm_pn.NSCR";
char data_02122334[] = "/dat/bg/bt_ndm_pn.NSCR";
char data_0212234C[] = "/dat/bg/rnkup01_m.NCLR";
char data_02122364[] = "/dat/bg/df_w00d_m.NCLR";
char data_0212237C[] = "/dat/bg/df_win00d.NCLR";
char data_02122394[] = "/dat/bg/df_win00d.NCGR";
char data_021223AC[] = "/dat/bg/rnkup02_m.NCLR";
char data_021223C4[] = "/dat/bg/df_win00d.NSCR";
char data_021223DC[] = "/dat/bg/bt_ndm_pn.NCGR";
char data_021223F4[] = "/dat/bg/df_win01d.NCLR";
char data_0212240C[] = "/dat/bg/df_win01d.NCGR";
char data_02122424[] = "/dat/bg/df_win01d.NSCR";
char data_0212243C[] = "/dat/bg/df_win00_1.NSCR";
char data_02122454[] = "/dat/bg/df_win00_1.NCGR";
char data_0212246C[] = "/dat/bg/df_win00_1.NSCR";
char data_02122484[] = "/dat/bg/df_win00_2.NSCR";
char data_0212249C[] = "/dat/bg/op_us_dt00.NCLR";
char data_021224B4[] = "/dat/bg/op_us_dt00.NCGR";
char data_021224CC[] = "/dat/bg/t_menubg01.NCLR";
char data_021224E4[] = "/dat/bg/op_us_dt00.NSCR";
char data_021224FC[] = "/dat/bg/t_menubg01.NCGR";
char data_02122514[] = "/dat/bg/op_us_dt01.NCLR";
char data_0212252C[] = "/dat/bg/op_us_dt01.NCGR";
char data_02122544[] = "/dat/bg/t_menubg01.NSCR";
char data_0212255C[] = "/dat/bg/op_us_dt01.NSCR";
char data_02122574[] = "/dat/bg/mname_bg00.NCLR";
char data_0212258C[] = "/dat/bg/mname_bg00.NCGR";
char data_021225A4[] = "/dat/bg/mname_bg00.NSCR";
char data_021225BC[] = "/dat/bg/t_menubg01.NCGR";
char data_021225D4[] = "/dat/bg/mname_bg00.NCGR";
char data_021225EC[] = "/dat/bg/mname_bg00.NSCR";
char data_02122604[] = "/dat/bg/t_menubg01.NSCR";
char data_0212261C[] = "/dat/bg/df_win00_2.NCGR";
char data_02122634[] = "/dat/bg/df_win00_2.NCLR";
char data_0212264C[] = "/dat/bg/df_win00_m.NCLR";
char data_02122664[] = "/dat/bg/df_win00_1.NCGR";
char data_0212267C[] = "/dat/bg/mtsin_bg00.NCLR";
char data_02122694[] = "/dat/bg/mtsin_bg00.NCGR";
char data_021226AC[] = "/dat/bg/mtsin_bg00.NSCR";
char data_021226C4[] = "/dat/bg/t_kk00logo.NCLR";
char data_021226DC[] = "/dat/bg/mtsin_bg00.NCGR";
char data_021226F4[] = "/dat/bg/mtsin_bg00.NSCR";
char data_0212270C[] = "/dat/bg/mtsin_bg02.NCLR";
char data_02122724[] = "/dat/bg/t_kk00logo.NCGR";
char data_0212273C[] = "/dat/bg/mtsin_bg02.NCGR";
char data_02122754[] = "/dat/bg/mtsin_bg02.NSCR";
char data_0212276C[] = "/dat/bg/md_flame00.NCLR";
char data_02122784[] = "/dat/bg/md_flame00.NCGR";
char data_0212279C[] = "/dat/bg/md_flame00.NSCR";
char data_021227B4[] = "/dat/bg/md_flame00.NCLR";
char data_021227CC[] = "/dat/bg/md_flame01.NCLR";
char data_021227E4[] = "/dat/bg/md_flame_n.NCGR";
char data_021227FC[] = "/dat/bg/md_flame00.NCGR";
char data_02122814[] = "/dat/bg/md_flame00.NSCR";
char data_0212282C[] = "/dat/bg/md_flame_n.NSCR";
char data_02122844[] = "/dat/bg/t_kk00logo.NSCR";
char data_0212285C[] = "/dat/bg/t_menubg_m.NCLR";
char data_02122874[] = "/dat/bg/md_flame00.NCLR";
char data_0212288C[] = "/dat/bg/md_flame00.NCGR";
char data_021228A4[] = "/dat/bg/md_flame00.NSCR";
char data_021228BC[] = "/dat/bg/md_flame01.NCLR";
char data_021228D4[] = "/dat/bg/md_flame01.NCLR";
char data_021228EC[] = "/dat/bg/md_flame_n.NCGR";
char data_02122904[] = "/dat/bg/md_flame00.NCGR";
char data_0212291C[] = "/dat/bg/md_flame00.NSCR";
char data_02122934[] = "/dat/bg/md_flame_n.NSCR";
char data_0212294C[] = "/dat/bg/m_win02_01.NCLR";
char data_02122964[] = "/dat/bg/mu_fl_en_m.NCGR";
char data_0212297C[] = "/dat/bg/m_win03d_m.NCLR";
char data_02122994[] = "/dat/bg/m_win_hc_m.NCGR";
char data_021229AC[] = "/dat/bg/mtsin_bg_n.NCLR";
char data_021229C4[] = "/dat/bg/mtsin_bg_n.NCGR";
char data_021229DC[] = "/dat/bg/mtsin_bg_n.NSCR";
char data_021229F4[] = "/dat/bg/mtsin_bg_n.NCGR";
char data_02122A0C[] = "/dat/bg/mtsin_bg_n.NSCR";
char data_02122A24[] = "/dat/bg/mtsin_bt00.NCLR";
char data_02122A3C[] = "/dat/bg/mtsin_bt00.NCGR";
char data_02122A54[] = "/dat/bg/mtsin_bt00.NSCR";
char data_02122A6C[] = "/dat/bg/m_acs_bg_m.NCLR";
char data_02122A84[] = "/dat/bg/m_acs_bg_m.NCGR";
char data_02122A9C[] = "/dat/bg/mtsin_bt01.NCLR";
char data_02122AB4[] = "/dat/bg/mtsin_bt01.NCGR";
char data_02122ACC[] = "/dat/bg/mtsin_bt01.NSCR";
char data_02122AE4[] = "/dat/bg/t_kk01text.NCLR";
char data_02122AFC[] = "/dat/bg/t_copyr_bn.NCLR";
char data_02122B14[] = "/dat/bg/t_copyr_bn.NCGR";
char data_02122B2C[] = "/dat/bg/m_listbg00.NCLR";
char data_02122B44[] = "/dat/bg/m_listbg00.NCGR";
char data_02122B5C[] = "/dat/bg/m_listbg00.NSCR";
char data_02122B74[] = "/dat/bg/t_copyr_bn.NSCR";
char data_02122B8C[] = "/dat/bg/t_kk01text.NCGR";
char data_02122BA4[] = "/dat/bg/m_listbg00.NCGR";
char data_02122BBC[] = "/dat/bg/m_listbg00.NSCR";
char data_02122BD4[] = "/dat/bg/t_copyr_bd.NCLR";
char data_02122BEC[] = "/dat/bg/t_kk01text.NSCR";
char data_02122C04[] = "/dat/bg/m_kaiten_m.NCLR";
char data_02122C1C[] = "/dat/bg/t_copyr_bd.NCGR";
char data_02122C34[] = "/dat/bg/t_copyr_bd.NSCR";
char data_02122C4C[] = "/dat/bg/t_copyr_be.NCLR";
char data_02122C64[] = "/dat/bg/mt_mchbg_m.NCLR";
char data_02122C7C[] = "/dat/bg/t_copyr_be.NCGR";
char data_02122C94[] = "/dat/bg/t_copyr_be.NSCR";
char data_02122CAC[] = "/dat/bg/mt_mchbg00.NCLR";
char data_02122CC4[] = "/dat/bg/mt_mchbg00.NCGR";
char data_02122CDC[] = "/dat/bg/mt_mchbg00.NSCR";
char data_02122CF4[] = "/dat/bg/mt_mchbg01.NCLR";
char data_02122D0C[] = "/dat/bg/mt_mchbg01.NCGR";
char data_02122D24[] = "/dat/bg/mt_mchbg01.NSCR";
char data_02122D3C[] = "/dat/bg/mt_mchbg02.NCLR";
char data_02122D54[] = "/dat/bg/mt_mchbg02.NCGR";
char data_02122D6C[] = "/dat/bg/mt_mchbg02.NSCR";
char data_02122D84[] = "/dat/bg/md_flame00.NCGR";
char data_02122D9C[] = "/dat/bg/md_flame00.NSCR";
char data_02122DB4[] = "/dat/bg/mt_mchbg03.NCLR";
char data_02122DCC[] = "/dat/bg/mt_mchbg03.NCGR";
char data_02122DE4[] = "/dat/bg/md_flame00.NCGR";
char data_02122DFC[] = "/dat/bg/md_flame00.NSCR";
char data_02122E14[] = "/dat/bg/mt_mchbg03.NSCR";
char data_02122E2C[] = "/dat/bg/mtmd_jou00.NSCR";
char data_02122E44[] = "/dat/bg/mt_mchbg04.NCLR";
char data_02122E5C[] = "/dat/bg/mtmd_jou_m.NCLR";
char data_02122E74[] = "/dat/bg/mt_mchbg04.NCGR";
char data_02122E8C[] = "/dat/bg/mtmd_jou00.NSCR";
char data_02122EA4[] = "/dat/bg/mt_mchbg04.NSCR";
char data_02122EBC[] = "/dat/bg/md_flame00.NCGR";
char data_02122ED4[] = "/dat/bg/md_flame00.NSCR";
char data_02122EEC[] = "/dat/bg/mt_mchbg05.NCLR";
char data_02122F04[] = "/dat/bg/mtmd_jou_m.NCLR";
char data_02122F1C[] = "/dat/bg/mt_mchbg05.NCGR";
char data_02122F34[] = "/dat/bg/md_flame00.NCGR";
char data_02122F4C[] = "/dat/bg/md_flame00.NSCR";
char data_02122F64[] = "/dat/bg/mt_mchbg05.NSCR";
char data_02122F7C[] = "/dat/bg/mt_mchbg06.NCLR";
char data_02122F94[] = "/dat/bg/mt_mchbg06.NCGR";
char data_02122FAC[] = "/dat/bg/mt_mchbg06.NSCR";
char data_02122FC4[] = "/dat/bg/mt_mchbg07.NCLR";
char data_02122FDC[] = "/dat/bg/mt_mchbg07.NCGR";
char data_02122FF4[] = "/dat/bg/mt_mchbg07.NSCR";
char data_0212300C[] = "/dat/bg/bt_rng_box.NCLR";
char data_02123024[] = "/dat/bg/bt_rng_box.NCGR";
char data_0212303C[] = "/dat/bg/bt_rng_box.NSCR";
char data_02123054[] = "/dat/bg/t_charaall.NCLR";
char data_0212306C[] = "/dat/bg/t_charaall.NSCR";
char data_02123084[] = "/dat/bg/bt_lvup_pn.NCGR";
char data_0212309C[] = "/dat/bg/bt_lvup_pn.NSCR";
char data_021230B4[] = "/dat/bg/bt_lvup_pn.NCGR";
char data_021230CC[] = "/dat/bg/bt_lvup_pn.NSCR";
char data_021230E4[] = "/dat/bg/df_win00_m.NCLR";
char data_021230FC[] = "/dat/bg/t_charaall.NCGR";
char data_02123114[] = "/dat/bg/bt_all_pn04.NCGR";
char data_02123130[] = "/dat/bg/bt_all_pn04.NSCR";
char data_0212314C[] = "/dat/bg/bt_all_pn05.NCLR";
char data_02123168[] = "/dat/bg/bt_all_pn05.NCGR";
char data_02123184[] = "/dat/bg/bt_all_pn05.NSCR";
char data_021231A0[] = "/dat/bg/bt_all_pn05.NSCR";
char data_021231BC[] = "/dat/bg/df_win02d_m.NCLR";
char data_021231D8[] = "/dat/bg/bt_all_pn06.NCLR";
char data_021231F4[] = "/dat/bg/bt_all_pn06.NCGR";
char data_02123210[] = "/dat/bg/bt_all_pn06.NSCR";
char data_0212322C[] = "/dat/bg/bt_all_pn06.NCGR";
char data_02123248[] = "/dat/bg/bt_all_pn06.NSCR";
char data_02123264[] = "/dat/bg/bt_all_pn07.NCLR";
char data_02123280[] = "/dat/bg/bt_all_pn07.NCGR";
char data_0212329C[] = "/dat/bg/bt_all_pn07.NSCR";
char data_021232B8[] = "/dat/bg/bt_all_pn07.NCGR";
char data_021232D4[] = "/dat/bg/bt_all_pn07.NSCR";
char data_021232F0[] = "/dat/bg/bt_all_pn08.NCLR";
char data_0212330C[] = "/dat/bg/bt_all_pn08.NCGR";
char data_02123328[] = "/dat/bg/bt_all_pn08.NSCR";
char data_02123344[] = "/dat/bg/bt_all_pn08.NCGR";
char data_02123360[] = "/dat/bg/bt_all_pn08.NSCR";
char data_0212337C[] = "/dat/bg/bt_all_pn09.NCLR";
char data_02123398[] = "/dat/bg/bt_all_pn09.NCGR";
char data_021233B4[] = "/dat/bg/bt_all_pn09.NSCR";
char data_021233D0[] = "/dat/bg/bt_all_pn09.NCGR";
char data_021233EC[] = "/dat/bg/bt_all_pn09.NSCR";
char data_02123408[] = "/dat/bg/bt_all_pn10.NCLR";
char data_02123424[] = "/dat/bg/bt_all_pn10.NCGR";
char data_02123440[] = "/dat/bg/bt_all_pn10.NSCR";
char data_0212345C[] = "/dat/bg/bt_all_pn10.NSCR";
char data_02123478[] = "/dat/bg/df_mojisita.NCLR";
char data_02123494[] = "/dat/bg/df_mojisita.NCGR";
char data_021234B0[] = "/dat/bg/bt_all_pn11.NCGR";
char data_021234CC[] = "/dat/bg/bt_all_pn11.NSCR";
char data_021234E8[] = "/dat/bg/df_mojisita.NSCR";
char data_02123504[] = "/dat/bg/bt_all_pn11.NCGR";
char data_02123520[] = "/dat/bg/bt_all_pn11.NSCR";
char data_0212353C[] = "/dat/bg/bt_all_pn12.NCLR";
char data_02123558[] = "/dat/bg/bt_all_pn12.NCGR";
char data_02123574[] = "/dat/bg/bt_all_pn12.NSCR";
char data_02123590[] = "/dat/bg/bt_all_pn12.NCGR";
char data_021235AC[] = "/dat/bg/bt_all_pn12.NSCR";
char data_021235C8[] = "/dat/bg/bt_all_pn13.NCLR";
char data_021235E4[] = "/dat/bg/bt_all_pn13.NCGR";
char data_02123600[] = "/dat/bg/bt_all_pn13.NSCR";
char data_0212361C[] = "/dat/bg/bt_all_pn13.NCGR";
char data_02123638[] = "/dat/bg/bt_all_pn13.NSCR";
char data_02123654[] = "/dat/bg/bt_all_pn14.NCLR";
char data_02123670[] = "/dat/bg/bt_all_pn14.NCGR";
char data_0212368C[] = "/dat/bg/bt_all_pn14.NSCR";
char data_021236A8[] = "/dat/bg/bt_all_pn14.NCGR";
char data_021236C4[] = "/dat/bg/bt_all_pn14.NSCR";
char data_021236E0[] = "/dat/bg/bt_all_pn15.NCLR";
char data_021236FC[] = "/dat/bg/bt_all_pn15.NCGR";
char data_02123718[] = "/dat/bg/bt_all_pn15.NSCR";
char data_02123734[] = "/dat/bg/bt_all_pn15.NCGR";
char data_02123750[] = "/dat/bg/bt_all_pn15.NSCR";
char data_0212376C[] = "/dat/bg/bt_all_pn16.NCLR";
char data_02123788[] = "/dat/bg/bt_all_pn16.NCGR";
char data_021237A4[] = "/dat/bg/bt_all_pn16.NSCR";
char data_021237C0[] = "/dat/bg/bt_all_pn16.NCGR";
char data_021237DC[] = "/dat/bg/bt_all_pn16.NSCR";
char data_021237F8[] = "/dat/bg/bt_all_pn17.NCLR";
char data_02123814[] = "/dat/bg/bt_all_pn17.NCGR";
char data_02123830[] = "/dat/bg/bt_all_pn17.NSCR";
char data_0212384C[] = "/dat/bg/bt_all_pn17.NCGR";
char data_02123868[] = "/dat/bg/bt_all_pn17.NSCR";
char data_02123884[] = "/dat/bg/bt_all_pn18.NCLR";
char data_021238A0[] = "/dat/bg/bt_all_pn18.NCGR";
char data_021238BC[] = "/dat/bg/bt_all_pn18.NSCR";
char data_021238D8[] = "/dat/bg/bt_all_pn18.NCGR";
char data_021238F4[] = "/dat/bg/bt_all_pn18.NSCR";
char data_02123910[] = "/dat/bg/bt_all_pn11.NCLR";
char data_0212392C[] = "/dat/bg/bt_all_pn19.NCLR";
char data_02123948[] = "/dat/bg/bt_all_pn19.NCGR";
char data_02123964[] = "/dat/bg/bt_all_pn10.NCGR";
char data_02123980[] = "/dat/bg/bt_all_pn19.NSCR";
char data_0212399C[] = "/dat/bg/bt_all_pn19.NCGR";
char data_021239B8[] = "/dat/bg/bt_all_pn19.NSCR";
char data_021239D4[] = "/dat/bg/bt_all_pn20.NCLR";
char data_021239F0[] = "/dat/bg/bt_all_pn20.NCGR";
char data_02123A0C[] = "/dat/bg/bt_all_pn20.NSCR";
char data_02123A28[] = "/dat/bg/bt_all_pn20.NCGR";
char data_02123A44[] = "/dat/bg/bt_all_pn20.NSCR";
char data_02123A60[] = "/dat/bg/bt_all_pn21.NCLR";
char data_02123A7C[] = "/dat/bg/bt_all_pn21.NCGR";
char data_02123A98[] = "/dat/bg/bt_all_pn21.NSCR";
char data_02123AB4[] = "/dat/bg/bt_all_pn21.NCGR";
char data_02123AD0[] = "/dat/bg/bt_all_pn21.NSCR";
char data_02123AEC[] = "/dat/bg/bt_all_pn22.NCLR";
char data_02123B08[] = "/dat/bg/bt_all_pn22.NCGR";
char data_02123B24[] = "/dat/bg/bt_all_pn22.NSCR";
char data_02123B40[] = "/dat/bg/bt_all_pn22.NCGR";
char data_02123B5C[] = "/dat/bg/bt_all_pn22.NSCR";
char data_02123B78[] = "/dat/bg/bt_all_pn23.NCLR";
char data_02123B94[] = "/dat/bg/bt_all_pn23.NCGR";
char data_02123BB0[] = "/dat/bg/bt_all_pn23.NSCR";
char data_02123BCC[] = "/dat/bg/bt_all_pn23.NCGR";
char data_02123BE8[] = "/dat/bg/bt_all_pn23.NSCR";
char data_02123C04[] = "/dat/bg/bt_all_pn24.NCLR";
char data_02123C20[] = "/dat/bg/bt_all_pn24.NCGR";
char data_02123C3C[] = "/dat/bg/bt_all_pn24.NSCR";
char data_02123C58[] = "/dat/bg/bt_all_pn24.NCGR";
char data_02123C74[] = "/dat/bg/bt_all_pn24.NSCR";
char data_02123C90[] = "/dat/bg/bt_all_pn25.NCLR";
char data_02123CAC[] = "/dat/bg/bt_all_pn25.NCGR";
char data_02123CC8[] = "/dat/bg/bt_all_pn25.NSCR";
char data_02123CE4[] = "/dat/bg/bt_all_pn25.NCGR";
char data_02123D00[] = "/dat/bg/bt_all_pn25.NSCR";
char data_02123D1C[] = "/dat/bg/bt_all_pn26.NCLR";
char data_02123D38[] = "/dat/bg/bt_all_pn26.NCGR";
char data_02123D54[] = "/dat/bg/bt_all_pn26.NSCR";
char data_02123D70[] = "/dat/bg/bt_all_pn26.NCGR";
char data_02123D8C[] = "/dat/bg/bt_all_pn26.NSCR";
char data_02123DA8[] = "/dat/bg/bt_all_pn27.NCLR";
char data_02123DC4[] = "/dat/bg/bt_all_pn05.NCGR";
char data_02123DE0[] = "/dat/bg/bt_all_pn27.NCGR";
char data_02123DFC[] = "/dat/bg/bt_all_pn27.NSCR";
char data_02123E18[] = "/dat/bg/bt_all_pn27.NCGR";
char data_02123E34[] = "/dat/bg/bt_all_pn27.NSCR";
char data_02123E50[] = "/dat/bg/bt_all_pn28.NCLR";
char data_02123E6C[] = "/dat/bg/bt_all_pn28.NCGR";
char data_02123E88[] = "/dat/bg/bt_all_pn28.NSCR";
char data_02123EA4[] = "/dat/bg/bt_all_pn28.NCGR";
char data_02123EC0[] = "/dat/bg/bt_all_pn28.NSCR";
char data_02123EDC[] = "/dat/bg/bt_all_pn29.NCLR";
char data_02123EF8[] = "/dat/bg/bt_all_pn29.NCGR";
char data_02123F14[] = "/dat/bg/bt_all_pn29.NSCR";
char data_02123F30[] = "/dat/bg/bt_all_pn29.NCGR";
char data_02123F4C[] = "/dat/bg/bt_all_pn29.NSCR";
char data_02123F68[] = "/dat/bg/mshp01d_0_m.NCLR";
char data_02123F84[] = "/dat/bg/bt_all_pn30.NCLR";
char data_02123FA0[] = "/dat/bg/bt_all_pn30.NCGR";
char data_02123FBC[] = "/dat/bg/bt_all_pn30.NSCR";
char data_02123FD8[] = "/dat/bg/bt_all_pn30.NCGR";
char data_02123FF4[] = "/dat/bg/bt_all_pn30.NSCR";
char data_02124010[] = "/dat/bg/bt_all_pn31.NCLR";
char data_0212402C[] = "/dat/bg/bt_all_pn31.NCGR";
char data_02124048[] = "/dat/bg/bt_all_pn31.NSCR";
char data_02124064[] = "/dat/bg/bt_all_pn31.NCGR";
char data_02124080[] = "/dat/bg/bt_all_pn31.NSCR";
char data_0212409C[] = "/dat/bg/bt_all_pn32.NCLR";
char data_021240B8[] = "/dat/bg/bt_all_pn32.NCGR";
char data_021240D4[] = "/dat/bg/bt_all_pn32.NSCR";
char data_021240F0[] = "/dat/bg/bt_all_pn32.NCGR";
char data_0212410C[] = "/dat/bg/bt_all_pn32.NSCR";
char data_02124128[] = "/dat/bg/m_labo_bg_m.NCLR";
char data_02124144[] = "/dat/bg/m_labo_bg_m.NCGR";
char data_02124160[] = "/dat/bg/m_labo_bg_m.NCLR";
char data_0212417C[] = "/dat/bg/m_farm_bg_m.NCGR";
char data_02124198[] = "/dat/bg/bt_scanbg_m.NCLR";
char data_021241B4[] = "/dat/bg/bt_me_bak_m.NCLR";
char data_021241D0[] = "/dat/bg/bt_hlp_pn_m.NCLR";
char data_021241EC[] = "/dat/bg/bt_ndm_pn_m.NCLR";
char data_02124208[] = "/dat/bg/bt_exp_pn00.NCLR";
char data_02124224[] = "/dat/bg/bt_exp_pn00.NCGR";
char data_02124240[] = "/dat/bg/bt_exp_pn00.NSCR";
char data_0212425C[] = "/dat/bg/bt_exp_pn00.NCGR";
char data_02124278[] = "/dat/bg/bt_exp_pn00.NSCR";
char data_02124294[] = "/dat/bg/bt_exp_pn01.NCLR";
char data_021242B0[] = "/dat/bg/bt_exp_pn01.NCGR";
char data_021242CC[] = "/dat/bg/bt_exp_pn01.NSCR";
char data_021242E8[] = "/dat/bg/bt_exp_pn01.NCGR";
char data_02124304[] = "/dat/bg/bt_exp_pn01.NSCR";
char data_02124320[] = "/dat/bg/bt_exp_pn01.NCLR";
char data_0212433C[] = "/dat/bg/bt_all_pn01.NCLR";
char data_02124358[] = "/dat/bg/bt_all_pn01.NCGR";
char data_02124374[] = "/dat/bg/bt_all_pn01.NSCR";
char data_02124390[] = "/dat/bg/bt_all_pn01.NCGR";
char data_021243AC[] = "/dat/bg/bt_all_pn01.NSCR";
char data_021243C8[] = "/dat/bg/bt_all_pn02.NCLR";
char data_021243E4[] = "/dat/bg/bt_all_pn02.NCGR";
char data_02124400[] = "/dat/bg/bt_all_pn02.NSCR";
char data_0212441C[] = "/dat/bg/bt_all_pn02.NCGR";
char data_02124438[] = "/dat/bg/bt_all_pn02.NSCR";
char data_02124454[] = "/dat/bg/bt_all_pn03.NCLR";
char data_02124470[] = "/dat/bg/bt_all_pn03.NCGR";
char data_0212448C[] = "/dat/bg/bt_all_pn03.NSCR";
char data_021244A8[] = "/dat/bg/bt_all_pn03.NCGR";
char data_021244C4[] = "/dat/bg/bt_all_pn03.NSCR";
char data_021244E0[] = "/dat/bg/bt_all_pn04.NCLR";
char data_021244FC[] = "/dat/bg/bt_all_pn04.NCGR";
char data_02124518[] = "/dat/bg/bt_all_pn04.NSCR";
char data_02124534[] = "/dat/bg/t_menubg01_m.NCLR";
char data_02124550[] = "/dat/bg/mname_bg00_m.NCLR";
char data_0212456C[] = "/dat/bg/mtsin_bg00_m.NCLR";
char data_02124588[] = "/dat/bg/t_kk00logo_m.NCLR";
char data_021245A4[] = "/dat/bg/t_kk00logo_m.NCGR";
char data_021245C0[] = "/dat/bg/mtsin_bg_n_m.NCLR";
char data_021245DC[] = "/dat/bg/t_kk00logo_m.NSCR";
char data_021245F8[] = "/dat/bg/mtsin_bt00_m.NCLR";
char data_02124614[] = "/dat/bg/mtsin_bt00_m.NCGR";
char data_02124630[] = "/dat/bg/mtsin_bt00_m.NSCR";
char data_0212464C[] = "/dat/bg/mtsin_bt01_m.NCLR";
char data_02124668[] = "/dat/bg/mtsin_bt01_m.NCGR";
char data_02124684[] = "/dat/bg/mtsin_bt01_m.NSCR";
char data_021246A0[] = "/dat/bg/m_listbg00_m.NCLR";
char data_021246BC[] = "/dat/bg/t_kk01text_m.NCLR";
char data_021246D8[] = "/dat/bg/t_kk01text_m.NCGR";
char data_021246F4[] = "/dat/bg/t_kk01text_m.NSCR";
char data_02124710[] = "/dat/bg/t_charaall_m.NCLR";
char data_0212472C[] = "/dat/bg/t_charaall_m.NCGR";
char data_02124748[] = "/dat/bg/t_charaall_m.NSCR";
char data_02124764[] = "/dat/bg/bt_all_pn04_m.NCLR";
char data_02124780[] = "/dat/bg/bt_all_pn05_m.NCLR";
char data_0212479C[] = "/dat/bg/bt_all_pn06_m.NCLR";
char data_021247B8[] = "/dat/bg/bt_all_pn07_m.NCLR";
char data_021247D4[] = "/dat/bg/bt_all_pn08_m.NCLR";
char data_021247F0[] = "/dat/bg/bt_all_pn09_m.NCLR";
char data_0212480C[] = "/dat/bg/bt_all_pn10_m.NCLR";
char data_02124828[] = "/dat/bg/bt_all_pn11_m.NCLR";
char data_02124844[] = "/dat/bg/t_jftaiken_b3.NCLR";
char data_02124860[] = "/dat/bg/bt_all_pn12_m.NCLR";
char data_0212487C[] = "/dat/bg/bt_all_pn13_m.NCLR";
char data_02124898[] = "/dat/bg/bt_all_pn14_m.NCLR";
char data_021248B4[] = "/dat/bg/bt_all_pn15_m.NCLR";
char data_021248D0[] = "/dat/bg/t_jftaiken_b3.NCGR";
char data_021248EC[] = "/dat/bg/bt_all_pn16_m.NCLR";
char data_02124908[] = "/dat/bg/bt_all_pn17_m.NCLR";
char data_02124924[] = "/dat/bg/bt_all_pn18_m.NCLR";
char data_02124940[] = "/dat/bg/bt_all_pn19_m.NCLR";
char data_0212495C[] = "/dat/bg/t_jftaiken_b3.NSCR";
char data_02124978[] = "/dat/bg/bt_all_pn20_m.NCLR";
char data_02124994[] = "/dat/bg/bt_all_pn21_m.NCLR";
char data_021249B0[] = "/dat/bg/bt_all_pn22_m.NCLR";
char data_021249CC[] = "/dat/bg/bt_all_pn23_m.NCLR";
char data_021249E8[] = "/dat/bg/bt_all_pn24_m.NCLR";
char data_02124A04[] = "/dat/bg/bt_all_pn25_m.NCLR";
char data_02124A20[] = "/dat/bg/bt_all_pn26_m.NCLR";
char data_02124A3C[] = "/dat/bg/bt_all_pn27_m.NCLR";
char data_02124A58[] = "/dat/bg/bt_all_pn28_m.NCLR";
char data_02124A74[] = "/dat/bg/bt_all_pn29_m.NCLR";
char data_02124A90[] = "/dat/bg/bt_all_pn30_m.NCLR";
char data_02124AAC[] = "/dat/bg/bt_all_pn31_m.NCLR";
char data_02124AC8[] = "/dat/bg/bt_all_pn32_m.NCLR";
char data_02124AE4[] = "/dat/bg/t_00taiken_a1.NCLR";
char data_02124B00[] = "/dat/bg/t_00taiken_a1.NCGR";
char data_02124B1C[] = "/dat/bg/t_00taiken_a1.NSCR";
char data_02124B38[] = "/dat/bg/t_00taiken_b1.NCLR";
char data_02124B54[] = "/dat/bg/t_jftaiken_a3.NCLR";
char data_02124B70[] = "/dat/bg/t_00taiken_b1.NCGR";
char data_02124B8C[] = "/dat/bg/bt_exp_pn00_m.NCLR";
char data_02124BA8[] = "/dat/bg/bt_exp_pn01_m.NCLR";
char data_02124BC4[] = "/dat/bg/t_jftaiken_a3.NCGR";
char data_02124BE0[] = "/dat/bg/bt_exp_pn01_m.NCLR";
char data_02124BFC[] = "/dat/bg/bt_all_pn01_m.NCLR";
char data_02124C18[] = "/dat/bg/bt_all_pn02_m.NCLR";
char data_02124C34[] = "/dat/bg/bt_all_pn03_m.NCLR";
char data_02124C50[] = "/dat/bg/t_jftaiken_a3.NSCR";
char data_02124C6C[] = "/dat/bg/t_00taiken_b1.NSCR";

/* palette, characters, screen */
char *const data_02118320[3] = { data_02120DA4, data_0212038C, data_0211FDD8 };
char *const data_0211832C[3] = { data_0211FFB8, data_0212024C, data_0211FFCC };
char *const data_02118338[3] = { data_02120EC4, data_02122664, data_0212243C };
char *const data_02118344[3] = { data_02120A74, data_02120684, data_021206CC };
char *const data_02118350[3] = { data_021212CC, data_02122994, data_0212132C };
char *const data_0211835C[3] = { data_02123054, data_021230FC, data_0212306C };
char *const data_02118368[3] = { data_0211FF2C, data_0211FF7C, data_0211FF04 };
char *const data_02118374[3] = { data_02121074, data_0212108C, data_021210BC };
char *const data_02118380[3] = { data_021241B4, data_02122244, data_0212225C };
char *const data_0211838C[3] = { data_02122EEC, data_02122F1C, data_02122F64 };
char *const data_02118398[3] = { data_021249B0, data_02123B40, data_02123B5C };
char *const data_021183A4[3] = { data_02121DAC, data_02120184, data_0211FFE0 };
char *const data_021183B0[3] = { data_02123264, data_02123280, data_0212329C };
char *const data_021183BC[3] = { data_0211FF40, data_0211FF90, data_0211FF54 };
char *const data_021183C8[3] = { data_02122CAC, data_02122CC4, data_02122CDC };
char *const data_021183D4[3] = { data_02121FEC, data_02122004, data_02120864 };
char *const data_021183E0[3] = { data_02122634, data_0212261C, data_02122484 };
char *const data_021183EC[3] = { data_0211FA90, data_0211FAA4, data_0211FACC };
char *const data_021183F8[3] = { data_02122C64, data_02121674, data_0212168C };
char *const data_02118404[3] = { data_0211FB6C, data_0211FB80, data_0211FB94 };
char *const data_02118410[3] = { data_02124160, data_0212417C, data_02121E9C };
char *const data_0211841C[3] = { data_02124A74, data_02123F30, data_02123F4C };
char *const data_02118428[3] = { data_02124B54, data_02124BC4, data_02124C50 };
char *const data_02118434[3] = { data_02124AAC, data_02124064, data_02124080 };
char *const data_02118440[3] = { data_02120224, data_021216A4, data_021216BC };
char *const data_0211844C[3] = { data_02121464, data_021214C4, data_02121554 };
char *const data_02118458[3] = { data_02121524, data_0211FE64, data_021200E4 };
char *const data_02118464[3] = { data_02120378, data_0211FAB8, data_0211FA40 };
char *const data_02118470[3] = { data_02124B38, data_02124B70, data_02124C6C };
char *const data_0211847C[3] = { data_021206B4, data_02120A14, data_021209B4 };
char *const data_02118488[3] = { data_021248B4, data_02123734, data_02123750 };
char *const data_02118494[3] = { data_02120F3C, data_02120F54, data_02120F9C };
char *const data_021184A0[3] = { data_02121D04, data_02121D34, data_02121D4C };
char *const data_021184AC[3] = { data_02122BD4, data_02122C1C, data_02122C34 };
char *const data_021184B8[3] = { data_0211FE14, data_02120238, data_0211FE28 };
char *const data_021184C4[3] = { data_02121EB4, data_0211FE00, data_0212010C };
char *const data_021184D0[3] = { data_021212E4, data_02121344, data_0212135C };
char *const data_021184DC[3] = { data_0212297C, data_021212FC, data_02121314 };
char *const data_021184E8[3] = { data_02122F7C, data_02122F94, data_02122FAC };
char *const data_021184F4[3] = { data_02120D44, data_02120C6C, data_02120C84 };
char *const data_02118500[3] = { data_02123E50, data_02123E6C, data_02123E88 };
char *const data_0211850C[3] = { data_02122E44, data_02122E74, data_02122EA4 };
char *const data_02118518[3] = { data_02122E5C, data_02122124, data_02122E8C };
char *const data_02118524[3] = { data_02121DDC, data_02121DF4, data_02121E0C };
char *const data_02118530[3] = { data_0212314C, data_02123168, data_02123184 };
char *const data_0211853C[3] = { data_02124588, data_021245A4, data_021245DC };
char *const data_02118548[3] = { data_02124010, data_0212402C, data_02124048 };
char *const data_02118554[3] = { data_02120BF4, data_0212087C, data_02120C0C };
char *const data_02118560[3] = { data_0212337C, data_02123398, data_021233B4 };
char *const data_0211856C[3] = { data_0212216C, data_02121884, data_0212189C };
char *const data_02118578[3] = { data_021247D4, data_02123344, data_02123360 };
char *const data_02118584[3] = { data_0212201C, data_02122034, data_0212204C };
char *const data_02118590[3] = { data_021214DC, data_0212150C, data_0212153C };
char *const data_0211859C[3] = { data_02120804, data_0212081C, data_02120834 };
char *const data_021185A8[3] = { data_021247B8, data_021232B8, data_021232D4 };
char *const data_021185B4[3] = { data_02120954, data_0212096C, data_02120984 };
char *const data_021185C0[3] = { data_02121E54, data_02121E6C, data_02121E84 };
char *const data_021185CC[3] = { data_021216D4, data_021216EC, data_02121704 };
char *const data_021185D8[3] = { data_021223F4, data_0212240C, data_02122424 };
char *const data_021185E4[3] = { data_02121644, data_0212156C, data_02120F0C };
char *const data_021185F0[3] = { data_02123478, data_02123494, data_021234E8 };
char *const data_021185FC[3] = { data_0212270C, data_0212273C, data_02122754 };
char *const data_02118608[3] = { data_02120444, data_021207A4, data_021209CC };
char *const data_02118614[3] = { data_02124BFC, data_02124390, data_021243AC };
char *const data_02118620[3] = { data_0211FB1C, data_0211FC20, data_0211FB44 };
char *const data_0211862C[3] = { data_02124940, data_0212399C, data_021239B8 };
char *const data_02118638[3] = { data_021219BC, data_0212117C, data_0211FC5C };
char *const data_02118644[3] = { data_02121494, data_021214AC, data_02120080 };
char *const data_02118650[3] = { data_021206E4, data_021205DC, data_021205F4 };
char *const data_0211865C[3] = { data_0212165C, data_021202C4, data_021202D8 };
char *const data_02118668[3] = { data_021211C4, data_02120FB4, data_02120FCC };
char *const data_02118674[3] = { data_0212464C, data_02124668, data_02124684 };
char *const data_02118680[3] = { data_021222EC, data_02122304, data_0212231C };
char *const data_0211868C[3] = { data_021220F4, data_021208DC, data_021208F4 };
char *const data_02118698[3] = { data_021226C4, data_02122724, data_02122844 };
char *const data_021186A4[3] = { data_02124454, data_02124470, data_0212448C };
char *const data_021186B0[3] = { data_02121A64, data_02121A7C, data_02121A94 };
char *const data_021186BC[3] = { data_02124710, data_0212472C, data_02124748 };
char *const data_021186C8[3] = { data_021243C8, data_021243E4, data_02124400 };
char *const data_021186D4[3] = { data_021203A0, data_021218B4, data_021218CC };
char *const data_021186E0[3] = { data_02123F84, data_02123FA0, data_02123FBC };
char *const data_021186EC[3] = { data_021246BC, data_021246D8, data_021246F4 };
char *const data_021186F8[3] = { data_02123A60, data_02123A7C, data_02123A98 };
char *const data_02118704[3] = { data_021215FC, data_02121614, data_0212162C };
char *const data_02118710[3] = { data_02123B78, data_02123B94, data_02123BB0 };
char *const data_0211871C[3] = { data_0212090C, data_02120B4C, data_02120924 };
char *const data_02118728[3] = { data_02123AEC, data_02123B08, data_02123B24 };
char *const data_02118734[3] = { data_02120504, data_021205AC, data_02120624 };
char *const data_02118740[3] = { data_0212267C, data_02122694, data_021226AC };
char *const data_0211874C[3] = { data_02120654, data_02120A8C, data_0212066C };
char *const data_02118758[3] = { data_02124A20, data_02123D70, data_02123D8C };
char *const data_02118764[3] = { data_02121224, data_02121254, data_02121284 };
char *const data_02118770[3] = { data_02124994, data_02123AB4, data_02123AD0 };
char *const data_0211877C[3] = { data_02121794, data_021217AC, data_021217DC };
char *const data_02118788[3] = { data_02124320, data_02123084, data_0212309C };
char *const data_02118794[3] = { data_02121BFC, data_02121C14, data_02121C2C };
char *const data_021187A0[3] = { data_0212129C, data_021218E4, data_021212B4 };
char *const data_021187AC[3] = { data_02121D94, data_02121DC4, data_02121E24 };
char *const data_021187B8[3] = { data_02120D74, data_02120D8C, data_02120DBC };
char *const data_021187C4[3] = { data_02121374, data_0212138C, data_021213A4 };
char *const data_021187D0[3] = { data_02124BA8, data_021242E8, data_02124304 };
char *const data_021187DC[3] = { data_02122DB4, data_02122DCC, data_02122E14 };
char *const data_021187E8[3] = { data_02120260, data_02120274, data_021202B0 };
char *const data_021187F4[3] = { data_02121824, data_0212183C, data_0211FE3C };
char *const data_02118800[3] = { data_02121D1C, data_0211FD74, data_0211FD88 };
char *const data_0211880C[3] = { data_021245C0, data_021229F4, data_02122A0C };
char *const data_02118818[3] = { data_02122094, data_021220AC, data_021220C4 };
char *const data_02118824[3] = { data_02123C04, data_02123C20, data_02123C3C };
char *const data_02118830[3] = { data_02120BAC, data_02120AA4, data_02120B64 };
char *const data_0211883C[3] = { data_021223AC, data_02120BC4, data_02120C24 };
char *const data_02118848[3] = { data_02124C34, data_021244A8, data_021244C4 };
char *const data_02118854[3] = { data_021219EC, data_02121A04, data_02121A1C };
char *const data_02118860[3] = { data_02121944, data_0212195C, data_02121974 };
char *const data_0211886C[3] = { data_02120030, data_0212006C, data_02120008 };
char *const data_02118878[3] = { data_0212433C, data_02124358, data_02124374 };
char *const data_02118884[3] = { data_0212048C, data_02120534, data_0212063C };
char *const data_02118890[3] = { data_02122874, data_0212288C, data_021228A4 };
char *const data_0211889C[3] = { data_02124860, data_02123590, data_021235AC };
char *const data_021188A8[3] = { data_02120EDC, data_02120EF4, data_02120F24 };
char *const data_021188B4[3] = { data_02124828, data_02123504, data_02123520 };
char *const data_021188C0[3] = { data_021200BC, data_021200D0, data_021200F8 };
char *const data_021188CC[3] = { data_021210A4, data_021210D4, data_021210EC };
char *const data_021188D8[3] = { data_02124AE4, data_02124B00, data_02124B1C };
char *const data_021188E4[3] = { data_02122AFC, data_02122B14, data_02122B74 };
char *const data_021188F0[3] = { data_0212057C, data_0211FBA8, data_0211FBBC };
char *const data_021188FC[3] = { data_02121D7C, data_021201FC, data_02120210 };
char *const data_02118908[3] = { data_021237F8, data_02123814, data_02123830 };
char *const data_02118914[3] = { data_021204A4, data_021204BC, data_021204D4 };
char *const data_02118920[3] = { data_02121B6C, data_021203CC, data_021203E4 };
char *const data_0211892C[3] = { data_02123884, data_021238A0, data_021238BC };
char *const data_02118938[3] = { data_02123DA8, data_02123DE0, data_02123DFC };
char *const data_02118944[3] = { data_0212376C, data_02123788, data_021237A4 };
char *const data_02118950[3] = { data_02122AE4, data_02122B8C, data_02122BEC };
char *const data_0211895C[3] = { data_0212054C, data_021203FC, data_0212051C };
char *const data_02118968[3] = { data_0212285C, data_02120CFC, data_02120C9C };
char *const data_02118974[3] = { data_02124898, data_021236A8, data_021236C4 };
char *const data_02118980[3] = { data_02120E94, data_02120E4C, data_02120DD4 };
char *const data_0211898C[3] = { data_021221FC, data_0212213C, data_02122214 };
char *const data_02118998[3] = { data_02120CB4, data_0211FCE8, data_0211FCFC };
char *const data_021189A4[3] = { data_02120094, data_0211FEB4, data_021200A8 };
char *const data_021189B0[3] = { data_02120F6C, data_0211FCC0, data_02120288 };
char *const data_021189BC[3] = { data_02123EDC, data_02123EF8, data_02123F14 };
char *const data_021189C8[3] = { data_02121BB4, data_02121B9C, data_02121AC4 };
char *const data_021189D4[3] = { data_02124780, data_02123DC4, data_021231A0 };
char *const data_021189E0[3] = { data_02121CEC, data_0211FEF0, data_0211FEDC };
char *const data_021189EC[3] = { data_02122F04, data_02122F34, data_02122F4C };
char *const data_021189F8[3] = { data_0212249C, data_021224B4, data_021224E4 };
char *const data_02118A04[3] = { data_0212093C, data_021217F4, data_0212180C };
char *const data_02118A10[3] = { data_021201AC, data_02120314, data_021201C0 };
char *const data_02118A1C[3] = { data_02122514, data_0212252C, data_0212255C };
char *const data_02118A28[3] = { data_02122A9C, data_02122AB4, data_02122ACC };
char *const data_02118A34[3] = { data_02124BE0, data_021230B4, data_021230CC };
char *const data_02118A40[3] = { data_02123C90, data_02123CAC, data_02123CC8 };
char *const data_02118A4C[3] = { data_0212141C, data_02121434, data_0212147C };
char *const data_02118A58[3] = { data_02124B8C, data_0212425C, data_02124278 };
char *const data_02118A64[3] = { data_02121ECC, data_02121EE4, data_02120774 };
char *const data_02118A70[3] = { data_0212409C, data_021240B8, data_021240D4 };
char *const data_02118A7C[3] = { data_02124A58, data_02123EA4, data_02123EC0 };
char *const data_02118A88[3] = { data_02122CF4, data_02122D0C, data_02122D24 };
char *const data_02118A94[3] = { data_02124A04, data_02123CE4, data_02123D00 };
char *const data_02118AA0[3] = { data_021228BC, data_021228EC, data_02122934 };
char *const data_02118AAC[3] = { data_02122A24, data_02122A3C, data_02122A54 };
char *const data_02118AB8[3] = { data_02120CCC, data_02120CE4, data_02120C54 };
char *const data_02118AC4[3] = { data_02123408, data_02123424, data_02123440 };
char *const data_02118AD0[3] = { data_0212171C, data_0212210C, data_02122E2C };
char *const data_02118ADC[3] = { data_0211FA54, data_0211FAE0, data_0211FEA0 };
char *const data_02118AE8[3] = { data_02120C3C, data_02120AD4, data_02120B7C };
char *const data_02118AF4[3] = { data_021232F0, data_0212330C, data_02123328 };
char *const data_02118B00[3] = { data_02120FE4, data_02120FFC, data_0212105C };
char *const data_02118B0C[3] = { data_021208C4, data_02122D84, data_02122D9C };
char *const data_02118B18[3] = { data_021220DC, data_02122DE4, data_02122DFC };
char *const data_02118B24[3] = { data_02124844, data_021248D0, data_0212495C };
char *const data_02118B30[3] = { data_02122A6C, data_02122A84, data_0212144C };
char *const data_02118B3C[3] = { data_021245F8, data_02124614, data_02124630 };
char *const data_02118B48[3] = { data_021213D4, data_021213EC, data_02121404 };
char *const data_02118B54[3] = { data_021211F4, data_0212123C, data_0212126C };
char *const data_02118B60[3] = { data_0212174C, data_02122EBC, data_02122ED4 };
char *const data_02118B6C[3] = { data_02121FD4, data_02120300, data_02120198 };
char *const data_02118B78[3] = { data_0212264C, data_02122454, data_0212246C };
char *const data_02118B84[3] = { data_0212300C, data_02123024, data_0212303C };
char *const data_02118B90[3] = { data_0211FD9C, data_0211FFA4, data_0212033C };
char *const data_02118B9C[3] = { data_02121FBC, data_02120328, data_02120364 };
char *const data_02118BA8[3] = { data_02120474, data_0212045C, data_0212099C };
char *const data_02118BB4[3] = { data_02120D14, data_02120D2C, data_02120D5C };
char *const data_02118BC0[3] = { data_021230E4, data_02121A34, data_02121A4C };
char *const data_02118BCC[3] = { data_02122C04, data_021215CC, data_021215E4 };
char *const data_02118BD8[3] = { data_021241EC, data_021223DC, data_02122334 };
char *const data_02118BE4[3] = { data_02124A90, data_02123FD8, data_02123FF4 };
char *const data_02118BF0[3] = { data_0212456C, data_021226DC, data_021226F4 };
char *const data_02118BFC[3] = { data_02122154, data_02120BDC, data_021205C4 };
char *const data_02118C08[3] = { data_021228D4, data_02122904, data_0212291C };
char *const data_02118C14[3] = { data_02120DEC, data_02120E04, data_02120E1C };
char *const data_02118C20[3] = { data_02124A3C, data_02123E18, data_02123E34 };
char *const data_02118C2C[3] = { data_02121BE4, data_02121CBC, data_02121CD4 };
char *const data_02118C38[3] = { data_02122274, data_0212228C, data_021222A4 };
char *const data_02118C44[3] = { data_02124AC8, data_021240F0, data_0212410C };
char *const data_02118C50[3] = { data_0212237C, data_02122394, data_021223C4 };
char *const data_02118C5C[3] = { data_02124978, data_02123A28, data_02123A44 };
char *const data_02118C68[3] = { data_02124924, data_021238D8, data_021238F4 };
char *const data_02118C74[3] = { data_0212234C, data_02120B04, data_02120ABC };
char *const data_02118C80[3] = { data_02120F84, data_021219D4, data_021217C4 };
char *const data_02118C8C[3] = { data_0212222C, data_02120A2C, data_02120A44 };
char *const data_02118C98[3] = { data_0211FDEC, data_0212029C, data_02120120 };
char *const data_02118CA4[3] = { data_02121134, data_02121164, data_02121194 };
char *const data_02118CB0[3] = { data_02121C44, data_02121C5C, data_02121C74 };
char *const data_02118CBC[3] = { data_02124534, data_021225BC, data_02122604 };
char *const data_02118CC8[3] = { data_02121B24, data_02121B3C, data_02121B54 };
char *const data_02118CD4[3] = { data_02124128, data_02124144, data_02121E3C };
char *const data_02118CE0[3] = { data_021231D8, data_021231F4, data_02123210 };
char *const data_02118CEC[3] = { data_02121734, data_02121764, data_0212177C };
char *const data_02118CF8[3] = { data_02124764, data_02123114, data_02123130 };
char *const data_02118D04[3] = { data_0212060C, data_02121854, data_0212186C };
char *const data_02118D10[3] = { data_021208AC, data_02122064, data_0212207C };
char *const data_02118D1C[3] = { data_02120044, data_0211FFF4, data_02120058 };
char *const data_02118D28[3] = { data_021249CC, data_02123BCC, data_02123BE8 };
char *const data_02118D34[3] = { data_021207EC, data_0212084C, data_02120894 };
char *const data_02118D40[3] = { data_0211FD60, data_0211FDB0, data_0212001C };
char *const data_02118D4C[3] = { data_0211FBD0, data_0211FC34, data_0211FC0C };
char *const data_02118D58[3] = { data_02122184, data_0212219C, data_021221B4 };
char *const data_02118D64[3] = { data_02122D3C, data_02122D54, data_02122D6C };
char *const data_02118D70[3] = { data_021227B4, data_021227E4, data_0212282C };
char *const data_02118D7C[3] = { data_021204EC, data_0212072C, data_02120744 };
char *const data_02118D88[3] = { data_0212479C, data_0212322C, data_02123248 };
char *const data_02118D94[3] = { data_0212111C, data_02121AAC, data_0211FC70 };
char *const data_02118DA0[3] = { data_02124294, data_021242B0, data_021242CC };
char *const data_02118DAC[3] = { data_0212198C, data_021219A4, data_021213BC };
char *const data_02118DB8[3] = { data_021231BC, data_02121ADC, data_02121AF4 };
char *const data_02118DC4[3] = { data_02121104, data_0212114C, data_021211AC };
char *const data_02118DD0[3] = { data_02120E34, data_02120E64, data_02120EAC };
char *const data_02118DDC[3] = { data_021239D4, data_021239F0, data_02123A0C };
char *const data_02118DE8[3] = { data_021246A0, data_02122BA4, data_02122BBC };
char *const data_02118DF4[3] = { data_02123D1C, data_02123D38, data_02123D54 };
char *const data_02118E00[3] = { data_02120B34, data_02120564, data_02120B94 };
char *const data_02118E0C[3] = { data_021244E0, data_021244FC, data_02124518 };
char *const data_02118E18[3] = { data_02123654, data_02123670, data_0212368C };
char *const data_02118E24[3] = { data_021235C8, data_021235E4, data_02123600 };
char *const data_02118E30[3] = { data_021249E8, data_02123C58, data_02123C74 };
char *const data_02118E3C[3] = { data_021247F0, data_021233D0, data_021233EC };
char *const data_02118E48[3] = { data_021236E0, data_021236FC, data_02123718 };
char *const data_02118E54[3] = { data_0212353C, data_02123558, data_02123574 };
char *const data_02118E60[3] = { data_0211FBE4, data_0211FC48, data_0211FC84 };
char *const data_02118E6C[3] = { data_021214F4, data_0211FF68, data_0211FE78 };
char *const data_02118E78[3] = { data_02123910, data_021234B0, data_021234CC };
char *const data_02118E84[3] = { data_021248EC, data_021237C0, data_021237DC };
char *const data_02118E90[3] = { data_02124550, data_021225D4, data_021225EC };
char *const data_02118E9C[3] = { data_021206FC, data_02120714, data_0212075C };
char *const data_02118EA8[3] = { data_0211FE8C, data_0211FF18, data_021202EC };
char *const data_02118EB4[3] = { data_02123F68, data_02121C8C, data_02121CA4 };
char *const data_02118EC0[3] = { data_021241D0, data_021222BC, data_021222D4 };
char *const data_02118ECC[3] = { data_02121014, data_0212102C, data_02121044 };
char *const data_02118ED8[3] = { data_02124C18, data_0212441C, data_02124438 };
char *const data_02118EE4[3] = { data_0212392C, data_02123948, data_02123980 };
char *const data_02118EF0[3] = { data_02121B84, data_02121F14, data_02121BCC };
char *const data_02118EFC[3] = { data_02122C4C, data_02122C7C, data_02122C94 };
char *const data_02118F08[3] = { data_02122574, data_0212258C, data_021225A4 };
char *const data_02118F14[3] = { data_021207D4, data_021203B4, data_02120594 };
char *const data_02118F20[3] = { data_0212480C, data_02123964, data_0212345C };
char *const data_02118F2C[3] = { data_0211FEC8, data_021201D4, data_02120350 };
char *const data_02118F38[3] = { data_02124908, data_0212384C, data_02123868 };
char *const data_02118F44[3] = { data_02124208, data_02124224, data_02124240 };
char *const data_02118F50[3] = { data_02120E7C, data_02120170, data_0211FE50 };
char *const data_02118F5C[3] = { data_02121EFC, data_0212078C, data_021207BC };
char *const data_02118F68[3] = { data_02122B2C, data_02122B44, data_02122B5C };
char *const data_02118F74[3] = { data_02122364, data_02120B1C, data_02120AEC };
char *const data_02118F80[3] = { data_0211FBF8, data_0211FB30, data_0211FB58 };
char *const data_02118F8C[3] = { data_02124198, data_021221CC, data_021221E4 };
char *const data_02118F98[3] = { data_021224CC, data_021224FC, data_02122544 };
char *const data_02118FA4[3] = { data_021201E8, data_0211FCD4, data_0211FD4C };
char *const data_02118FB0[3] = { data_02121D64, data_021209E4, data_021209FC };
char *const data_02118FBC[3] = { data_0211FAF4, data_0211FA68, data_0211FA7C };
char *const data_02118FC8[3] = { data_0212294C, data_02120A5C, data_0212069C };
char *const data_02118FD4[3] = { data_021211DC, data_02122964, data_0212120C };
char *const data_02118FE0[3] = { data_021218FC, data_02121914, data_0212192C };
char *const data_02118FEC[3] = { data_02122FC4, data_02122FDC, data_02122FF4 };
char *const data_02118FF8[3] = { data_02121F2C, data_02121F44, data_02121F5C };
char *const data_02119004[3] = { data_02121584, data_0212159C, data_021215B4 };
char *const data_02119010[3] = { data_0212276C, data_02122784, data_0212279C };
char *const data_0211901C[3] = { data_021227CC, data_021227FC, data_02122814 };
char *const data_02119028[3] = { data_02120134, data_02120148, data_0212015C };
char *const data_02119034[3] = { data_02121F74, data_02121F8C, data_02121FA4 };
char *const data_02119040[3] = { data_0211FDC4, data_0211FCAC, data_0211FC98 };
char *const data_0211904C[3] = { data_02121B0C, data_02120414, data_0212042C };
char *const data_02119058[3] = { data_0211FD24, data_0211FD10, data_0211FD38 };
char *const data_02119064[3] = { data_0212487C, data_0212361C, data_02123638 };
char *const data_02119070[3] = { data_021229AC, data_021229C4, data_021229DC };
char *const data_0211907C[3] = { data_0211FA18, data_0211FA2C, data_0211FB08 };

/* no code of this module reads it; meaning unknown */
const u16 data_02119088[104] = {
    3, 5, 10, 13, 15, 17, 19, 21, 23, 25, 27, 29, 31,
    33, 35, 37, 39, 41, 43, 45, 47, 49, 51, 53, 55, 57,
    59, 61, 63, 65, 67, 69, 71, 73, 75, 77, 79, 81, 83,
    85, 87, 89, 92, 94, 96, 98, 102, 104, 109, 111, 113, 115,
    117, 119, 121, 123, 125, 130, 132, 134, 136, 138, 140, 142, 145,
    151, 153, 155, 160, 162, 168, 173, 178, 184, 186, 191, 193, 195,
    197, 199, 201, 204, 208, 218, 220, 222, 224, 226, 250, 252, 254,
    256, 258, 262, 264, 268, 270, 273, 275, 277, 279, 282, 65535, 0,
};

char *const *data_02124C88[286] = {
    data_0211871C, data_02118C80, data_02118A04, data_021185B4, data_02118BFC,
    data_02118D04, data_0211856C, data_02118EA8, data_02118FE0, data_02118860,
    data_02118D58, data_02118F8C, data_02118B84, data_0211898C, data_02118380,
    data_02118C38, data_02118EC0, data_02118680, data_02118BD8, data_02118F44,
    data_02118A58, data_02118DA0, data_021187D0, data_02118788, data_02118A34,
    data_02118878, data_02118614, data_021186C8, data_02118ED8, data_021186A4,
    data_02118848, data_02118E0C, data_02118CF8, data_02118530, data_021189D4,
    data_02118CE0, data_02118D88, data_021183B0, data_021185A8, data_02118AF4,
    data_02118578, data_02118560, data_02118E3C, data_02118AC4, data_02118F20,
    data_02118E78, data_021188B4, data_02118E54, data_0211889C, data_02118E24,
    data_02119064, data_02118E18, data_02118974, data_02118E48, data_02118488,
    data_02118944, data_02118E84, data_02118908, data_02118F38, data_0211892C,
    data_02118C68, data_02118EE4, data_0211862C, data_02118DDC, data_02118C5C,
    data_021186F8, data_02118770, data_02118728, data_02118398, data_02118710,
    data_02118D28, data_02118824, data_02118E30, data_02118A40, data_02118A94,
    data_02118DF4, data_02118758, data_02118938, data_02118C20, data_02118500,
    data_02118A7C, data_021189BC, data_0211841C, data_021186E0, data_02118BE4,
    data_02118548, data_02118434, data_02118A70, data_02118C44, data_02118368,
    data_021189E0, data_02118D40, data_021183BC, data_02118800, data_02119010,
    data_0211901C, data_02118890, data_02118C08, data_02118D94, data_02118638,
    data_0211874C, data_02118FC8, data_0211847C, data_02118FB0, data_021187A0,
    data_021184DC, data_0211832C, data_021188FC, data_021183A4, data_02118524,
    data_02118CD4, data_021185C0, data_02118410, data_02118B48, data_02118B30,
    data_02118D1C, data_02118644, data_021189A4, data_02118E6C, data_02118458,
    data_021184C4, data_02118D7C, data_02118A64, data_02118F68, data_02118DE8,
    data_02119004, data_02118BCC, data_02119028, data_02118B9C, data_02118B6C,
    data_02118A10, data_0211865C, data_0211859C, data_021183D4, data_02118440,
    data_021185CC, data_02118D10, data_02118818, data_02118B0C, data_02118B18,
    data_02118AD0, data_02118518, data_02118B60, data_021189EC, data_0211877C,
    data_02118C98, data_021187F4, data_021186D4, data_02118BA8, data_02118608,
    data_02118554, data_0211886C, data_021189B0, data_02118AE8, data_02118F74,
    data_02118854, data_02118BC0, data_021186B0, data_02118C50, data_021185D8,
    data_021189C8, data_02118DB8, data_02118338, data_02118B78, data_021183E0,
    data_021184F4, data_021185F0, data_02118FA4, data_02119058, data_02118998,
    data_02118620, data_02118F80, data_02118914, data_02118F08, data_02118E90,
    data_02118CC8, data_02118B90, data_02118320, data_02118404, data_021188F0,
    data_021184B8, data_02118F50, data_02118EF0, data_02118794, data_02118CB0,
    data_02118EB4, data_02118740, data_02118BF0, data_021185FC, data_02118ECC,
    data_02118374, data_02118D70, data_02118AA0, data_02118CA4, data_02118FD4,
    data_02118764, data_02118350, data_02119070, data_0211880C, data_02118AAC,
    data_02118B3C, data_02118A28, data_02118674, data_021188C0, data_02118E9C,
    data_02118F5C, data_02118FF8, data_02119034, data_02118704, data_021183F8,
    data_021183C8, data_02118A88, data_02118D64, data_021187DC, data_0211850C,
    data_0211838C, data_021184E8, data_02118FEC, data_02118884, data_02118C8C,
    data_02118830, data_02118C74, data_02118E00, data_0211883C, data_02118F14,
    data_02118920, data_0211895C, data_0211904C, data_021189F8, data_02118A1C,
    data_02118AB8, data_02118BB4, data_021187B8, data_02118C14, data_02118DD0,
    data_021188A8, data_02118494, data_02118668, data_02118B00, data_021188CC,
    data_02118DC4, data_02118B54, data_021184D0, data_021187C4, data_02118A4C,
    data_02118590, data_021188E4, data_021184AC, data_02118EFC, data_02118584,
    data_021187E8, data_02118CEC, data_02118F2C, data_02118DAC, data_0211835C,
    data_021186BC, data_02118980, data_02118968, data_02118F98, data_02118CBC,
    data_02118D4C, data_021185E4, data_02118650, data_021184A0, data_02118344,
    data_021187AC, data_0211844C, data_021183EC, data_02118D34, data_0211868C,
    data_02118FBC, data_02118464, data_02119040, data_0211907C, data_02118ADC,
    data_02118698, data_0211853C, data_02118950, data_021186EC, data_02118428,
    data_02118B24, data_02118C2C, data_021188D8, data_02118470, data_02118734,
    data_02118E60,
};
