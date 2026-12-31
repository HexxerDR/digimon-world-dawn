#include "types.h"

extern u32 sub_02080aec(void);
extern u32 sub_02080abc(void);

s32 func_arm9_020CCBDC(u32 a, s32 b)
{
    if (a == (a & sub_02080aec())) {
        if (b == 0) {
            return 1;
        }
        if (a == (a & sub_02080abc())) {
            return 1;
        }
    }
    return 0;
}
