#include "types.h"
#include "ov09_k.h"

typedef struct {
    s32 w;
    u16 id;
    s16 n;
} Ent9;

extern Ent9 g_02139CF8[];


s32 func_ov09_02289EF8(u16 id, s32 amt)
{
    Ent9 *t = g_02139CF8;
    u16 i;
    Ent9 *p;
    for (i = 0; i < 0x39; i++) {
        if (t[i].w != 0) {
            p = &t[i];
            if (id == p->id) {
                if (p->n < amt) {
                    return -1;
                }
                t[i].n -= amt;
                goto found;
            }
        }
    }
    return -2;
found:
    if (p->n == 0) {
        for (; i < 0x38; i++) {
            __memcpy(&t[i], &t[i + 1], sizeof(Ent9));
        }
        __builtin__clear(&t[0x38].id, sizeof(t[0x38].id));
        __builtin__clear(&t[0x38].w, sizeof(t[0x38].w));
        __builtin__clear(&t[0x38].n, sizeof(t[0x38].n));
        t[0x38].id = 0xffff;
    }
    return 0;
}

