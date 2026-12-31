#include "types.h"

void sub_02098ab8(u8 *self, u8 *p, s32 n);
void sub_02099268(u8 *self, u8 *p);
void sub_02007528(u8 *self, u8 v, s32 n);
extern s32 data_02129938[];
extern s32 data_02129950[];

void func_arm9_020996A4(u8 *self)
{
    void (*cb)(void *, s32, s32);

    cb = (void (*)(void *, s32, s32))*(s32 *)(self + 0x1014);
    if (self == 0) {
        return;
    }
    sub_02098ab8(self, self + 0x1a34, 0x20);
    sub_02099268(self, self + 0x1a04);
    sub_02099268(self, self + 0x19f4);
    if (*(s32 *)(self + 0x19c8) != 0) {
        cb(data_02129938, *(s32 *)(self + 0x19c8), 0);
        *(s32 *)(self + 0x19c8) = 0;
    }
    if (*(s32 *)(self + 0x19cc) != 0) {
        cb(data_02129950, *(s32 *)(self + 0x19cc), 0);
        *(s32 *)(self + 0x19cc) = 0;
    }
    sub_02007528(self, 0, 0x1c10);
}

