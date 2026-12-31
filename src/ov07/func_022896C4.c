#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad[0x1c];
    s32 *q;
    u8 pad2[0x60 - 0x20];
    s32 h60;
} Obj022896C4;

extern s32 g_0218EA0C;

void func_0229018C(void);

#define FREE_AT(i) do { \
    s32 h = o->q[(i)]; \
    if (h != 0) { \
        if (h != 0) func_020807CC(); \
        func_020C6D28(g_0218EA0C, h); \
        o->q[(i)] = 0; \
    } \
} while (0)

void func_ov07_022896C4(Obj022896C4 *o)
{
    if (o->h60 != -1) {
        func_0204D430(o->h60);
    }
    o->h60 = -1;
    FREE_AT(0);
    FREE_AT(1);
    FREE_AT(2);
    FREE_AT(12);
    FREE_AT(13);
    FREE_AT(14);
    func_0229018C();
}
