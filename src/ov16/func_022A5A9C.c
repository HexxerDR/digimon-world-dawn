#include "types.h"

typedef struct {
    u32 w[12];
} Blk64;

extern u8 data_022A5EC0[];
extern u8 data_022A5EF0[];
extern u8 data_022A5F20[];

extern void sub_0204E82C(s32, s32);
extern void sub_0204E848(s32, s32);
extern u8 sub_0204E8D4(s32, s32, s32);
extern u8 sub_0204F510(void *);
extern s32 sub_0203D440(s16);
extern void sub_02051724(u8, s32, s32, s8, s32, s32, s32, s32, s32);
extern s8 sub_0205014C(u16, s16, s16, u16, s32, s32, s32, s32, u8, s8);
extern void *sub_020CD158(s32);
extern s32 sub_020CD308(void *);
extern void sub_02050368(u8, s8, s16);

void func_ov16_022A5A9C(u8 *self)
{
    Blk64 blk;
    s32 i;
    s32 off;
    s32 j;

    sub_0204E82C(0, 1);
    sub_0204E848(0, 1);
    self[0x26] = sub_0204E8D4(0x97, 0x97 - 0x98, 2);

    *(Blk64 *)&blk = *(Blk64 *)data_022A5EC0;
    ((u8 *)&blk)[12] = self[0x26];
    self[0x27] = sub_0204F510(&blk);
    sub_02051724(self[0x27], 2, 3, 0xB, 0xE, sub_0203D440(0x236C), 0, 2, 0x80);

    *(Blk64 *)&blk = *(Blk64 *)data_022A5EF0;
    ((u8 *)&blk)[12] = self[0x26];
    self[0x28] = sub_0204F510(&blk);

    sub_0205014C(0xF0, 0x80, 0x60, 0, 0, 0, 1, 5, self[0x28], 0);

    i = 0;
    j = 2;
    off = 0;
    do {
        s32 *ptr = (s32 *)sub_020CD158(i);
        if (*ptr != 0) {
            s32 t = sub_020CD308(ptr);
            sub_02051724(self[0x28], 1, j, 0xD, 2, t, off, 2, 0x84);
        }
        i++;
        off += 0x1A;
        j += 2;
    } while (i < 4);

    *(Blk64 *)&blk = *(Blk64 *)data_022A5F20;
    self[0x29] = sub_0204F510(&blk);

    sub_0205014C(0x16E, 0x10, 0xC0, 8, 0, 0, 0, 0, self[0x29], 1);
    sub_0205014C(0x16F, 0x38, 0xC0, 8, 0, 0, 0, 0, self[0x29], 0);
    sub_0205014C(0x256, 0x80, 0x28, 6, 0, 0, 0, 4, self[0x29], 2);
    sub_0205014C(0x256, 0x80, 0x48, 6, 0, 0, 0, 2, self[0x29], 3);
    sub_0205014C(0x256, 0x80, 0x68, 6, 0, 0, 0, 6, self[0x29], 4);

    if (*(s16 *)(self + 0x2C) == 0) {
        sub_02050368(self[0x29], 2, 5);
    }
    if (*(s16 *)(self + 0x2C) == 1) {
        sub_02050368(self[0x29], 3, 3);
    }
    if (*(s16 *)(self + 0x2C) != 2) {
        return;
    }
    sub_02050368(self[0x29], 4, 7);
}

