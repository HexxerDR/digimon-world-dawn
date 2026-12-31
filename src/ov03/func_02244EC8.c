#include "types.h"
#include "ov03_hb.h"

extern s32 data_02251140[];
extern void *data_02253B58;
extern void func_02244E7C(void);
extern s32 sub_0222fd00(s32);
extern void *sub_02249f1c(s32, void *, s32);
extern void sub_0224cd08(s32, void *, s32, s32);

void func_ov03_02244EC8(s32 idx)
{
    s32 r = sub_0222fd00(data_02251140[idx]);
    data_02253B58 = sub_02249f1c(r, 0, 4);
    sub_0224cd08(1, (void *)func_02244E7C, 0, 0x78);
}
