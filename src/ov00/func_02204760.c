#include "types.h"
#include "ov00_t.h"

typedef struct {
    s16 a;
    u16 b;
    u16 c;
    s16 d;
    u16 e;
} Ent02217394;

extern Ent02217394 D_02217394[];

void func_ov00_02204760(u16 idx, s16 a, u16 b, u16 c, s16 d, u16 e)
{
    if (idx == 0xFFFF) {
        u32 k = 0;
        s16 *p = (s16 *)D_02217394;
        do {
            if (*p == -1) {
                idx = (u16)k;
                break;
            }
            k++;
            p += 5;
        } while ((s32)k < 0x20);
    }
    D_02217394[idx].a = a;
    D_02217394[idx].b = b;
    D_02217394[idx].c = c;
    D_02217394[idx].d = d;
    D_02217394[idx].e = e;
}
