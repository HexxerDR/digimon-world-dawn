#include "types.h"
#include "arm9_ha.h"

void func_arm9_020EDE20(u8 *p);
s32 func_arm9_020EDF48(void *);
void sub_020ede88(u8 *);
void sub_020ee22c(u8 *);

void func_arm9_020EDE20(u8 *p)
{
    *(s32 *)(p + 0x20) = 0;
    sub_020ede88(p);
    func_arm9_020EDF48(p);
    sub_020ee22c(p);
}
