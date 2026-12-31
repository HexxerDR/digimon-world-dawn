#include "types.h"

/* no template: teardown of the object in g_arm9_021F50D8; clears fields after each subsystem shutdown call */
extern u8 *g_arm9_021F50D8;

void func_020AB900(void);
void func_020AD500(s32 a);
void func_020C2810(void);
void func_020BD838(void);
void func_020B286C(void *p, s32 n, void (*f)(void), s32 m);
void func_020B28D4(void *p);
void func_020B2920(void *p);
void func_0209E530(void);
void func_0209F478(void);
void func_020A5CD8(void);
void func_020A8610(void);
void func_020BF0F8(s32 sock);

void func_arm9_0209D8E8(void)
{
    if (g_arm9_021F50D8 == NULL) {
        return;
    }
    if (*(s32 *)(g_arm9_021F50D8 + 0x364) != 0) {
        func_020AB900();
        *(s32 *)(g_arm9_021F50D8 + 0x364) = 0;
    }
    *(u8 *)(g_arm9_021F50D8 + 0x36c) = 0;
    if (*(s32 *)(g_arm9_021F50D8 + 0x438) != 0) {
        func_020AD500(*(s32 *)(g_arm9_021F50D8 + 0x438));
        *(s32 *)(g_arm9_021F50D8 + 0x438) = 0;
    }
    func_020C2810();
    func_020BD838();
    if (*(s32 *)(g_arm9_021F50D8 + 0x1c) != 0) {
        func_020B286C(g_arm9_021F50D8 + 0x1c, 0, 0, 0);
        func_020B286C(g_arm9_021F50D8 + 0x1c, 3, 0, 0);
        func_020B286C(g_arm9_021F50D8 + 0x1c, 1, 0, 0);
        func_020B286C(g_arm9_021F50D8 + 0x1c, 2, 0, 0);
        func_020B28D4(g_arm9_021F50D8 + 0x1c);
        func_020B2920(g_arm9_021F50D8 + 0x1c);
        *(s32 *)(g_arm9_021F50D8 + 0x1c) = 0;
    }
    func_0209E530();
    func_0209F478();
    func_020A5CD8();
    func_020A8610();
    if (*(s32 *)g_arm9_021F50D8 != 0) {
        func_020BF0F8(*(s32 *)g_arm9_021F50D8);
        *(s32 *)g_arm9_021F50D8 = 0;
    }
    g_arm9_021F50D8 = (u8 *)0;
}

