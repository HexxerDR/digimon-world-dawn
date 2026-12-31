#include "types.h"

typedef struct { s32 a; s32 b; s32 c; } E0205F190;
extern E0205F190 data_02139854[];

E0205F190 *func_arm9_0205F190(s32 a, s32 b, s32 c)
{
    s32 i;
    s32 n;
    E0205F190 *t = data_02139854;
    E0205F190 *p;
    if (a == 0 || a == (c = -1)) return 0;
    n = 0;
    i = n;
    p = t;
    do {
        if (p->a != 0 && p->a != c && a == p->c) {
            if (n == b) return &t[i];
            n++;
        }
        i++;
        p++;
    } while (i < 99);
    return 0;
}
