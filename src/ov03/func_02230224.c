#include "types.h"
extern void func_ov03_02230108(void);

extern u8 *sub_0224bb48(s32, s32);
extern s32 sub_0224a998(s32, s32);
extern s32 sub_0224cd08(s32, void *, s32, s32);
typedef struct { u16 lo : 10; u16 f : 2; u16 hi : 4; } HW;
extern u8 data_0224F828[];
extern u16 data_0224F824[];
extern u8 *data_02253A38;

void func_ov03_02230224(s32 p)
{
    u32 *q;
    s32 r;

    if (data_02253A38 != 0) {
        return;
    }
    data_02253A38 = sub_0224bb48(12, 4);
    data_02253A38[8] = (u8)p;
    r = sub_0224a998(0, data_0224F828[p << 2]);
    *(s32 *)data_02253A38 = r;

    q = *(u32 **)data_02253A38;
    *q = (*q & 0xfe00ff00) | (data_0224F824[1] & 0xff) | ((data_0224F824[0] & 0x1ff) << 16);

    q = *(u32 **)data_02253A38;
    ((HW *)((u8 *)q + 4))->f = 2;

    *(s32 *)(data_02253A38 + 4) = sub_0224cd08(0, (void *)func_ov03_02230108, 0, 0x78);
}
