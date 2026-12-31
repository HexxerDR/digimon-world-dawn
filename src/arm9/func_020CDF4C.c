#include "types.h"

typedef struct {
    u16 kind;
    u16 pad;
    u16 pad2;
    s16 v6;
    s16 v8;
} Rec020CDF4C;

typedef struct {
    u32 owner;
    u32 pad4;
    u32 id;
    s8 slot;
} Ent020CDF4C;

void *sub_020cdda0(s32, u32);
Rec020CDF4C *sub_020ce9f4(u32);
s32 sub_020cec20(u16);
s32 func_arm9_0202EAFC(s32);
Ent020CDF4C *sub_020344b0(s32);
u32 *sub_020cd158(u32);

s32 func_arm9_020CDF4C(u32 *o, s32 arg)
{
    s32 sum;
    s32 i;
    Rec020CDF4C *e;
    Ent020CDF4C *p;

    sum = 0;
    if (o == NULL || *o == 0) {
        return 0;
    }
    for (i = 0; i < 8 && o[12 + i] != 0; i++) {
        e = sub_020ce9f4(*(u16 *)((u8 *)sub_020cdda0(arg, o[12 + i]) + 4));
        if (sub_020cec20(e->kind) == 4) {
            sum += e->v6;
        }
    }
    if (func_arm9_0202EAFC(0xc4b) != 0) {
        for (i = 0; i < 8; i++) {
            p = sub_020344b0(i);
            if (p == NULL) {
                break;
            }
            if (o != sub_020cd158(p->owner)) {
                continue;
            }
            e = sub_020ce9f4(p->id);
            if (sub_020cec20(e->kind) != 4) {
                continue;
            }
            if (p->slot == 2) {
                sum += e->v6;
            } else if (p->slot == 3) {
                sum += e->v8;
            }
        }
    }
    return sum;
}
