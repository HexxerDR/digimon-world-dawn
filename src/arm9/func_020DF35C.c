#include "types.h"
#include "arm9_d.h"

extern s32 sub_020db458(void);
extern void sub_020de5a4(void);
extern s32 sub_020dbb4c(void);
extern u32 sub_020db448(void);
extern s32 sub_020dbb2c(u32);
extern s32 *sub_020de570(u32);
extern void sub_020075bc(s32, s32 *, s32);
extern void sub_020df844(void);
extern u8 *g_arm9_021FA888;

void func_arm9_020DF35C(void)
{
    s32 q;
    u32 i;
    s32 *e;

    if (sub_020db458() == 5) {
        sub_020de5a4();
        if (sub_020dbb4c() != 0) {
            i = 0;
            do {
                q = 0;
                if ((sub_020db448() & (1 << i)) != 0) {
                    q = sub_020dbb2c(i);
                }
                e = sub_020de570(i);
                if (q != 0) {
                    sub_020075bc(q, e, 0x70);
                    *(s32 *)(g_arm9_021FA888 + i * 4 + 0x5e0) = 1;
                } else {
                    *(s32 *)(g_arm9_021FA888 + i * 4 + 0x5e0) = 0;
                    if (e != 0) {
                        e[1] = -1;
                    }
                }
                i = (i + 1) & 0xffff;
            } while (i < 2);
            for (; i < 0x10; i = (i + 1) & 0xffff) {
                e = sub_020de570(i);
                if (e != 0) {
                    e[1] = -1;
                }
                *(s32 *)(g_arm9_021FA888 + i * 4 + 0x5e0) = 0;
            }
            *(s32 *)(g_arm9_021FA888 + 0x620) = 0;
            sub_020df844();
        } else {
            i = 0;
            do {
                *(s32 *)(g_arm9_021FA888 + i * 4 + 0x5e0) = 0;
                i = (i + 1) & 0xffff;
            } while (i < 0x10);
            *(s32 *)(g_arm9_021FA888 + 0x620) = 1;
        }
    } else {
        i = 0;
        do {
            *(s32 *)(g_arm9_021FA888 + i * 4 + 0x5e0) = 0;
            i = (i + 1) & 0xffff;
        } while (i < 0x10);
        *(s32 *)(g_arm9_021FA888 + 0x620) = 0;
    }
}
