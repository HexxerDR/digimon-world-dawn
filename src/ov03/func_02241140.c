#include "types.h"
#include "nitro_hwreg.h"

// dwcutilui initGraphics (older scene; name in pokediamond's asm: ov13_022305FC)

void sub_0222fcb8(const char *, void *);
s32 sub_0222fd00(char *);
void *sub_02249f1c(s32, void *, s32);
void sub_0224ba38(s32, s32);

extern char data_02250F10[];
extern u8 data_02003688[];
extern char data_02250F24[];
extern u8 data_02002F54[];
extern char data_02250F3C[];
extern u8 data_02003758[];
extern char data_02250F54[];
extern u8 data_02003294[];
extern u8 *data_02253B14;

void func_ov03_02241140(void)
{
    char palettePath[] = "char/ybBgStep11.ncl.l";

    sub_0222fcb8(data_02250F10, data_02003688);
    sub_0222fcb8(data_02250F24, data_02002F54);
    sub_0222fcb8(data_02250F3C, data_02003758);
    sub_0222fcb8(data_02250F54, data_02003294);
    *(void **)data_02253B14 = sub_02249f1c(sub_0222fd00(palettePath), NULL, 4);
    sub_0224ba38(1, 0x10);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}
