#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x48]; s8 f48; u8 f49; u8 pad4a[0x30]; volatile u16 f7a; u16 f7c; s32 f80; } Obj02286BD8;
extern u8 g_02286ec4[];
extern s32 g_02298a58;
extern Obj02286BD8 *sub_02082320(void *, s32);
extern void sub_02286d8c(Obj02286BD8 *, s32);
extern s32 sub_020824b8(Obj02286BD8 *);

void func_ov06_02286BD8(s32 a)
{
    Obj02286BD8 *o = sub_02082320(g_02286ec4, 0x111);
    o->f48 = -1;
    o->f49 = 0xff;
    o->f7a = 0xf000;
    o->f7c = (u32)o->f7a >> 3;
    o->f80 = 0;
    sub_02286d8c(o, a);
    g_02298a58 = sub_020824b8(o);
}
