#include "types.h"

typedef struct {
    u16 id;
    u16 pad;
} T020540C0;

extern u8 *sub_0204a05c(u32);
extern u32 sub_0207dcd0(u8 *, u8 *);
extern u8 g_arm9_0211F4E4[];
extern u8 g_arm9_0211F500[];

void func_arm9_020540C0(s32 *keys, u32 cnt, s32 *out)
{
    s32 *tb;
    T020540C0 *ids;
    u32 n;
    u32 i;
    u32 j;

    tb = (s32 *)sub_0204a05c(0xc28);
    ids = (T020540C0 *)sub_0204a05c(0xc28);
    sub_0207dcd0(g_arm9_0211F4E4, (u8 *)tb);
    n = sub_0207dcd0(g_arm9_0211F500, (u8 *)ids);
    for (i = 0; i < cnt; i++) {
        if (keys[i] != -1) {
            out[i] = 0;
            for (j = 0; j < (n >> 2); j++) {
                if (ids[j].id == 0xffff) {
                    break;
                }
                if (keys[i] == ids[j].id) {
                    out[i] = tb[j];
                    break;
                }
            }
        } else {
            out[i] = 0;
        }
    }
}


