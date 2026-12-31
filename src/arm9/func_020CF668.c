#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 f0 : 1;
    u8 f1 : 7;
    u8 pad1[3];
    s32 w4;
    u8 pad8[0x30];
} E_020CF668;

typedef struct {
    u8 pad0[0x1c];
    E_020CF668 *tbl;
} H_020CF668;

extern s32 g_arm9_cb_021F7F80;
extern H_020CF668 *func_arm9_02082478_h(s32);

s32 func_arm9_020CF668(s32 idx, s32 v)
{
    E_020CF668 *e;
    if (g_arm9_cb_021F7F80 == 0) {
        return 0;
    }
    e = &func_arm9_02082478_h(g_arm9_cb_021F7F80)->tbl[idx];
    if (e->f0 == 0) {
        return 0;
    }
    e->w4 = v;
    return 1;
}
