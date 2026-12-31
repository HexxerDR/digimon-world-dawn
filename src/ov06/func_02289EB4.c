#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x24]; s32 f24; s32 f28; s32 f2c; } Obj02289EB4;
typedef struct { s32 x; s32 f4; u8 rest[0x74]; } G02298A64;
extern G02298A64 g_02298a64;
extern u8 g_02298a68[];
extern void sub_02007528(void *, s32, u8);
extern s32 sub_0202e9d0(void);
extern void sub_020cd560(void *, s32);
extern void sub_020cd4e4(void *, s32);

void func_ov06_02289EB4(Obj02289EB4 *o)
{
    o->f24 = 0;
    sub_02007528(g_02298a68, 0, 0x78);
    g_02298a64.f4 = sub_0202e9d0();
    sub_020cd560(g_02298a68, 0);
    sub_020cd4e4(g_02298a68, 0);
    o->f28 = -1;
    o->f2c = 0;
}
