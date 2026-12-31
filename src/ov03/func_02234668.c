#include "types.h"

extern s32 data_02253A78;

extern s32 sub_0222b2d8(void *);
extern void sub_02006fdc(void);

s32 func_ov03_02234668(void)
{
    u8 buf[0xec];
    s32 st;

    st = *(s32 *)data_02253A78;
    switch (st) {
    case 0:
    case 1:
    case 3:
    case 5:
        return 0;
    case 2:
        return 1;
    case 4:
        return 2;
    case 6:
        if (sub_0222b2d8(buf) != 1) {
            sub_02006fdc();
        }
        if (*(s32 *)(buf + 0x20) >= 0 && *(s32 *)(buf + 0x20) <= 3) {
            if (*(s32 *)(buf + 0x24) == 1) {
                return 3;
            }
        }
        return 5;
    case 7:
        return 4;
    }
}

