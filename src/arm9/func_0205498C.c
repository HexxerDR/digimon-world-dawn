#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 kind;
    u8 percent;
    s16 value;
} Effect0205498C;

typedef struct {
    u8 pad0[2];
    s16 cost;
    u8 pad4;
    u8 type;
    Effect0205498C e[2];
} Item0205498C;

typedef struct {
    u8 pad0[0x22];
    u8 bonus[0x1a];
    s32 hp;
    s32 maxHp;
    s16 mp;
    s16 maxMp;
} Mon0205498C;

extern Item0205498C *func_arm9_02032E4C(u16);
extern s32 sub_02054ef0(u8, s32, void *);

s16 func_arm9_0205498C(u16 id, Mon0205498C *a, Mon0205498C *b)
{
    Item0205498C *t;
    s32 i;
    s16 v;

    t = func_arm9_02032E4C(id);
    if (t->type != 2) {
        return -1;
    }
    if (a->maxMp > 0) {
        if (a->mp < t->cost) {
            return -1;
        }
        a->mp -= sub_02054ef0(0x1b, t->cost, a->bonus);
    }
    for (i = 0; i < 2; i++) {
        if (t->e[i].kind == 0x10) {
            if (t->e[i].percent == 0) {
                v = t->e[i].value;
            } else {
                v = b->maxHp * t->e[i].value / 100;
            }
            v += sub_02054ef0(0x2c, v, a->bonus);
            b->hp += v;
            if (b->hp > 9999) {
                b->hp = 9999;
            }
            return v;
        } else if (t->e[i].kind == 0x11) {
            if (t->e[i].percent == 0) {
                v = t->e[i].value;
            } else {
                v = b->maxMp * t->e[i].value / 100;
            }
            v += sub_02054ef0(0x2c, v, a->bonus);
            b->mp += v;
            if (b->mp > 9999) {
                b->mp = 9999;
            }
            return v;
        }
    }
    return -1;
}