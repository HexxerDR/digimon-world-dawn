#include "types.h"

typedef struct {
    s16 h0;
    s16 h2;
} E020D0610;

extern E020D0610 *sub_020d05f8(E020D0610 *);

E020D0610 *func_arm9_020D0610(E020D0610 *p, s32 k)
{
    if (p == 0) return 0;
    for (;;) {
        if (p->h0 == 1 && k == p->h2) return p;
        p = sub_020d05f8(p);
        if (p->h0 == 15) return 0;
    }
}
