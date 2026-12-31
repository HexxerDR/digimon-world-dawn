#include "types.h"
#include "arm9_bb.h"

typedef struct S34E {
    u8 pad0[0x40];
    s32 f40;
    s16 f44;
    s16 f46;
    s16 f48;
    s16 f4a;
    s16 f4c;
    s16 f4e;
    s16 f50;
    s16 f52;
} S34E;

typedef struct O34E {
    u8 pad0[0x3c];
    s32 f3c;
    s32 f40;
    s16 f44;
    s16 f46;
    s16 f48;
    s16 f4a;
    s16 f4c;
    s16 f4e;
    s16 f50;
    s16 f52;
} O34E;

void func_arm9_02034E2C(O34E *o, s32 x, S34E s)
{
    x = (s16)(x / 2 + 0x9c4);
    o->f40 = o->f40 + (s.f40 / 5 + (x * s.f40 * 4) / 100000);
    if (o->f40 > 9999) o->f40 = 9999;
    o->f3c = o->f40;
    o->f46 = o->f46 + (s.f46 / 5 + (x * s.f46 * 4) / 100000);
    if (o->f46 > 9999) o->f46 = 9999;
    o->f44 = o->f46;
    o->f48 = o->f48 + (s.f48 / 5 + (x * s.f48 * 4) / 100000);
    if (o->f48 > 999) o->f48 = 999;
    o->f4a = o->f4a + (s.f4a / 5 + (x * s.f4a * 4) / 100000);
    if (o->f4a > 999) o->f4a = 999;
    o->f4c = o->f4c + (s.f4c / 5 + (x * s.f4c * 4) / 100000);
    if (o->f4c > 999) o->f4e = 999;
    o->f4e = o->f4e + (s.f4e / 5 + (x * s.f4e * 4) / 100000);
    if (o->f4e > 999) o->f4e = 999;
    o->f52 = o->f52 + (s.f52 / 5 + (x * s.f52 * 4) / 100000);
    if (o->f52 > 99) o->f52 = 99;
}
