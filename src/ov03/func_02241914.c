#include "types.h"
#include "nitro_hwreg.h"

typedef volatile u16 vu16;
extern u8 data_0224FFDC[];
extern u8 data_02250F68[];
extern u8 data_02250F80[];
extern u8 data_02250F98[];
extern u8 data_02002F54[];
extern u8 data_02003758[];
extern u8 data_02003294[];
extern s32 data_02253B24;
extern void sub_0222fcb8(void *, void *);
extern s32 sub_0222fd00(void *);
extern void *sub_02249f1c(s32, void *, s32);

typedef struct { u8 b[22]; } Blob;

void func_ov03_02241914(void)
{
    Blob buf;
    buf = *(Blob *)data_0224FFDC;
    sub_0222fcb8(data_02250F68, data_02002F54);
    sub_0222fcb8(data_02250F80, data_02003758);
    sub_0222fcb8(data_02250F98, data_02003294);
    data_02253B24 = (s32)sub_02249f1c(sub_0222fd00(&buf), (void *)0, 4);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}
