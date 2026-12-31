#include "types.h"

typedef struct {
    u32 w[12];
} Blk64;

extern s32 data_022A7E00[];
extern u8 data_022A7D30[];
extern u8 data_022A7D90[];
extern u8 data_022A7D60[];

extern s32 sub_02082478(s32);
extern s32 sub_0204F510(void *);
extern s32 sub_0203D440(s16);
extern void sub_02051724(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void sub_0205014C(s32, s32, s32, s32, s32, s32, s32, s32, s32, s8);
extern void sub_0204F99C(s32);

void func_ov17_022A55D8(s32 mode)
{
    u8 *self;
    Blk64 blk;
    s32 t;
    s32 i;

    self = (u8 *)sub_02082478(data_022A7E00[0]);

    switch (mode) {
    case 0:
        *(Blk64 *)&blk = *(Blk64 *)data_022A7D30;
        *(s16 *)&blk = 1;
        ((u8 *)&blk)[12] = *(s16 *)(self + 0x38);
        *(s32 *)(self + 0x2C) = sub_0204F510(&blk);

        *(Blk64 *)&blk = *(Blk64 *)data_022A7D90;
        ((u8 *)&blk)[12] = *(s16 *)(self + 0x38);
        *(s32 *)(self + 0x30) = sub_0204F510(&blk);

        *(Blk64 *)&blk = *(Blk64 *)data_022A7D60;
        ((u8 *)&blk)[12] = *(s16 *)(self + 0x38);
        *(s32 *)(self + 0x34) = sub_0204F510(&blk);

        t = sub_0203D440(0x233B);
        sub_02051724(*(s32 *)(self + 0x2C), 0, 1, 0x20, 2, t, 0, 0, 0x84);

        t = sub_0203D440(0x2339);
        sub_02051724(*(s32 *)(self + 0x34), 3, 1, 9, 8, t, 0, 2, 0x80);

        t = sub_0203D440((s16)(*(s32 *)(self + 0x3C) + 0x33C + 0x2000));
        sub_02051724(*(s32 *)(self + 0x30), 1, 1, 0xC, 0xC, t, 0, 2, 0x80);

        sub_0205014C(0x16F, 0x38, 0xC0, 1, 0, 0x40, 1, 0, *(s32 *)(self + 0x34), 6);
        sub_0205014C(0x16E, 0x10, 0xC0, 1, 0, 0x40, 1, 0, *(s32 *)(self + 0x34), 7);
        sub_0205014C(0x15F, 0x3E7, 0x3E7, 3, 0, 0x40, 1, 0, *(s32 *)(self + 0x34), 1);
        sub_0205014C(0x15F, 0x3E7, 0x3E7, 3, 0, 0x40, 1, 2, *(s32 *)(self + 0x34), 0);

        for (i = 0; i < 4; i++) {
            sub_0205014C(0x203, 0x18, 0x37 + i * 0x10, 2, 0, 0x40, 1, 0, *(s32 *)(self + 0x34), (s8)(i + 2));
        }
        break;
    case 1:
        sub_0204F99C(*(s32 *)(self + 0x30));
        sub_0204F99C(*(s32 *)(self + 0x34));
        sub_0204F99C(*(s32 *)(self + 0x2C));
        break;
    }
}
