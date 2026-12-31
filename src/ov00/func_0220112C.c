#include "types.h"
#include "nitro_hwreg.h"

/* The map's scroll settings, one group per background layer. */
typedef struct Cfg0220112C {
    u8 pad0[8];
    s16 scale0;         /* 0x08 */
    s16 blend0;         /* 0x0A */
    u8 padC[8];
    s16 scale1;         /* 0x14 */
    s16 blend1;         /* 0x16 */
    u8 pad18[8];
    s16 scale2;         /* 0x20 */
    s16 blend2;         /* 0x22 */
    s16 evb;            /* 0x24 */
    s16 eva;            /* 0x26 */
    u16 layers;         /* 0x28 */
} Cfg0220112C;

typedef struct Screen0220112C {
    u16 w;
    u16 h;
} Screen0220112C;

/* The files of a map's background layer (DWDS struct MapLayerFiles). */
typedef struct MapLayerFiles {
    void *palette;
    void *chars;
    Screen0220112C *screen;
} MapLayerFiles;

/* Defined here: the ROM reaches all of them from the one literal 0x022172D4, sizes ascending (docs/RECIPES.md). They are the
   file variables of this source file, the same as in func_02200CD0.c; the definition order gives the ROM's order in
   memory. */
u16 data_ov00_022172D4 = 0;
s16 data_ov00_022172DC = 0;
u16 data_ov00_022172DA = 0;
s16 data_ov00_022172D6 = 0;
s16 data_ov00_022172DE = 0;
s16 data_ov00_022172D8 = 0;
Screen0220112C *data_ov00_02217308 = 0; /* sub screen: second layer's screen */
void *data_ov00_0221730C = 0;           /* main screen: second layer's palette */
void *data_ov00_022172FC = 0;           /* sub screen: second layer's characters */
void *data_ov00_022172F8 = 0;           /* sub screen: second layer's palette */
Screen0220112C *data_ov00_022172F4 = 0; /* sub screen: first layer's screen */
void *data_ov00_022172E4 = 0;           /* sub screen: first layer's characters */
void *data_ov00_022172EC = 0;           /* sub screen: first layer's palette */
Screen0220112C *data_ov00_022172F0 = 0; /* main screen: second layer's screen */
void *data_ov00_02217304 = 0;           /* main screen: second layer's characters */
void *data_ov00_02217310 = 0;           /* no user found; the ROM has these 4 bytes here */
Screen0220112C *data_ov00_022172E0 = 0; /* main screen: first layer's screen */
void *data_ov00_022172E8 = 0;           /* main screen: first layer's characters */
void *data_ov00_02217300 = 0;           /* main screen: first layer's palette */
MapLayerFiles data_ov00_02217320 = {0}; /* sub screen: second layer's files */
MapLayerFiles data_ov00_02217314 = {0}; /* sub screen: first layer's files */
MapLayerFiles data_ov00_0221732C = {0}; /* main screen: second layer's files */
MapLayerFiles data_ov00_02217338 = {0}; /* main screen: first layer's files */

extern Cfg0220112C *D_0218A86C;
extern const char **D_0221353C[];
extern const char **D_02213118[];
extern const char *D_02213960[];
extern const char D_0220EED4[];
extern const char D_0220EEE0[];
extern const char D_0220EEEC[];
extern const char D_0220EEF8[];
extern const char D_0220EF04[];
extern const char D_0220EF10[];
extern const char D_0220EF1C[];

void sub_0207df58(char *dst, const char *fmt, const char *name);
void sub_0207dd30(void *out, const char *path);
void sub_0207de44(void *out, const char *path);
void sub_02002860(u32 reg, s32 plane1, s32 plane2, s32 eva, s32 evb);

