#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x32];
    s16 h32;
    u8 pad34[6];
    s16 h3a;
} O_0207E9D8;

extern O_0207E9D8 *func_arm9_0207EB8C_r(s32);
extern s16 sub_0207e918(O_0207E9D8 *);

void func_arm9_0207E9D8(s32 a, s32 d)
{
    O_0207E9D8 *o = func_arm9_0207EB8C_r(a);
    if (o == 0) {
        return;
    }
    o->h32 = o->h32 + d;
    if (o->h32 < 0) {
        o->h32 = o->h32 + 0x100;
    }
    o->h32 = o->h32 % 256;
    o->h3a = sub_0207e918(o);
}
