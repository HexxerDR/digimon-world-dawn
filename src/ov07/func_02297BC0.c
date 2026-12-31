#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad[0x324];
    s32 h[5];
} Inner;

typedef struct {
    u8 pad0[0x24];
    Inner *in;
    u8 pad1[0x2c];
    s32 h54;
} Obj;

void func_0207AC54(s32);
void func_0202B404(s32);

void func_ov07_02297BC0(Obj *p)
{
    s32 i;
    for (i = 0; i < 5; i++) {
        func_0207AC54(p->in->h[i]);
    }
    if (p->h54 == -1) {
        return;
    }
    func_0202B404(p->h54);
    p->h54 = -1;
}
