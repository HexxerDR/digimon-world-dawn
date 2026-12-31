#include "types.h"

typedef struct Ov03Rec {
    u8 data[0x44];
} Ov03Rec;

typedef struct Ov03G {
    u8 pad0[0x100];
    Ov03Rec rec[2];
    u8 pad188[0x204 - 0x188];
    s32 f204;
    s32 f208[2];
    u8 pad1[0xa90 - 0x210];
    u8 fa90;
    u8 pad2;
    u8 fa92;
    u8 fa93;
    u8 pad3[0xab0 - 0xa94];
    u8 *fab0;
} Ov03G;

extern void sub_020075bc(void *, void *, s32);
extern s32 sub_02248454(void);
extern s32 sub_02248468(void);
extern s32 sub_02247c74(Ov03G *g);
extern void *sub_02247d24(u16 i);
extern Ov03G *g_ov03_ptr;

void func_ov03_02248FA4(u16 a, u16 b, void *c)
{
    Ov03G *g;
    void *src;
    u16 i;

    g = g_ov03_ptr;
    if (g->fa93 == 1) {
        *(u16 *)g->fab0 = a;
        *(u16 *)(g_ov03_ptr->fab0 + 2) = b;
        sub_020075bc(c, g_ov03_ptr->fab0 + 4, 0x40);
    } else {
        g->f204 = g->f204 + 1;
        *(u16 *)g_ov03_ptr->fab0 = 0xbc;
        g_ov03_ptr->fab0[4] = g_ov03_ptr->fa92;
    }
    if (sub_02248454() != 5) {
        return;
    }
    if (sub_02247c74(g_ov03_ptr) == 0) {
        g_ov03_ptr->f204 += 4;
        return;
    }
    if (g_ov03_ptr->fa93 == 0) {
        g_ov03_ptr->f204++;
    } else {
        g_ov03_ptr->f204 = 0;
        if (sub_02248468() != 3) {
            g_ov03_ptr->fa90 = 0x1b;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        src = sub_02247d24(i);
        if (src != NULL) {
            sub_020075bc(src, &g_ov03_ptr->rec[i], sizeof(Ov03Rec));
            g_ov03_ptr->f208[i] = 1;
        } else {
            g_ov03_ptr->f208[i] = 0;
        }
    }
}