/* Loads the sub screen's map: scroll settings, blending, background control and the two layers' files. */
void func_ov00_0220112C(s32 idx)
{
    char path[0x40];
    const char **files0 = D_0221353C[idx];
    const char **files1 = D_02213118[idx];
    s32 plane1;
    s32 plane2;

    data_ov00_02217314.palette = 0;
    data_ov00_02217314.chars = 0;
    data_ov00_02217314.screen = 0;
    data_ov00_02217320.palette = 0;
    data_ov00_02217320.chars = 0;
    data_ov00_02217320.screen = 0;
    data_ov00_022172EC = 0;
    data_ov00_022172E4 = 0;
    data_ov00_022172F4 = 0;
    data_ov00_022172F8 = 0;
    data_ov00_022172FC = 0;
    data_ov00_02217308 = 0;
    D_0218A86C = 0;
    sub_0207df58(path, D_0220EED4, D_02213960[idx]);
    sub_0207dd30(&D_0218A86C, path);

    if (D_0218A86C->blend0 != 0 || D_0218A86C->blend1 != 0 || D_0218A86C->blend2 != 0) {
        plane2 = 0x20;
        if (D_0218A86C->blend0 == 0) {
            plane1 = 0;
            plane2 |= 4;
            if (D_0218A86C->blend1 == 0) {
                plane2 |= 8;
                if (D_0218A86C->blend2 == 0) {
                    plane2 |= 2;
                } else {
                    plane1 = 2;
                    if (D_0218A86C->layers >= 2) {
                        plane2 |= 0x10;
                    }
                }
            } else {
                plane1 = 8;
                if (D_0218A86C->layers >= 3) {
                    plane2 |= 0x10;
                }
            }
        } else {
            plane1 = 4;
        }
        sub_02002860(REG_DB_BLDCNT_ADDR, plane1, plane2, D_0218A86C->eva, D_0218A86C->evb);
    } else {
        reg_G2S_DB_BLDCNT = 0;
    }

    if (D_0218A86C->scale0 == 0x400) {
        reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & 0x43) | 0x4004;
        reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & 0x43) | 0x420c;
        reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & 0x43) | 0x4410;
        reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & 0x43) | 0x4614;
    } else if (D_0218A86C->scale1 == 0x400) {
        reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & 0x43) | 0x4004;
        reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & 0x43) | 0x4208;
        reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & 0x43) | 0x4410;
        reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & 0x43) | 0x4614;
    } else if (D_0218A86C->scale2 == 0x400) {
        reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & 0x43) | 0x4004;
        reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & 0x43) | 0x4208;
        reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & 0x43) | 0x440c;
        reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & 0x43) | 0x4614;
    }

    if (files0 != 0) {
        if (files0[0] != 0) {
            sub_0207df58(path, D_0220EEE0, files0[0]);
            sub_0207de44(&data_ov00_02217314.palette, path);
            data_ov00_022172EC = data_ov00_02217314.palette;
        }
        if (files0[1] != 0) {
            sub_0207df58(path, D_0220EEEC, files0[1]);
            sub_0207de44(&data_ov00_02217314.chars, path);
            data_ov00_022172E4 = data_ov00_02217314.chars;
        }
        if (files0[2] != 0) {
            sub_0207df58(path, D_0220EEF8, files0[2]);
            sub_0207dd30(&data_ov00_02217314.screen, path);
            data_ov00_022172F4 = data_ov00_02217314.screen;
            data_ov00_022172F4->w = data_ov00_022172F4->w / 8u;
            data_ov00_022172F4->h = data_ov00_022172F4->h / 8u;
        }
    }
    if (files1 != 0) {
        if (files1[0] != 0) {
            sub_0207df58(path, D_0220EF04, files1[0]);
            sub_0207de44(&data_ov00_02217320.palette, path);
            data_ov00_022172F8 = data_ov00_02217320.palette;
        }
        if (files1[1] != 0) {
            sub_0207df58(path, D_0220EF10, files1[1]);
            sub_0207de44(&data_ov00_02217320.chars, path);
            data_ov00_022172FC = data_ov00_02217320.chars;
        }
        if (files1[2] != 0) {
            sub_0207df58(path, D_0220EF1C, files1[2]);
            sub_0207dd30(&data_ov00_02217320.screen, path);
            data_ov00_02217308 = data_ov00_02217320.screen;
            data_ov00_02217308->w = data_ov00_02217308->w / 8u;
            data_ov00_02217308->h = data_ov00_02217308->h / 8u;
        }
    }
}
