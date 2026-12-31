#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x12];
    s16 h12;
    s16 h14;
    u8 pad16[0x28 - 0x16];
} S_02072808;

typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[0x22];
    S_02072808 s[3];
    u8 pad9c[0x1e4 - 0x9c];
} E_02072808;

extern E_02072808 g_arm9_cb_021803F0[];
extern void sub_02051BC4(u8 *);

void func_arm9_02072808(s16 idx)
{
    E_02072808 *e = &g_arm9_cb_021803F0[idx];
    if ((e->b1 & 1) == 0) {
        return;
    }
    if (e->s[0].h12 != 0 && e->s[0].h14 != 0) {
        sub_02051BC4((u8 *)&e->s[0]);
        sub_0201A154((u8 *)&e->s[0], 0, 0x28);
    }
    if (e->s[1].h12 != 0 && e->s[1].h14 != 0) {
        sub_02051BC4((u8 *)&e->s[1]);
        sub_0201A154((u8 *)&e->s[1], 0, 0x28);
    }
    if (e->s[2].h12 != 0 && e->s[2].h14 != 0) {
        sub_02051BC4((u8 *)&e->s[2]);
        sub_0201A154((u8 *)&e->s[2], 0, 0x28);
    }
    sub_0201A154((u8 *)e, 0, 0x1e4);
}


