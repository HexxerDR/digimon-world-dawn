#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[4];
    s32 w4;
} Sel0228C214;

typedef struct {
    u8 pad0[0xb0];
    s32 w[5];
} Arr0228C214;

typedef struct {
    u8 pad0[0x1c];
    Arr0228C214 *arr;
    u8 pad1[0x2c - 0x20];
    Sel0228C214 *sel;
} Obj0228C214;

void func_02030714(s32);
s32 func_020307FC(void);
s32 sub_0207a944(u16, s16, s16, s32, u16);
void sub_0207c21c(s32, s32);

void func_ov07_0228C214(Obj0228C214 *o)
{
    s32 i;
    s32 k;

    func_02030714(o->sel->w4);
    k = func_020307FC();
    i = 0;
    do {
        if (k == i) {
            o->arr->w[i] = sub_0207a944(0x226, 0, 0, 0xb, 0);
            sub_0207c21c(o->arr->w[i], 0x10);
        } else {
            o->arr->w[i] = sub_0207a944(0x227, 0, 0, 0xb, 0);
            sub_0207c21c(o->arr->w[i], 0x10);
        }
        i++;
    } while (i < 5);
}
