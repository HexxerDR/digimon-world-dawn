#include "types.h"
#include "arm9_cb.h"

typedef struct {
    s16 h0;
    s16 h2;
    s16 h4;
} Ent020E0174;
extern Ent020E0174 g_arm9_0211C3B8[];

s16 func_arm9_020E0174(s16 *out)
{
    s32 i;
    s32 n = 0;
    Ent020E0174 *e = g_arm9_0211C3B8;
    i = n;
    do {
        if (func_arm9_0202EAFC(e->h0) != 0) {
            out[n] = i + 3;
            n++;
        }
        i++;
        e++;
    } while (i < 4);
    return n;
}
