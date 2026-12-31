#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad[2];
    u8 b2;
    s8 b3;
    s8 b4;
    s8 b5;
} P020CECE0;

extern P020CECE0 *sub_020cebc0(void);
extern u16 Rand(u16 n);

s32 func_arm9_020CECE0(void)
{
    P020CECE0 *p = sub_020cebc0();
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

