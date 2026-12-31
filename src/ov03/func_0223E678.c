#include "types.h"
#include "nitro_hwreg.h"

// name in pokediamond's asm: ov13_0222DC?? (unnamed in the pokediamond listing; template not used)

/* Loads a file and hands it to an upload function. Declared as returning a number although it returns nothing useful:
   accepted for this function only. acww's matching source declares its loader as s32 without a
   return, and the five calls give the five generated instructions that are missing with void. */
s32 sub_0222fcb8(const char *path, void (*load)(const void *src, u32 offset, u32 size));
char *sub_0222fd00(const char *path);                                        /* DWCi_Char */
void *sub_02249f1c(const char *path, u32 *size, int align);                  /* DWCi_ARClReadEx */
void sub_0224345c(const void *screen);                                       /* DWCi_SCREENlInit */
void sub_02243414(void);                                                     /* DWCi_SCREENlRenew */
void func_02003688(const void *src, u32 offset, u32 size);                   /* GX_LoadOBJPltt */
void func_02002E84(const void *src, u32 offset, u32 size);                   /* GX_LoadBG3Char */
void func_02002F54(const void *src, u32 offset, u32 size);                   /* GX_LoadBG2Char */
void func_02003758(const void *src, u32 offset, u32 size);                   /* GX_LoadBGPltt */
void func_020031C4(const void *src, u32 offset, u32 size);                   /* GX_LoadBG3Scr */

extern u8 *data_02253AF4;
extern const char data_02250D98[];
extern const char data_02250DAC[];
extern const char data_02250DC4[];
extern const char data_02250DDC[];

/* NitroSDK gx_bgcnt.h (pokebw2 gx.h:1372, 1404) */
typedef enum { GX_BG_SCRSIZE_TEXT_256x256 = 0 } GXBGScrSizeText;
typedef enum { GX_BG_COLORMODE_16 = 0 } GXBGColorMode;
typedef enum { GX_BG_SCRBASE_0x7000 = 14 } GXBGScrBase;
typedef enum { GX_BG_CHARBASE_0x18000 = 6 } GXBGCharBase;

static inline void G2_SetBG2ControlText(GXBGScrSizeText screenSize, GXBGColorMode colorMode, GXBGScrBase screenBase,
                                        GXBGCharBase charBase)
{
    reg_G2_BG2CNT = (u16)((reg_G2_BG2CNT & (3 | 0x40)) | (screenSize << 14) | (colorMode << 7) | (screenBase << 8) |
                          (charBase << 2));
}
static inline void G2S_SetBG0Priority(int priority)
{
    reg_G2S_DB_BG0CNT = (u16)((reg_G2S_DB_BG0CNT & ~3) | (priority << 0));
}
static inline void G2S_SetBG1Priority(int priority)
{
    reg_G2S_DB_BG1CNT = (u16)((reg_G2S_DB_BG1CNT & ~3) | (priority << 0));
}
static inline void G2_SetBG0Priority(int priority)
{
    reg_G2_BG0CNT = (u16)((reg_G2_BG0CNT & ~3) | (priority << 0));
}
static inline void G2_SetBG1Priority(int priority)
{
    reg_G2_BG1CNT = (u16)((reg_G2_BG1CNT & ~3) | (priority << 0));
}
static inline void G2_SetBG2Priority(int priority)
{
    reg_G2_BG2CNT = (u16)((reg_G2_BG2CNT & ~3) | (priority << 0));
}
static inline void G2_SetBG3Priority(int priority)
{
    reg_G2_BG3CNT = (u16)((reg_G2_BG3CNT & ~3) | (priority << 0));
}

typedef struct Work_0223E678 {
    u8 pad_00[8];
    void *backScreen;  /* 0x08 */
    void *palettes[2]; /* 0x0c */
} Work_0223E678;

void func_ov03_0223E678(void)
{
    char backPath[] = "char/jb3ListBack.nsc.l";
    char palettePath[] = "char/ybBgStep2.ncl.l";
    char litPalettePath[] = "char/ybBgStep21.ncl.l";

    G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x7000, GX_BG_CHARBASE_0x18000);
    sub_0222fcb8("char/ybObjKb.ncl.l", func_02003688);
    sub_0222fcb8("char/jbBgStep2.ncg.l", func_02002E84);
    sub_0222fcb8("char/jbBgStep21.ncg.l", func_02002F54);
    sub_0222fcb8(palettePath, func_02003758);
    sub_0222fcb8("char/jb3List.nsc.l", func_020031C4);
    ((Work_0223E678 *)data_02253AF4)->backScreen = sub_02249f1c(sub_0222fd00(backPath), 0, 4);
    sub_0224345c(((Work_0223E678 *)data_02253AF4)->backScreen);
    sub_02243414();
    ((Work_0223E678 *)data_02253AF4)->palettes[0] = sub_02249f1c(sub_0222fd00(palettePath), 0, 4);
    ((Work_0223E678 *)data_02253AF4)->palettes[1] = sub_02249f1c(sub_0222fd00(litPalettePath), 0, 4);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(2);
    G2_SetBG2Priority(3);
    G2_SetBG3Priority(2);
}