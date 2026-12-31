#include "types.h"

void func_arm9_02099C98(u8 *self);
void sub_020981cc(void);
void sub_02004ed4(u8 *p);
extern s32 data_021F502C[];
extern s32 data_021F5038[];

void func_arm9_0209B048(void)
{
    u8 *r1;

    if (data_021F502C[0] == 0) {
        return;
    }
    if (data_021F5038[0] != 0) {
        func_arm9_02099C98((u8 *)data_021F5038[0]);
    }
    sub_020981cc();
    r1 = (u8 *)data_021F502C[0];
    if (*(s32 *)(r1 + 0x1188) != 0) {
        sub_02004ed4(r1 + 0x111c);
    }
    *(s32 *)((u8 *)data_021F502C[0] + 0x1004) = -7;
}
