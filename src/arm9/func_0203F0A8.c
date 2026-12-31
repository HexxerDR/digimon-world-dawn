#include "types.h"
#include "arm9_aa.h"

typedef struct {
    u8 pad0[0x18];
    u16 *p18;
    u8 pad1c[0x40];
    s16 arr[1];
} Obj3F084;

void func_arm9_0203F0A8(Obj3F084 *o)
{
    s32 r = 0;
    u16 *p = o->p18;

    switch (p[1] & 0xff00) {
    case 0x000:
        if ((s16)p[2] == o->arr[p[1] & 0xff]) r = 1;
        break;
    case 0x100:
        if (o->arr[p[1] & 0xff] < (s16)p[2]) r = 1;
        break;
    case 0x200:
        if (o->arr[p[1] & 0xff] > (s16)p[2]) r = 1;
        break;
    case 0x300:
        if (o->arr[p[1] & 0xff] <= (s16)p[2]) r = 1;
        break;
    case 0x400:
        if (o->arr[p[1] & 0xff] >= (s16)p[2]) r = 1;
        break;
    case 0x500:
        if ((s16)p[2] != o->arr[p[1] & 0xff]) r = 1;
        break;
    }
    if (r == 1) {
        o->p18 = o->p18 + 3;
    } else {
        o->p18 = o->p18 + p[0];
    }
}
