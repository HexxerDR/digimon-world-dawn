#include "types.h"

extern void *g_arm9_021FA884;
extern u8 g_arm9_020DE010[];
extern u8 g_arm9_020DDFF4[];

void sub_020a8a44(void *);
void sub_020a8a24(void *);
u32 sub_0209d048(void);
s32 sub_0209d0f0(void);
void sub_020a8b14(u8, void *, s32);
void sub_020a8944(u8, s32);

void func_arm9_020DE3E0(s32 a, s32 b)
{
    s32 i;
    u32 mask;
    s32 n;
    u8 *p;

    if (a != 0) {
        return;
    }
    if (b == 0) {
        sub_020a8a44(g_arm9_020DE010);
        sub_020a8a24(g_arm9_020DDFF4);
        p = (u8 *)g_arm9_021FA884;
        *(u32 *)(p + 0x1234) = 0;
        mask = sub_0209d048();
        for (i = 0; i < 16; i++) {
            if (mask & (1u << i)) {
                n = sub_0209d0f0();
                if (i != n) {
                    sub_020a8b14((u8)i, (u8 *)g_arm9_021FA884 + 0x220, 0x200);
                    sub_020a8944((u8)i, 0x3a98);
                    p = (u8 *)g_arm9_021FA884;
                    *(p + 0x1239) = (u8)i;
                } else {
                    p = (u8 *)g_arm9_021FA884;
                    *(p + 0x1238) = (u8)i;
                }
            }
        }
        p = (u8 *)g_arm9_021FA884;
        *(u16 *)(p + 4) = (*(u16 *)(p + 4) & ~0x18) | 8;
    } else {
        p = (u8 *)g_arm9_021FA884;
        *(u16 *)(p + 4) = (*(u16 *)(p + 4) & ~0x18) | 0x10;
    }
}
