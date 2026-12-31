#include "types.h"
#include "arm9_cb.h"

typedef struct {
    s32 w0;
    u8 pad4[0x4c];
    s32 a50[8];
    s32 w70;
    u8 pad74[4];
} E_020CD744;

extern E_020CD744 g_arm9_cb_021391FC[];
extern void sub_0202e678(s32, s32);

s32 func_arm9_020CD744(s32 p)
{
    s32 idx;
    E_020CD744 *e;
    s32 j;
    if (p == 0) {
        return 0;
    }
    idx = sub_020cd834(p, (s32)g_arm9_cb_021391FC);
    if (idx == -1) {
        return -1;
    }
    e = &g_arm9_cb_021391FC[idx];
    j = 0;
    do {
        if (p == e->a50[j]) {
            break;
        }
        j++;
    } while (j < 8);
    if (j == 8) {
        return -1;
    }
    if (p == e->w70) {
        sub_0202e678(e->w0, 0x20);
        e->w70 = 0;
    }
    if (j < 7) {
        do {
            e->a50[j] = e->a50[j + 1];
            j++;
        } while (j < 7);
    }
    e->a50[j] = 0;
    return idx;
}

