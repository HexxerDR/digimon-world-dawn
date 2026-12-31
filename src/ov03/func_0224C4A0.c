#include "types.h"
#include "ov03_h.h"

extern s32 data_02253BD0;

s32 func_ov03_0224C4A0(s32 a, s32 b)
{
    return data_02253BD0 + (a << 10) + (b << 3);
}
