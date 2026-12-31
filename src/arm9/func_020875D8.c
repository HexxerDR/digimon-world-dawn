#include "types.h"

struct lt02_obj {
    u8 pad0[4];
    s32 f4;
    u8 f8;
    u8 pad9[0x1F];
    u32 f28;
};

u32 func_02087750(void);
s32 func_02006B84(void);
void func_02004E6C(s32 a, s32 b);
void func_02006B98(s32 a);

void func_arm9_020875D8(struct lt02_obj *p)
{
    s32 v;
    p->f28 = func_02087750();
    p->f8 = 1;
    v = func_02006B84();
    p->f4 = 1;
    func_02004E6C(0, 1);
    func_02006B98(v);
}
