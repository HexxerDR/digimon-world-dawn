#include "types.h"

typedef struct { u16 h[0x82]; } B104;

extern u8 *data_02253A48;
extern u8 data_02253A44;
extern u8 data_0224FC14[];
extern u8 data_02233840[];
extern u8 data_02233834[];

extern s32 sub_0224bb24(s32, s32);
extern void sub_02007444(u16, void *, s32);
extern void sub_020075bc(void *, void *, s32);
extern void sub_02006e00(void *);
extern void sub_02006fdc(void);
extern s32 sub_0222a89c(void *, void *);

void func_ov03_0223391C(void)
{
    u8 buf[0x104];
    u8 *p;

    data_02253A48 = (u8 *)sub_0224bb24(0x26C, 4);
    data_02253A44 = 0;
    sub_02007444(0, buf, 0x104);
    buf[0] = 0x50;
    *(u16 *)(buf + 2) = 0xC;
    sub_020075bc(data_0224FC14, buf + 4, 0xC);

    *(u16 *)data_02253A48 = 3;
    p = data_02253A48;
    *(B104 *)(p + 2) = *(B104 *)buf;

    *(u16 *)(p + 0x106) = 1;
    *(s16 *)(data_02253A48 + 0x108) = -1;
    *(u16 *)(data_02253A48 + 0x10A) = 1;
    *(s16 *)(data_02253A48 + 0x10C) = -1;
    *(s16 *)(data_02253A48 + 0x10E) = -1;
    sub_02006e00(data_02253A48 + 0x110);

    if (sub_0222a89c(data_02233840, data_02233834) == 0) {
        return;
    }
    sub_02006fdc();
}

