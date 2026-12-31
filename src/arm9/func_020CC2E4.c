#include "types.h"
#include "arm9_cb.h"

extern void sub_022a4ca0_r(void *, s32);
extern void sub_022a4fac(void *);
extern void sub_022a4f5c(void *);
extern u8 g_arm9_021F7C24[];

typedef struct {
    u8 pad0[0x64];
    u16 h64;
    u8 pad66[0x28];
    u16 h8e;
} Obj;

void func_arm9_020CC2E4(void)
{
    Obj *o = (Obj *)sub_0208245c();
    switch (o->h64) {
    case 0:
        sub_022a4ca0_r(o, *(s32 *)(g_arm9_021F7C24 + 0x10));
        o->h64 = o->h64 + 1;
        break;
    case 1:
        sub_022a4fac(o);
        if (o->h8e != 0) {
            o->h64 = o->h64 + 1;
        }
        break;
    case 2:
        sub_022a4f5c(o);
        g_arm9_021F7C24[0] = 0x40;
        o->h64 = o->h64 + 1;
        break;
    case 3:
        break;
    }
}
