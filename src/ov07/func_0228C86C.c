#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x74];
    s32 w74[15];
    s32 wb0[5];
    s32 wc4[15];
    u8 pad1[0x190 - 0x100];
    s32 w190[15];
    s32 w1cc[5];
} Arr0228C86C;

typedef struct {
    u8 pad0[0x1c];
    Arr0228C86C *arr;
} Obj0228C86C;

s32 func_020307FC(s32);
void sub_02061ca8(s32);
void sub_0207c21c(s32, s32);

void func_ov07_0228C86C(Obj0228C86C *o, s32 id)
{
    s32 i;
    s32 j;
    s32 n;

    i = (s16)(func_020307FC(id) + 1);
    if (i >= 5) {
        return;
    }
    n = i * 3;
    do {
        j = 0;
        do {
            if (o->arr->w190[n + j] != 0xffff) {
                sub_02061ca8(o->arr->w190[n + j]);
                o->arr->w190[n + j] = 0xffff;
                sub_0207c21c(o->arr->w74[n + j], 0x10);
                sub_0207c21c(o->arr->wc4[n + j], 0x10);
            }
            j++;
        } while (j < 3);
        o->arr->w1cc[i] = 0xffff;
        i++;
        n += 3;
    } while (i < 5);
}
