#include "types.h"

typedef struct {
    u8 pad0[0xc];
    u16 a;
    u8 pad1[4];
    u16 b;
    u8 pad2[7];
    u8 c;
} Ov03Obj;

s32 func_02227EC4(u16 v);
s32 func_02228F0C(void *p);
s32 func_022291E8(s32 ret, void *obj, s32 *cnt, s32 a3);
s32 func_022290E0(s32 ret, void *obj, s32 *cnt, s32 a3);
s32 func_0222901C(s32 ret, void *obj, s32 *cnt, s32 a3);

s32 func_ov03_022292F8(s32 ret, Ov03Obj *obj, s32 *cnt, s32 a3)
{
    u32 v;
    u8 *p;

    p = (u8 *)obj + 0xc;
    v = func_02227EC4(obj->a);
    if (v < 1) {
        (*cnt)++;
        return ret;
    }
    if (p[0xf] != 0x11) {
        (*cnt)++;
        return ret;
    }
    if (func_02228F0C(&obj->a) > 0) {
        (*cnt)++;
        return ret;
    }
    v = func_02227EC4(*(u16 *)(p + 6));
    switch (v) {
    case 0x1010:
        ret = func_022291E8(ret, obj, cnt, a3);
        break;
    case 0x2010:
        ret = func_022290E0(ret, obj, cnt, a3);
        break;
    case 0x3010:
        ret = func_0222901C(ret, obj, cnt, a3);
        break;
    }
    return ret;
}
