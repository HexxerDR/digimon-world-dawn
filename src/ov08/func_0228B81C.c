#include "types.h"
#include "ov08_x.h"

s32 func_02284188(void *, void *);
s32 func_02285148(void *, void *);
s32 func_0228569C(void *, u16);
extern u8 g_021357C8[];
extern u16 g_02296BC0[8];

void func_ov08_0228B81C(u8 *p)
{
    u16 i;
    u16 j;
    u16 hit;
    p[0xE4] = 0;
    for (i = 0; i < 0x28; i++) {
        if (*(s32 *)(p + 0x7C) != i && *(s32 *)(g_021357C8 + i * 0x164 + 0x288) != 0) {
            if (func_02284188(&g_02135A50[*(s32 *)(p + 0x7C)], &g_02135A50[i]) != 0) {
                p[0xE4] |= 1;
            }
            if (func_02285148(&g_02135A50[*(s32 *)(p + 0x7C)], &g_02135A50[i]) != -1) {
                p[0xE4] |= 1;
            }
        }
    }
    p[0xE5] = 0;
    for (i = 0; i < 0x83; i++) {
        hit = 0xFFFF;
        for (j = 0; j < 8; j++) {
            if (*(u16 *)(g_021357C8 + i * 2 + 0x46F8) == g_02296BC0[j]) {
                hit = j;
            }
        }
        if (hit != 0xFFFF && func_0228569C(&g_02135A50[*(s32 *)(p + 0x7C)], g_02296BC0[hit]) != -1) {
            p[0xE4] |= 2;
            p[0xE5] |= 1 << hit;
        }
    }
    if (func_02285748(&g_02135A50[*(s32 *)(p + 0x7C)]) != -1) {
        p[0xE4] |= 4;
    }
}
