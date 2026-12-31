#include "types.h"

// name in pokediamond's asm: ov13_0222F5B4 (template DWCUtilApSearch_CheckScan, dwcutilui scenesetsearch.c)

typedef struct ApEntry {
    u8 pad[0x28];
    u8 security;
    u8 pad29;
} ApEntry;

void sub_02244d2c(void);
s32 sub_02243e80(ApEntry **);
void sub_02246a40(s32, s32, s32, s32, s32);
void sub_02244d90(s32);
void sub_0222f7c8(void);
void sub_02233b00(void *);

extern u16 data_02253B0C;
extern u8 data_02253B08;
extern u8 data_0223FEEC[];
extern u8 data_02240064[];

void func_ov03_022400F8(void)
{
    ApEntry *entries;
    s32 count;
    s32 i;

    data_02253B0C++;
    if (data_02253B0C < 300) {
        return;
    }
    sub_02244d2c();
    count = sub_02243e80(&entries);
    if (count == 0) {
        data_02253B08 = 2;
        sub_02246a40(0xf, 1, 1, -1, 0);
        sub_02244d90(0x12);
        sub_0222f7c8();
        sub_02233b00(data_0223FEEC);
        return;
    }
    for (i = 0; i < count; i++) {
        if (entries[i].security != 2) {
            break;
        }
    }
    if (i == count) {
        data_02253B08 = 3;
        sub_02246a40(0xe, 1, 1, -1, 0);
        sub_02244d90(0x12);
        sub_0222f7c8();
        sub_02233b00(data_0223FEEC);
        return;
    }
    data_02253B08 = 1;
    sub_02244d90(0xf);
    sub_02233b00(data_02240064);
}
