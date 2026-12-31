#include "types.h"

typedef struct {
    u8 pad0[0x30];
    s32 w30;
} O020D0680;

s32 func_arm9_020D0680(O020D0680 *o)
{
    o->w30 = 1;
    return 0;
}
