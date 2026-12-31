#include "types.h"
#include "arm9_j.h"

u32 func_arm9_02082478(u32);

struct Obj205DB40 {
    u8 pad[0x4c];
    u32 sub;
};

void func_arm9_0205DB40(struct Obj205DB40 *p)
{
    u32 r = func_arm9_02082478(p->sub);
    *(u16 *)(r + 0x5c) = 0x14;
}
