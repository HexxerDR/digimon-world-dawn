#include "types.h"
#include "arm9_ca.h"

typedef struct {
    u8 pad[0x18];
    u8 *p;
} O02046C44;

extern s32 func_021FAC88(void);
extern u8 *sub_021FA95C(s32);
extern s32 func_arm9_0202EAFC(s16);
extern void func_arm9_0202EA00(s32);
extern s32 func_arm9_0203E908(s32);

void func_arm9_02046C44(O02046C44 *o)
{
    u8 *q = sub_021FA95C(func_021FAC88());
    if (q != 0 && func_arm9_0202EAFC(*(s16 *)(q + 0x2c)) != 0 && func_arm9_0202EAFC(*(s16 *)(q + 0x30)) == 0 && func_arm9_0203E908(-0x7fe3) == 0) {
        func_arm9_0202EA00(*(s16 *)(q + 0x2e));
        o->p += 2;
    } else {
        o->p = o->p + *(u16 *)o->p * 2;
    }
}
