#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x10]; void *f10; u8 pad14[8]; s32 f1c; s32 f20; s8 f24; u8 f25; u8 f26; u8 pad27; s8 f28; u8 f29; s8 f2a; u8 pad2b; s32 f2c; s32 f30; s32 a34[8]; u8 pad54[0x10]; s16 f64; u8 pad66[0x26]; s16 f8c; s16 f8e; } Obj0229385C;
extern u8 g_02293d34[];
extern void sub_02293bf4(void);
extern void *g_02298b58;
extern Obj0229385C *sub_02082320(void *, s32);
extern void sub_02293924(Obj0229385C *);
extern void *sub_020824b8(Obj0229385C *);

void func_ov06_0229385C(s32 a, s32 b)
{
    s32 i;
    Obj0229385C *o = sub_02082320(g_02293d34, 0x110);
    i = 0;
    o->f10 = sub_02293bf4;
    o->f1c = a;
    o->f20 = 0;
    o->f24 = -1;
    o->f25 = 0xFF;
    o->f2c = b;
    o->f26 = 0;
    for (; i < 8; i++) {
        o->a34[i] = 0;
    }
    o->f28 = -1;
    o->f29 = 0xFF;
    o->f2a = -1;
    o->f30 = -1;
    o->f8c = -1;
    o->f8e = -1;
    o->f64 = 0;
    sub_02293924(o);
    g_02298b58 = sub_020824b8(o);
}
