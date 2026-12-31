#include "types.h"
#include "ov00_t.h"

extern s32 func_0202EAFC(s16);

s32 func_ov00_021FC034(s32 k)
{
    s32 r = 0;
    switch (k) {
    case 0:
        r = 1;
        break;
    case 1:
        if (func_0202EAFC(0x47) != 0 || func_0202EAFC(0x49) != 0) r = 1;
        break;
    case 2:
        if (func_0202EAFC(0x48) != 0) r = 1;
        break;
    }
    return r;
}
