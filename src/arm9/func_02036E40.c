#include "types.h"
#include "arm9_ca.h"

typedef struct {
    u8 pad0[0x1c];
    u16 h1c;
    u16 h1e;
    u8 pad20[7];
    u8 b27;
    u8 b28;
    u8 pad29;
    u16 h2a;
} O_02036E40;

extern void func_arm9_02036EA4(void);
extern s32 g_arm9_0213D900[];

void func_arm9_02036E40(u8 a, u8 b, u16 c)
{
    O_02036E40 *o;
    if (func_arm9_020537C8(0xd) == 1) {
        return;
    }
    o = (O_02036E40 *)sub_02082320((char *)func_arm9_02036EA4, 0x114);
    o->h1c = 0;
    o->h1e = 0;
    o->b27 = a;
    o->b28 = b;
    o->h2a = c;
    g_arm9_0213D900[2] = sub_020824b8((u8 *)o);
    sub_020537a0(0xd);
}
