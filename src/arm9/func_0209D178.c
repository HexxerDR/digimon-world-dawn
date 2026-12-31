#include "types.h"

extern u8 *data_021F50D8;
extern u8 data_0212A8C8[];

s32 sub_0209b888(void);
void sub_0209f518(s32, void *, s32);
void sub_020C2810(void);
void sub_0209cd20(s32);
void sub_020bee44(s32);

s32 func_arm9_0209D178(void)
{
    u8 *s;
    s32 st;

    if (data_021F50D8 == 0 || sub_0209b888() != 0 || ((st = *(s32 *)((s = data_021F50D8) + 0x24)) != 5 && st != 6))
    {
        return -1;
    }
    if (s[0x361] == 0)
    {
        sub_0209f518(1, data_0212A8C8, 0);
        sub_020C2810();
        sub_0209cd20(3);
        return 1;
    }
    s[0x2d] = 1;
    sub_020bee44(*(s32 *)data_021F50D8);
    data_021F50D8[0x2d] = 0;
    return 0;
}



