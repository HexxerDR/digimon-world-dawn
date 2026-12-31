#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 pad0[2];
    u16 h2;
    u8 pad4[4];
    u16 h8;
    u8 ba;
    u8 bb;
    u8 bc;
    u8 bd;
    u8 be;
    u8 bf;
    u8 pad10[0x26];
    u16 h36;
    u16 h38;
    u8 pad3a[2];
    s32 w3c;
    u8 pad40[3];
    u8 b43;
} P020DAAB0;

typedef struct {
    u8 pad0[0xc];
    u16 hc;
    u8 padE[2];
    s32 w10;
    void (*cb14)();
    void (*cb18)();
    u8 pad1c[0x24];
    s32 w40;
    u8 pad44[0x64];
    s32 wa8;
} G020DAAB0;

extern G020DAAB0 g_021F81E0 __attribute__((aligned(4)));
extern u8 g_arm9_0212F520[];
extern u8 g_arm9_0212F558[];
extern u8 g_arm9_0212F570[];
extern u8 g_arm9_0212F588[];
extern u8 g_arm9_0212F59C[];
extern u8 g_arm9_021F82C0[];
extern void sub_020da2f8();
extern void sub_020da294(s32);
extern s32 sub_020dad14(void);
extern void sub_02005cac(void *, s32);
extern s32 sub_02019774(void *);
extern s32 sub_020da9d0(void);

void func_arm9_020DAAB0(P020DAAB0 *p)
{
    BOOL ok;

    if (p->h2 != 0) {
        sub_020da2f8();
        sub_020da294(9);
        return;
    }
    if (g_021F81E0.w10 != 2) {
        g_021F81E0.hc = 0;
        if (sub_020dad14() == 0) {
            sub_020da294(9);
        }
        return;
    }
    switch (p->h8) {
    case 3:
        return;
    case 4:
        break;
    case 5:
        if (g_021F81E0.cb18 != 0) {
            g_021F81E0.cb18(g_arm9_0212F520, p->ba, p->bb, p->bc, p->bd, p->be, p->bf);
        }
        sub_02005cac(g_arm9_021F82C0, 0xc0);
        if (g_021F81E0.w40 != 0 && sub_02019774(g_arm9_021F82C0) != 0) {
            if (g_021F81E0.cb18 != 0) {
                g_021F81E0.cb18(g_arm9_0212F558);
            }
            if (g_021F81E0.cb14 != 0) {
                g_021F81E0.cb14(g_arm9_021F82C0);
            }
        } else {
            ok = 0;
            if (p->h36 >= 0x10 && p->h38 == 1) {
                ok = 1;
            }
            if (ok == 0 || p->w3c != g_021F81E0.wa8) {
                if (g_021F81E0.cb18 != 0) {
                    g_021F81E0.cb18(g_arm9_0212F570);
                }
            } else if ((p->b43 & 3) != 1) {
                if (g_021F81E0.cb18 != 0) {
                    g_021F81E0.cb18(g_arm9_0212F588);
                }
            } else {
                if (g_021F81E0.cb18 != 0) {
                    g_021F81E0.cb18(g_arm9_0212F59C);
                }
                if (g_021F81E0.cb14 != 0) {
                    g_021F81E0.cb14(g_arm9_021F82C0);
                }
                if (g_021F81E0.hc != 0) {
                    if (sub_020dad14() == 0) {
                        sub_020da294(9);
                    }
                    return;
                }
            }
        }
        break;
    }
    if (sub_020da9d0() == 0) {
        sub_020da294(9);
    }
}
