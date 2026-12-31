#include "types.h"
#include "ov08_x.h"

void func_020517E8(u8, s32, s32, s16, s32, s32, s32, s32, s32, s32, u16);

void func_ov08_02285A4C(u8 *p, s32 i, s32 a, s32 b, s16 c, u16 d, s32 e, s32 f)
{
    func_020517E8((p + i)[0xCA], a, b, c, 2, f, d << 1, 8, 3, 2, e);
}
