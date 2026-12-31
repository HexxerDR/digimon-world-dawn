#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad[0x348];
    s32 h;
} Sub02296EE4;

typedef struct {
    u8 pad0[0x24];
    Sub02296EE4 *sub;
    u8 pad1[0x50 - 0x28];
    s32 h;
} Obj02296EE4;

void func_0207AC54(s32);
void sub_0229a9f4(s32, s32, s32, s32, s32, s32);
void func_0202B404(s32);

void func_ov07_02296EE4(Obj02296EE4 *o)
{
    func_0207AC54(o->sub->h);
    o->sub->h = -1;
    sub_0229a9f4(0, 0, 0, 0, 0, 0);
    sub_0229a9f4(0, 0, 0, 0, 0, 1);
    if (o->h == -1) {
        return;
    }
    func_0202B404(o->h);
    o->h = -1;
}
