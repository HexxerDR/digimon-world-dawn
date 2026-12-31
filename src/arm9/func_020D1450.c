#include "types.h"
#include "arm9_ha.h"

typedef struct {
    u8 pad[0x1c];
    u32 f1c;
    u32 f20;
} Ha1450;

void func_arm9_020D1450(Ha1450 *o, u32 v)
{
    if (o->f20 != (v & 0x7000)) {
        o->f20 = o->f1c & 0x7000;
    }
    o->f1c = v;
}
