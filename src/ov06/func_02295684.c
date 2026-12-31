#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x10]; void *f10; u8 pad14[8]; s32 f1c; s32 *f20; s32 f24; s32 f28; s32 f2c; s8 f30; u8 f31; u8 pad32[2]; s32 f34; s32 f38; s32 f3c; u8 f40; } Obj02295684;
extern u8 g_02295a4c[];
extern void sub_02295980(void);
extern s32 g_0229897c;
extern void *g_02298b60;
extern Obj02295684 *sub_02082320(void *, s32);
extern void sub_02295770(Obj02295684 *);
extern void *sub_020824b8(Obj02295684 *);

void func_ov06_02295684(s32 a, s32 *list, s32 n)
{
    Obj02295684 *o;
    s32 i;
    for (i = 0; i < n; i++) {
        if (list[i] < 0 || list[i] >= 0x30) {
            return;
        }
    }
    o = sub_02082320(g_02295a4c, 0x110);
    o->f10 = sub_02295980;
    o->f1c = a;
    o->f20 = list;
    o->f24 = n;
    g_0229897c = o->f1c;
    o->f28 = 0;
    o->f30 = -1;
    o->f31 = 0xFF;
    o->f2c = 0;
    o->f34 = -1;
    o->f38 = -1;
    o->f3c = 0;
    o->f40 = 0;
    sub_02295770(o);
    g_02298b60 = sub_020824b8(o);
}
