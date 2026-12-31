#include "types.h"
#include "ov11_y.h"

extern s32 g_022A9138;
extern s32 g_022A9158;

s32 sub_0206006c(void);
s16 sub_022a8b8c(void);
s32 sub_0205fb14(void *);
void sub_022a8e78(s32, s32, s32);

typedef struct { u8 p0[2]; s16 f2; u8 p4[2]; s16 f6; u8 p8[4]; s16 fc; } Sel;
typedef struct { u8 p0[0xc]; s16 fc; } Cfg;
typedef struct { u8 p0[0x78]; s32 f78; s32 f7c; } Sub;
typedef struct { u8 p0[0x28]; Sub *f28; Cfg *f2c; Sel *f30; u8 p34[0x14]; s32 f48; s32 f4c; } Obj;

typedef struct {
    s32 f0; s32 f4; u8 f8; u8 f9; u16 fa; u16 fc; s16 fe; u16 f10; u16 f12; s32 f14; u16 f18; u16 f1a; u16 f1c;
    u8 p1e[2]; s32 f20; u8 f24; u8 z[8];
} Q;

void func_ov11_022A77E0(Obj *obj)
{
    Q q;
    s32 i;
    Sel *s;

    if (obj->f28->f78 == 0) {
        obj->f28->f78 = sub_0206006c();
    }
    switch (obj->f2c->fc) {
    case 0:
        obj->f28->f7c = (s32)obj->f28 + 0x1c0;
        break;
    case 3:
        obj->f28->f7c = (s32)obj->f28 + 0x7d4;
        break;
    case 2:
        obj->f28->f7c = (s32)obj->f28 + 0xde8;
        break;
    case 1:
        obj->f28->f7c = (s32)obj->f28 + 0x13fc;
        break;
    case -1:
        obj->f28->f7c = (s32)obj->f28 + 0x1a10;
        break;
    }
    obj->f30->fc = 8;
    s = obj->f30;
    s->f6 = sub_022a8b8c() - s->fc;
    q.f8 = 2;
    q.f9 = 9;
    q.fa = 1;
    q.fc = 1;
    q.f0 = obj->f28->f78;
    q.f4 = obj->f28->f7c;
    q.fe = -1;
    q.f10 = obj->f30->fc;
    q.f12 = obj->f30->f6 + obj->f30->fc;
    q.f14 = (s32)&g_022A9138;
    q.f1c = obj->f30->f2;
    q.f24 = *((u8 *)obj + 0x95);
    q.f18 = 0;
    q.f1a = 0;
    q.f20 = (s32)obj->f28 + 0x80;
    for (i = 0; i < 8; i++) {
        q.z[i] = 0;
    }
    obj->f48 = sub_0205fb14(&q);
    sub_022a8e78((s32)obj->f28 + 0x2024, obj->f28->f7c, obj->f30->f2);
    for (i = 0; i < 8; i++) {
        ((s16 *)((u8 *)obj->f28 + 0x2044))[i] = i;
    }
    q.f8 = 2;
    q.f9 = 5;
    q.fa = 0x91;
    q.fc = 3;
    q.f0 = (s32)obj->f28 + 0x2024;
    q.f4 = (s32)obj->f28 + 0x2044;
    q.fe = -1;
    q.f10 = 8;
    q.f12 = 8;
    q.f1c = 0;
    q.f14 = (s32)&g_022A9158;
    q.f24 = *((u8 *)obj + 0x95);
    q.f18 = 0;
    q.f1a = 1;
    q.f20 = (s32)obj->f28 + 0x2054;
    for (i = 0; i < 8; i++) {
        q.z[i] = 0;
    }
    obj->f4c = sub_0205fb14(&q);
}
