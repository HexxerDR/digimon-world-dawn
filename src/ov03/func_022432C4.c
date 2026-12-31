#include "types.h"
#include "ov03_h.h"
extern u8 data_ov003_02253b40[];
extern void func_ov03_02243294(void);

void sub_0224cd08(s32, void *, s32, s32);

void func_ov03_022432C4(s32 a)
{
    *(s32 *)data_ov003_02253b40 = a;
    sub_0224cd08(1, (void *)func_ov03_02243294, 0, 0x78);
}
