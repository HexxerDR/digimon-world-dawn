/* arm9 0x020D5AA4-0x020D5C40, 10 functions: the five scene operations, bound to one of two sets.
 * Border 020D5C40: this file's .bss (0x14) stands before the 4 bytes of the next one. */
#include "types.h"
#include "shared/arm9_args.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_h.h"
#include "shared/arm9_lib.h"

/* What 020D5AA4 puts in: 020D61A4 and the four after it, or 020D76B4 and the four after it */
typedef struct {
    void (*start)(s32 a, s32 b, s32 c);
    s32 (*unk4)(void);
    void (*unk8)(s32 a);
    void (*unkC)(void);
    s32 (*unk10)(void);
} Ops020D5AA4;

Ops020D5AA4 g_arm9_021F8168;

/* 0x020D5AA4 */
void func_arm9_020D5AA4(s32 a)
{
    if (a == 1) {
        g_arm9_021F8168.start = sub_020d61a4;
        g_arm9_021F8168.unk4 = sub_020d621c;
        g_arm9_021F8168.unk8 = sub_020d6234;
        g_arm9_021F8168.unkC = sub_020d6298;
        g_arm9_021F8168.unk10 = sub_020d62b8;
        return;
    }
    if (a == 0) {
        g_arm9_021F8168.start = sub_020d76b4;
        g_arm9_021F8168.unk4 = sub_020d774c;
        g_arm9_021F8168.unk8 = sub_020d7764;
        g_arm9_021F8168.unkC = sub_020d77c8;
        g_arm9_021F8168.unk10 = sub_020d77e8;
        return;
    }
}

/* 0x020D5B40 */
void func_arm9_020D5B40(s32 a, s32 b, s32 c)
{
    g_arm9_021F8168.start(a, b, c);
}

/* 0x020D5B58 */
s32 func_arm9_020D5B58(void)
{
    return g_arm9_021F8168.unk4();
}

/* 0x020D5B70 */
void func_arm9_020D5B70(s32 a)
{
    g_arm9_021F8168.unk8(a);
}

/* 0x020D5B88 */
void func_arm9_020D5B88(void)
{
    g_arm9_021F8168.unkC();
}

/* 0x020D5BA0 */
s32 func_arm9_020D5BA0(void)
{
    return g_arm9_021F8168.unk10();
}

/* 0x020D5BB8 */
void func_arm9_020D5BB8(void)
{
    sub_02049a70();
    sub_02049acc();
}

/* 0x020D5BC8 */
void func_arm9_020D5BC8(void)
{
    sub_02049a58();
    sub_02049ab4();
}

/* 0x020D5BD8 */
void func_arm9_020D5BD8(void)
{
    if (sub_0203eba0() == 0x270f) {
        sub_020e7614();
        return;
    }
    sub_020e7614();
}

/* 0x020D5C00 */
BOOL func_arm9_020D5C00(void)
{
    if (sub_0203eba0() == 0x270f) {
        if (sub_020e76a4() == 1) {
            return 1;
        }
        return 0;
    }
    return sub_020e76a4() == 1;
}
