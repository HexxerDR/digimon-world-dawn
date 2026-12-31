#include "types.h"
#include "nitro_hwreg.h"

extern u8 data_022AB378[];
extern u16 data_021F7C38[];

void sub_0202eb88(s32);
void sub_02049d94(s32, s32, s32, s32);
void sub_02049e24(s32, s32, s32, s32);
void sub_0204b62c(s32, s16, s16);
void sub_0204b64c(s32, s16, s16);
void sub_0207f158(u8 *, s32, s32, s32);
void sub_0207f194(u8 *, s32, s32, s32);
s32 sub_0204d1b0(s16, s16, s16, s32, s32);
s32 sub_0204d180(s16, s16, s16, s32, s32);
u8 sub_0204ef08(s32, s32, s32);
u8 sub_0204edbc(s32, s32, s32);
void sub_0204e848(s32, s32);
void sub_0204e82c(s32, s32);
void sub_020cc4c8(u32, s32);
s32 sub_0202e9d0(void);

typedef struct { s32 a; u16 b; u16 c; u32 d[3]; } Ent14;

extern Ent14 data_022ABA08[5];
extern Ent14 data_022ABA6C[50];
extern Ent14 data_021393DC[50];

void func_ov13_022A85D0(u8 *p)
{
    s32 i;
    u8 j;
    u8 cnt;
    u16 *reg;

    *(u16 *)(p + 0x60) = 0;
    *(u16 *)(p + 0x62) = 0;
    *(u16 *)(p + 0x8e) = 0;
    *(u16 *)(p + 0xa2) = 0;
    sub_0202eb88(0xd);
    reg = (u16 *)REG_POWCNT_ADDR;
    {
        u16 t = *reg;
        t &= ~0x8000;
        *reg = t;
    }
    sub_02049d94(0, 1, 2, 3);
    sub_02049e24(0, 1, 2, 3);
    i = 0;
    do {
        sub_0204b62c(i, 0, 0);
        sub_0204b64c(i, 0, 0);
        i++;
    } while (i < 4);
    sub_0207f158(p + 0x1c, 0x59, 3, 0xd);
    sub_0207f194(p + 0x34, 0x59, 3, 0xd);
    *(s32 *)(p + 0x4c) = sub_0204d1b0(0xd2, 0xe, 6, 1, 0x2710);
    *(s32 *)(p + 0x54) = sub_0204d180(0xd2, 0xe, 6, 1, 0x2710);
    *(u8 *)(p + 0x9f) = sub_0204ef08(2, -1, 0xe);
    *(u8 *)(p + 0x9e) = sub_0204edbc(2, -1, 0xe);
    sub_0204e848(0, 1);
    sub_0204e82c(0, 1);
    sub_020cc4c8((u32)data_022AB378, 0x13);

    *(u8 *)(p + 0xa6) = 0;
    for (j = 0; j < 5; j++) {
        if (data_021F7C38[j] != 0xffff) {
            data_022ABA08[j].a = sub_0202e9d0();
        } else {
            data_022ABA08[j].a = 0;
        }
        data_022ABA08[j].b = data_021F7C38[j];
    }
    __memcpy(data_022ABA6C, data_021393DC, sizeof(data_022ABA6C));

    cnt = 0;
    for (j = 0; j < 5; j++) {
        if (data_022ABA08[j].a != 0) {
            cnt++;
        }
    }
    *(u8 *)(p + 0xa4) = cnt;

    cnt = 0;
    for (j = 0; j < 50; j++) {
        if (data_022ABA6C[j].a != 0) {
            cnt++;
        }
    }
    *(u8 *)(p + 0xa5) = cnt;
    *(u8 *)(p + 0xa7) = *(u8 *)(p + 0xa5) > 6 ? *(u8 *)(p + 0xa5) - 6 : 0;
}