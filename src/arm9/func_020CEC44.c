#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad[2];
    u8 b2;
    s8 b3;
    s8 b4;
    s8 b5;
} P020CEC44;

extern P020CEC44 *sub_020cea24(void);
extern u16 Rand(u16 n);

s32 func_arm9_020CEC44(void)
{
    P020CEC44 *p = sub_020cea24();
    u8 a, b, c, d;
    s32 r;
    if (p == 0) {
        return 1;
    }
    a = p->b2;
    b = a + p->b3;
    c = b + p->b4;
    d = c + p->b5;
    r = Rand(10000) % 100;
    if (r < a) {
        return 0;
    }
    if (r < b) {
        return 1;
    }
    if (r < c) {
        return 2;
    }
    if (r < d) {
        return 3;
    }
    return 1;
}
