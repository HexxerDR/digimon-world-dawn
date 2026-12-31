#include "types.h"
#include "arm9_ca.h"

s32 func_arm9_020307FC(s32 a)
{
    switch (a) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 3: case 5: return 3;
    case 4: return 4;
    default: while (1) {}
    }
}
