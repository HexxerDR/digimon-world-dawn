#include "types.h"

// name in pokediamond's asm: ov13_02230EC4 (template DWCi_SceneSetSelectWay, shape 0.66, used as a guide)

u8 *sub_02244ca8(void);
s32 sub_02233a78(void);
void sub_02241914(void);
void sub_0222fff0(void);
void sub_0222f9dc(s32, s32, s32);
void sub_0222fc68(s32);
s32 sub_02233a40(s32);
void sub_0222fda0(s32, s32, s32, s32);
void sub_02233b00(void *);

extern s8 data_02253B18;
extern u8 data_02253B20;
extern s8 data_02253B1C;
extern s8 data_0224FFD4[];
extern u16 data_02250054[][4][4];
extern u8 data_022418B8[];

void func_ov03_02241A08(void)
{
    u8 *e;

    e = sub_02244ca8();
    data_02253B20 = 0;
    if (data_02253B18 == 0) {
        data_02253B18 = 1;
    }

    if (sub_02233a78() != 0) {
        if (data_02253B1C == 2) {
            data_02253B1C = 0;
        }
        if (data_02253B18 == 2) {
            data_02253B18 = 1;
        }
    }

    sub_02241914();
    sub_0222fff0();
    sub_0222f9dc(0x32, data_0224FFD4[sub_02233a78()], e[0xf4] + 1);
    sub_0222fc68(1);
    sub_0222fda0(data_02250054[sub_02233a40(1)][data_02253B1C][0],
                 data_02250054[sub_02233a40(1)][data_02253B1C][2],
                 data_02250054[sub_02233a40(1)][data_02253B1C][1],
                 data_02250054[sub_02233a40(1)][data_02253B1C][3]);
    sub_02233b00(data_022418B8);
}

