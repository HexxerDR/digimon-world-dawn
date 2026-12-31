#include "types.h"
#include "arm9_cb.h"

typedef struct { u8 pad[0x28]; s16 a; s16 b; u8 pad2[0x4]; } E_020CEAB4;
extern E_020CEAB4 g_arm9_cb_0212DA8C[];

s32 func_arm9_020CEAB4(s32 i, s16 *out)
{
    E_020CEAB4 *e;
    if (out == 0) {
        return 0;
    }
    if (i < 0 || i >= 0x56) {
        return 0;
    }
    e = &g_arm9_cb_0212DA8C[i];
    out[0] = e->a;
    out[1] = e->b;
    return 1;
}
