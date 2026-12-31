#include "types.h"
#include "arm9_cb.h"

typedef void (*Fn0207D750)(void *, s32);

typedef struct {
    s32 w0;
    Fn0207D750 cb;
    s32 obj;
} S_0207D750;

extern s32 g_arm9_0218EA0C;

void func_arm9_0207D750(S_0207D750 *p)
{
    s32 o;
    if (p == 0) {
        return;
    }
    if (p->cb != 0) {
        p->cb(p, p->obj);
        p->cb = 0;
    }
    o = p->obj;
    if (o != 0) {
        if (o != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_arm9_0218EA0C, (void *)o);
    }
    p->obj = 0;
    p->w0 = -1;
}
