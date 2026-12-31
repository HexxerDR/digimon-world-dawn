#include "types.h"
#include "nitro_hwreg.h"

extern u8 data_0224FC74[];
extern u8 data_0224FC8C[];
extern u8 data_02250B44[];
extern u8 data_02002F54[];
extern u8 data_02250B5C[];
extern u8 data_02003294[];
extern void *data_02253A94;

void sub_0222fcb8(void *, void *);
s32 sub_0222fd00(s32);
void *sub_02249f1c(s32, void *, s32);
typedef struct { unsigned long long a; unsigned long long b; u16 c; u16 d; } Info_020a9970;
void sub_020a9970(Info_020a9970 *);
void sub_020075bc(void *, void *, s32);
void sub_02005ce4(void *, s32);
void sub_02003758(void *, s32, s32);
void sub_02249ee0(void *);

void func_ov03_02236350(void)
{
    char bufA[] = "char/ybBgOption.ncl.l";
    char bufB[] = "char/ybBgOption1.ncl.l";
    Info_020a9970 v;
    u8 *p;
    u8 *q;
    s32 i;
    u8 *base;

    sub_0222fcb8(data_02250B44, data_02002F54);
    sub_0222fcb8(data_02250B5C, data_02003294);
    data_02253A94 = sub_02249f1c(sub_0222fd00((s32)bufB), 0, 4);
    base = sub_02249f1c(sub_0222fd00((s32)bufA), 0, 4);

    sub_020a9970(&v);
    if (v.a == 0) {
        p = base + 0xc0;
        q = base + 0x40;
        for (i = 0; i < 2; i++) {
            sub_020075bc(p, q, 0x20);
            p += 0x20;
            q += 0x20;
        }
    }
    sub_02005ce4(base, 0x200);
    sub_02003758(base, 0, 0x200);
    sub_02249ee0(base);

    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}
