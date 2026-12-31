#include "types.h"
#include "arm9_ca.h"

s32 func_arm9_020307B4(s32 a)
{
    switch (a) {
    case 1:
        if (func_arm9_0202EAFC(0xbbf) != 0) {
            return 7;
        }
        return 6;
    case 0:
        if (func_arm9_0202EAFC(0xbbf) != 0) {
            return 3;
        }
        return 2;
    }
    return a;
}
