#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[0xa];
    s32 w[4];
    u8 pad1c[4];
    s32 w20;
    u8 pad24[4];
    s32 w28;
    u8 pad2c[8];
    u16 h34;
    u8 pad36[0xa2];
} E0206BCB0;

extern E0206BCB0 g_arm9_0217EE10[];

void func_arm9_0206BCB0(s16 idx)
{
    s32 i;
    E0206BCB0 *e = &g_arm9_0217EE10[idx];

    if ((e->b1 & 1) == 0) {
        return;
    }
    i = 0;
    if ((e->h34 & 1) != 0) {
        do {
            sub_0207ad14(e->w[i]);
            i++;
        } while (i < 4);
        sub_0207ad14(e->w28);
        sub_0207ad14(e->w20);
    } else {
        do {
            sub_0207ac54(e->w[i]);
            i++;
        } while (i < 4);
        sub_0207ac54(e->w28);
        sub_0207ac54(e->w20);
    }
}

