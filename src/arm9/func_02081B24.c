#include "types.h"
#include "arm9_lib9.h"

extern s16 data_02126F94[];

void func_arm9_02081B24(s16 a)
{
    s16 t = data_02126F94[1];
    if (t >= 0) {
        data_02126F94[0] = t;
    } else {
        data_02126F94[0] = a;
    }
}
