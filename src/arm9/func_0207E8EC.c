#include "types.h"
#include "arm9_j.h"

u8 *func_arm9_0207EB8C(void);

s16 func_arm9_0207E8EC(void) {
    s16 *o = (s16 *)func_arm9_0207EB8C();
    if (o == 0) {
        return 0;
    }
    return (s16)(o[0x32 / 2] + o[0x3c / 2]);
}
