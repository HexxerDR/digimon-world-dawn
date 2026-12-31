#include "types.h"
#include "ov11_y.h"

s32 sub_0207ea2c(s32);
void sub_02060004(s32, s32);
void sub_022a8e78(s32, s32, s32);
void sub_022a8f34(void);
void sub_022a7b9c(u8 *);
void sub_0204bfa4(s32);

typedef struct { u8 p0[2]; s16 f2; u8 p4[4]; s16 f8; } Sel;
typedef struct { u8 p0[0xc]; s16 fc; } Cfg;
typedef struct { u8 p0[0x7c]; s32 f7c; } Sub;
typedef struct { u8 p0[0x20]; s32 f20; u8 p24[4]; Sub *f28; Cfg *f2c; Sel *f30; u8 p34[0xc]; s32 f40; u8 p44[4]; s32 f48; s32 f4c; } Obj;

void func_ov11_022A64E4(Obj *obj)
{
    s32 v;

    v = sub_0207ea2c(obj->f40);
    if (v == obj->f2c->fc) {
        return;
    }
    obj->f2c->fc = v;
    switch (obj->f2c->fc) {
    case 0:
        obj->f28->f7c = (s32)obj->f28 + 0x1c0;
        sub_02060004(obj->f48, obj->f28->f7c);
        sub_022a8e78((s32)obj->f28 + 0x2024, obj->f28->f7c, obj->f30->f2);
        sub_02060004(obj->f4c, (s32)obj->f28 + 0x2044);
        obj->f20 = ((s16 *)obj->f28->f7c)[obj->f30->f2 + obj->f30->f8];
        sub_022a8f34();
        sub_022a7b9c((u8 *)obj);
        break;
    case 3:
        obj->f28->f7c = (s32)obj->f28 + 0x7d4;
        sub_02060004(obj->f48, obj->f28->f7c);
        sub_022a8e78((s32)obj->f28 + 0x2024, obj->f28->f7c, obj->f30->f2);
        sub_02060004(obj->f4c, (s32)obj->f28 + 0x2044);
        obj->f20 = ((s16 *)obj->f28->f7c)[obj->f30->f2 + obj->f30->f8];
        sub_022a8f34();
        sub_022a7b9c((u8 *)obj);
        break;
    case 2:
        obj->f28->f7c = (s32)obj->f28 + 0xde8;
        sub_02060004(obj->f48, obj->f28->f7c);
        sub_022a8e78((s32)obj->f28 + 0x2024, obj->f28->f7c, obj->f30->f2);
        sub_02060004(obj->f4c, (s32)obj->f28 + 0x2044);
        obj->f20 = ((s16 *)obj->f28->f7c)[obj->f30->f2 + obj->f30->f8];
        sub_022a8f34();
        sub_022a7b9c((u8 *)obj);
        break;
    case 1:
        obj->f28->f7c = (s32)obj->f28 + 0x13fc;
        sub_02060004(obj->f48, obj->f28->f7c);
        sub_022a8e78((s32)obj->f28 + 0x2024, obj->f28->f7c, obj->f30->f2);
        sub_02060004(obj->f4c, (s32)obj->f28 + 0x2044);
        obj->f20 = ((s16 *)obj->f28->f7c)[obj->f30->f2 + obj->f30->f8];
        sub_022a8f34();
        sub_022a7b9c((u8 *)obj);
        break;
    case -1:
        obj->f28->f7c = (s32)obj->f28 + 0x1a10;
        sub_02060004(obj->f48, obj->f28->f7c);
        sub_02060004(obj->f4c, (s32)obj->f28 + 0x1a10);
        obj->f20 = ((s16 *)obj->f28->f7c)[obj->f30->f2 + obj->f30->f8];
        sub_022a8f34();
        sub_022a7b9c((u8 *)obj);
    }
    if (obj->f2c->fc != -1) {
        sub_0204bfa4(0xe);
    }
}
