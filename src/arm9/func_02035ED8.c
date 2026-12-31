#include "types.h"
#include "arm9_ca.h"

typedef struct {
    u8 pad0[0x1c];
    u16 h1c;
    u16 h1e;
    u8 pad20[4];
    s32 w24;
    u16 h28;
    u8 b2a;
    u8 b2b;
    u8 b2c;
    u8 b2d;
} O_02035ED8;

extern void func_arm9_02035F3C(void);
extern s32 g_arm9_0213D900[];

void func_arm9_02035ED8(s32 a, u8 b, u8 c, u8 d, u8 e, u16 f)
{
    O_02035ED8 *o = (O_02035ED8 *)sub_02082320((char *)func_arm9_02035F3C, 0x114);
    o->h1c = 0;
    o->h1e = 0;
    o->w24 = a;
    o->b2a = b;
    o->b2b = c;
    o->b2c = d;
    o->b2d = e;
    o->h28 = f;
    g_arm9_0213D900[4] = sub_020824b8((u8 *)o);
}
