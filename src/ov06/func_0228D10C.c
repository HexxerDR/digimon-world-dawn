#include "types.h"
#include "ov06_v.h"

typedef struct { s32 f0; s32 f4; struct { s32 a; s32 b; } e[8]; s32 f48; } T0228D10C;
typedef struct {
    void *f0; u8 pad4[0xc]; void *f10; u8 pad14[8]; s32 f1c; u8 pad20[8]; s32 f28; s16 f2c; s16 f2e; u8 f30; u8 f31; u8 pad32[2];
    s16 f34; s16 f36; s16 f38; s16 f3a; s16 f3c; s16 f3e; u8 pad40[8]; s32 f48; s32 f4c; s32 a50[8]; s32 f70; s32 f74;
    u8 pad78[8]; T0228D10C *f80; u8 pad84[0x50]; s32 fd4;
} S0228D10C;
extern u8 g_0228d280[];
extern s32 sub_020ccfd4(s32);
extern void sub_0228d994(S0228D10C *);
extern void sub_0228dbf0(S0228D10C *);
extern void sub_0228d24c(void);

void func_ov06_0228D10C(S0228D10C *o)
{
    s32 i;
    o->f28 = sub_020ccfd4(o->f1c);
    o->f30 = 0;
    o->f31 = 0;
    o->f34 = 0x80;
    o->f36 = 0x60;
    o->f38 = o->f34;
    o->f3a = o->f36;
    o->f3c = o->f34 - 0x80;
    o->f3e = o->f36 - 0x60;
    sub_0228d994(o);
    o->f48 = 0;
    o->f4c = 0;
    for (i = 0; i < 8; i++) {
        o->a50[i] = -1;
    }
    o->f70 = 0;
    o->f74 = -1;
    sub_0228dbf0(o);
    o->f80->f0 = 0;
    o->f80->f4 = 0;
    for (i = 0; i < 8; i++) {
        o->f80->e[i].a = -1;
        o->f80->e[i].b = -1;
    }
    o->f80->f48 = 0;
    if (o->f3c > o->f2c) {
        o->f3c = o->f2c;
    } else if (o->f3c < 0) {
        o->f3c = 0;
    }
    if (o->f3e > o->f2e) {
        o->f3e = o->f2e;
    } else if (o->f3e < 0) {
        o->f3e = 0;
    }
    o->f10 = (void *)sub_0228d24c;
    o->f0 = g_0228d280;
    o->fd4 = -1;
}
