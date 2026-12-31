#include "types.h"
#include "arm9_aa.h"

typedef struct {
    u8 pad0[0x18];
    u16 *p18;
    u8 pad1c[0x40];
    s16 arr[1];
} Obj3F084;

void func_arm9_0203F084(Obj3F084 *o)
{
    s32 a = func_arm9_02049800();
    o->arr[a] = func_arm9_02049800(o);
}
