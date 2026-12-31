#include "types.h"

/* no template: struct filled through a callee into a 0x18-byte stack temp, copied out in 8-byte pairs */
typedef unsigned long long u64;

typedef struct {
    u64 x;
    u64 y;
    u64 z;
} Tmp24;

typedef struct {
    u64 x;
    u64 y;
    s32 flag;
} Dst20;

void func_020A9970(Tmp24 *t);

void func_arm9_020A9FC0(Dst20 *d)
{
    Tmp24 t;

    func_020A9970(&t);
    d->x = t.x;
    d->y = t.y;
    if (t.x == 0) {
        d->flag = 0;
    } else {
        d->flag = 1;
    }
}
