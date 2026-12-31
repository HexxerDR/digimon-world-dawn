#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x74];
    s32 b74[0x14];
    s32 bc4[0x14];
    u8 pad1[0x190 - 0x114];
    s32 b190[15];
    s32 b1cc[5];
} Sub0228C7BC;

typedef struct {
    u8 pad0[0x1c];
    Sub0228C7BC *p1c;
} Obj0228C7BC;

void sub_02061ca8(s32);
void sub_0207c21c(s32, s32);

void func_ov07_0228C7BC(Obj0228C7BC *o)
{
    s32 i;
    s32 j;
    s32 k;

    i = 0;
    k = 0;
    do {
        j = 0;
        do {
            if ((&o->p1c->b190[k])[j] != 0xffff) {
                sub_02061ca8((&o->p1c->b190[k])[j]);
                (&o->p1c->b190[k])[j] = 0xffff;
                sub_0207c21c((&o->p1c->b74[k])[j], 0x10);
                sub_0207c21c((&o->p1c->bc4[k])[j], 0x10);
            }
            j = j + 1;
        } while (j < 3);
        o->p1c->b1cc[i] = 0xffff;
        i = i + 1;
        k = k + 3;
    } while (i < 5);
}
