#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u16 a;
    u16 b;
    u16 c;
    u16 d;
} S20D1348;

extern S20D1348 sub_0202b618(s32);
extern S20D1348 sub_0202b6e8(s32);

S20D1348 func_arm9_020D1348(s32 flag, s32 x)
{
    if (flag != 0) {
        return sub_0202b618(x);
    }
    return sub_0202b6e8(x);
}
