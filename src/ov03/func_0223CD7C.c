#include "types.h"

/* isPush (dwcutilui scenesetlist.c): four-loop hit test of the address settings rows */

typedef struct {
    u16 coords[4];
} AddrRect;

typedef struct {
    u8 coords[8];
} ButtonRect;

extern u8 data_0225027C[];
extern u16 data_02253AF0;
extern AddrRect data_0224FE1C;
extern u8 data_0224FE34[];
extern AddrRect data_0224FE2C;
extern AddrRect data_0224FE24;
extern ButtonRect data_0224FED4[];

s32 sub_0224bdf8(void *);
s32 sub_0224bcd8(void *);
s32 sub_02000d98(s32, s32);

s32 func_ov03_0223CD7C(void)
{
    AddrRect rect;
    s32 top;
    s32 i;

    if (sub_0224bdf8(data_0225027C) == 0) {
        return 0xe;
    }
    top = sub_02000d98(data_02253AF0, 0x1d);
    rect = data_0224FE1C;
    for (i = 0; i < 4; i++) {
        if (top != 2 && top != 6 && sub_0224bcd8(rect.coords)) {
            return data_0224FE34[top];
        }
        top++;
        rect.coords[1] += 0x1d;
    }
    top = sub_02000d98(data_02253AF0, 0x1d);
    for (i = 0; i < 4; i++) {
        if (top == 2) {
            rect = data_0224FE2C;
            rect.coords[1] += i * 0x1d;
            if (sub_0224bcd8(rect.coords)) {
                return 2;
            }
            rect = data_0224FE24;
            rect.coords[1] += i * 0x1d;
            if (sub_0224bcd8(rect.coords)) {
                return 3;
            }
            break;
        }
        top++;
    }
    top = sub_02000d98(data_02253AF0, 0x1d);
    for (i = 0; i < 4; i++) {
        if (top == 6) {
            rect = data_0224FE2C;
            rect.coords[1] += i * 0x1d;
            if (sub_0224bcd8(rect.coords)) {
                return 7;
            }
            rect = data_0224FE24;
            rect.coords[1] += i * 0x1d;
            if (sub_0224bcd8(rect.coords)) {
                return 8;
            }
            break;
        }
        top++;
    }
    for (i = 0; i < 3; i++) {
        if (sub_0224bdf8(data_0224FED4[i].coords)) {
            return i + 0xb;
        }
    }
    return 0xe;
}
