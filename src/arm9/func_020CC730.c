#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u16 h0;
    s16 h2;
    s16 h4;
    u16 h6;
    u16 h8;
    u16 ha;
    u16 hc;
    u16 he;
} It20CC730;

typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[6];
    u32 count;
    It20CC730 *list;
    u8 pad10[0xBC - 0x10];
} Hdr20CC730;

typedef struct {
    s32 p;
    u16 h4;
    u8 pad6[6];
} Ent20CC730;

extern Hdr20CC730 g_arm9_021F7C24;
extern Ent20CC730 g_arm9_021F7CE0[];

void func_arm9_020CC730(void)
{
    s16 i;

    for (i = 0; i < g_arm9_021F7C24.count; i++) {
        if (g_arm9_021F7C24.list[i].he == 0) {
            sub_0207ac54(g_arm9_021F7CE0[i].p);
        } else {
            sub_0207ad14(g_arm9_021F7CE0[i].p);
        }
        g_arm9_021F7CE0[i].h4 = 0;
    }
    g_arm9_021F7C24.list = 0;
    g_arm9_021F7C24.count = 0;
    g_arm9_021F7C24.b1 = 0;
}
