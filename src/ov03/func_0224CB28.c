#include "types.h"
#include "ov03_hb.h"

extern s32 data_02253BD8[];
extern s32 sub_020012f0(void);
extern s32 sub_020012dc(void);
extern s32 sub_020012b8(void);
extern s32 sub_02001294(void);
extern s32 sub_02001280(void);
extern s32 sub_0200126c(void);
extern s32 sub_02001258(void);
extern s32 sub_0200121c(void);
extern s32 sub_02001208(void);
extern s32 sub_020011e0(void);
extern s32 sub_020011b8(void);
extern s32 sub_02001244(void);
extern s32 sub_02001230(void);
extern s32 sub_020017a4(s32);
extern void sub_0224c960(void);

void func_ov03_0224CB28(void)
{
    data_02253BD8[0] = sub_020012f0();
    data_02253BD8[1] = sub_020012dc();
    data_02253BD8[2] = sub_020012b8();
    data_02253BD8[3] = sub_02001294();
    data_02253BD8[4] = sub_02001280();
    data_02253BD8[5] = sub_0200126c();
    data_02253BD8[6] = sub_02001258();
    data_02253BD8[7] = sub_0200121c();
    data_02253BD8[8] = sub_02001208();
    data_02253BD8[9] = sub_020011e0();
    data_02253BD8[10] = sub_020011b8();
    data_02253BD8[11] = sub_02001244();
    data_02253BD8[12] = sub_02001230();
    sub_020017a4(data_02253BD8[11]);
    sub_0224c960();
}
