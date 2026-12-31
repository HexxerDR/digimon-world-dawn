#include "types.h"

extern s32 data_02134984[];

void sub_02007478(s32, void *, s32);
void sub_0200748c(s32, s32, s32);

s32 func_arm9_02029BEC(s32 a, s32 b)
{
    if (data_02134984[0] != 2) {
        return 0;
    }
    data_02134984[0] = 4;
    data_02134984[9] = a;
    data_02134984[10] = b;
    data_02134984[19] = 7;
    data_02134984[20] = 0;
    sub_02007478(0, (void *)data_02134984[7], data_02134984[8]);
    sub_0200748c(data_02134984[9], data_02134984[7], b);
    return 1;
}
