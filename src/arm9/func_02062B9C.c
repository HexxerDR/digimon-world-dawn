#include "types.h"
#include "arm9_j.h"

typedef struct {
    u8 pad0[0x24];
    u32 flags;
} Obj02062B9C;

void func_arm9_02062B9C(Obj02062B9C *p, u16 v)
{
    if (p->flags & 1) {
        *(u16 *)((u8 *)p + 0x7a) = v;
        *(u16 *)((u8 *)p + 0x78) = 0;
    }
}
