#include "types.h"
#include "arm9_cb.h"

typedef struct {
    s32 w0;
    u8 pad4[0x164 - 4];
} E020E5AD0;

typedef struct {
    u8 pad0[0x50];
    s32 keys[8];
} K020E5AD0;

typedef struct {
    u8 pad0[0x28];
    K020E5AD0 *w28;
    E020E5AD0 *w2c;
} O020E5AD0;

E020E5AD0 *func_arm9_020E5AD0(O020E5AD0 *o, s32 idx)
{
    K020E5AD0 *k = o->w28;
    s32 i;
    s32 key;
    E020E5AD0 *p;
    E020E5AD0 *tbl;
    if (k == 0) return 0;
    if (idx < 0 || idx >= 8) return 0;
    tbl = o->w2c;
    key = k->keys[idx];
    p = tbl;
    for (i = 0; i < 0x28; i++) {
        if (key == p->w0) return &tbl[i];
        p++;
    }
    return 0;
}
