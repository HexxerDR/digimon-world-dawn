#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u16 h;
    u8 pad[6];
} E_02061ED0;

extern E_02061ED0 g_arm9_cb_020FEDD8[];
extern s32 *g_arm9_cb_02172FD8[];
extern u8 g_arm9_cb_0217DF8C[];
extern u8 g_arm9_cb_02125114[];
extern u8 g_arm9_cb_02170F38[];
extern s8 g_arm9_cb_0217E308[];
extern s16 sub_02066fbc(s16);

s16 func_arm9_02061ED0(s32 a, u8 v)
{
    u32 i = g_arm9_cb_020FEDD8[a].h;
    s32 w;
    s16 r;
    s16 c;
    if (g_arm9_cb_02172FD8[i] == 0) {
        g_arm9_cb_0217DF8C[i] = v;
        sub_0208031c((s32 *)&g_arm9_cb_02172FD8[i], g_arm9_cb_02125114, i);
    }
    w = (g_arm9_cb_02172FD8[i][1] << 17) >> 16;
    c = (w % 128 != 0);
    r = sub_02066fbc(w / 128 + c);
    r += *(s16 *)(g_arm9_cb_02170F38 + 0xe);
    g_arm9_cb_0217E308[i] = g_arm9_cb_0217E308[i] + 1;
    return r;
}







