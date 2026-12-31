#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x32];
    s16 h32;
    s16 h34;
    s16 h36;
    s16 h38;
} O0207E918;

s32 func_arm9_0207E918(O0207E918 *o)
{
    s32 a;
    s32 t;
    s32 r;
    s32 h;

    a = o->h36;
    t = (s16)((s16)(o->h32 + a / 2) % 256);
    if (o != 0) {
        r = o->h32 % a;
        h = o->h38 / 2;
        if (r <= h || r >= a - h) {
            return (s16)(t / a);
        }
        return -1;
    }
    return -1;
}

