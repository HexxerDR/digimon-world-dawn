#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad[0x17c];
    s32 a[5];
    s32 b[15];
} Sub0228CF3C;

typedef struct {
    u8 pad0[0x1c];
    Sub0228CF3C *sub;
    u8 pad1[0x3c - 0x20];
    s32 key;
} Obj0228CF3C;

s32 func_ov07_0228CF3C(Obj0228CF3C *o)
{
    s32 i;
    s32 j;
    s32 key;
    s32 base;

    key = o->key;
    if (key == 0xffff) {
        return -1;
    }
    i = 0;
    base = 0;
    do {
        if (key == o->sub->a[i]) {
            return 0;
        }
        j = 0;
        do {
            if (key == o->sub->b[base + j]) {
                return 1;
            }
            j = j + 1;
        } while (j < 3);
        i = i + 1;
        base = base + 3;
    } while (i < 5);
    return -1;
}
