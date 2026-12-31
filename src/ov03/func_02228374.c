#include "types.h"

typedef struct ArcState {
    u32 a0;
    u32 a4;
    u8 *tbl;
    u32 n;
} ArcState;

void func_ov03_02228374(ArcState *s, u8 *key, u32 keylen, u32 n)
{
    u8 *tbl = s->tbl;
    u32 i;
    u32 j;
    u32 k;

    s->a4 = 0;
    s->a0 = s->a4;
    s->n = n;
    for (i = 0; i < n; i++) {
        tbl[i] = i;
    }
    j = 0;
    k = 0;
    for (i = 0; i < n; i++) {
        u8 t = tbl[i];
        u8 tmp;

        j = (j + key[k] + t) % s->n;
        tmp = tbl[j];
        tbl[j] = t;
        tbl[i] = tmp;
        k++;
        if (k >= keylen) {
            k = 0;
        }
    }
}
