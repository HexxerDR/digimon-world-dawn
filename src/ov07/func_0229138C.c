#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad[0x1c];
    s32 *q;
    u8 pad2[0x38 - 0x20];
    s32 h38;
    s32 h3c;
} Obj0229138C;

extern s32 g_0218EA0C;

void sub_02068770(void);
void sub_020687a0(void);

#define FREE_AT(i) do { \
    s32 h = o->q[(i)]; \
    if (h != 0) { \
        if (h != 0) func_020807CC(); \
        func_020C6D28(g_0218EA0C, h); \
        o->q[(i)] = 0; \
    } \
} while (0)

void func_ov07_0229138C(Obj0229138C *o)
{
    func_0204D444(o->h38);
    func_0204D430(o->h3c);
    FREE_AT(0);
    FREE_AT(1);
    FREE_AT(2);
    FREE_AT(6);
    FREE_AT(7);
    FREE_AT(8);
    sub_02068770();
    sub_020687a0();
}
