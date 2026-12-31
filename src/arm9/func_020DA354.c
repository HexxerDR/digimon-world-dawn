#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u16 h0;
    u16 h2;
} P020DA354;

extern s32 g_arm9_021F81E0[];
extern s32 sub_020da3b8(void);

void func_arm9_020DA354(P020DA354 *p)
{
    u32 h = p->h2;
    if (h != 0) {
        sub_020da2f8(h);
        sub_020da294(9);
        return;
    }
    {
        s32 w = g_arm9_021F81E0[7];
        if (w != 0) {
            if (sub_020da3b8() != 0) return;
            sub_020da294(9);
        } else {
            if (sub_020da450(w) != 0) return;
            sub_020da294(9);
        }
    }
}
