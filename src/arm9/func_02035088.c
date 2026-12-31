#include "types.h"
#include "arm9_ca.h"

typedef struct { u8 pad[0x1c]; s8 a[4]; s32 b[3]; } E35088;
extern E35088 *sub_02034760(s16);

s32 func_arm9_02035088(u8 *p)
{
    s32 r;
    s32 i;
    E35088 *e;
    e = sub_02034760((s8)p[0x1f]);
    r = 1;
    i = 0;
    do {
        if (sub_0203514c(e->a[i], e->b[i], (s32)p, 0) == 0) {
            r = 0;
            break;
        }
        i++;
    } while (i < 3);
    return r;
}
