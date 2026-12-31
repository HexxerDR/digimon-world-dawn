#include "types.h"
#include "arm9_cb.h"
typedef struct { s32 a; s32 b; s32 c; s32 d; } E;
void func_arm9_0207D54C(E *p, u32 n)
{
    u32 i;
    if (p == 0) {
        return;
    }
    i = 0;
    if (i < n) {
        for (; i < n; i++) {
            p->b = 0;
            p->c = 0;
            p->a = -1;
            p->d = 0;
            p++;
        }
    }
    p->a = 0;
    p->b = 0;
    p->c = 0;
    p->d = 0;
}
