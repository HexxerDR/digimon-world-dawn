#include "types.h"

typedef struct {
    u8 active;
    u8 id;
    s16 a2;
    s16 a4;
    s16 a6;
    s16 a8;
    s16 a10;
} Cb02067CC0Ent;

typedef struct {
    u8 id;
    u8 pad;
    s16 b2;
    s16 b4;
    s16 b6;
} Cb02067CC0Src;

typedef struct {
    u8 pad[0xe];
    s16 f0e;
    s16 f10;
} Cb02067CC0Ret;

extern Cb02067CC0Ent g_arm9_0217EAAC[];

Cb02067CC0Ret *sub_0204fbdc(u8);

void func_arm9_02067CC0(Cb02067CC0Src *src)
{
    s32 i;
    Cb02067CC0Ent *p;
    Cb02067CC0Ret *r;

    i = 0;
    p = g_arm9_0217EAAC;
    do {
        if (p->active == 0) {
            break;
        }
        i++;
        p++;
    } while (i < 8);
    if (i == 8) {
        return;
    }
    p = &g_arm9_0217EAAC[i];
    r = sub_0204fbdc(src->id);
    p->active = 1;
    p->id = src->id;
    p->a2 = src->b2;
    p->a4 = src->b4;
    p->a10 = src->b6;
    p->a6 = p->a2 - r->f0e;
    if (p->a6 < 0) {
        p->a6 = -p->a10;
    } else if (p->a6 > 0) {
        p->a6 = p->a10;
    } else {
        p->a6 = 0;
    }
    p->a8 = p->a4 - r->f10;
    if (p->a8 < 0) {
        p->a8 = -p->a10;
    } else if (p->a8 > 0) {
        p->a8 = p->a10;
    } else {
        p->a8 = 0;
    }
}
