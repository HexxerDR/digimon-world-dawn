#include "types.h"
#include "ov00_t.h"

typedef struct {
    s16 a;
    u16 b;
    u16 c;
    s16 d;
    u16 e;
} Ent022174D4;

extern Ent022174D4 D_022174D4[];

void func_ov00_022046CC(u16 idx, s16 a, u16 b, u16 c, s16 d, u16 e)
{
    if (idx == 0xFFFF) {
        u32 k = 0;
        s16 *p = (s16 *)D_022174D4;
        do {
            if (*p == -1) {
                idx = (u16)k;
                break;
            }
            k++;
            p += 5;
        } while ((s32)k < 0x20);
    }
    D_022174D4[idx].a = a;
    D_022174D4[idx].b = b;
    D_022174D4[idx].c = c;
    D_022174D4[idx].d = d;
    D_022174D4[idx].e = e;
}
