#include "types.h"

/* A stack of VRAM slots of one BG layer (DWDS struct of MAIN_VRAM_STACKS). */
typedef struct {
    s16 count;
    s16 base[0x40];
} VramStack;

/* The variables of the display code behind the anchor 0x0214C320 (the ROM's literals are 0x0214C320 + n * 0x100). */
typedef struct {
    u8 display[0x58];           /* 0x000: layers, priorities, offsets */
    s32 callbackArgs[0x20];     /* 0x058 */
    void (*callbacks[0x20])(s32); /* 0x0D8 */
    u8 pad158[8];
    u8 subFades[0x10][0x18];    /* 0x160 */
    u8 mainFades[0x10][0x18];   /* 0x2E0 */
    VramStack subTopStacks[5];  /* 0x460 */
    VramStack mainTopStacks[5]; /* 0x6EA */
    VramStack subStacks[5];     /* 0x974 */
    VramStack mainStacks[5];    /* 0xBFE */
} DisplayVars;

extern DisplayVars g_arm9_0214C320;
extern void func_arm9_0204B7AC(s16, s16, s16, s16, s16);

/* DWDS initMainVramStacks */
void func_arm9_0204B6BC(s16 base0, s16 base1, s16 base2, s16 base3, s16 base4)
{
    g_arm9_0214C320.mainStacks[0].count = 0;
    g_arm9_0214C320.mainStacks[0].base[0] = base0;
    g_arm9_0214C320.mainStacks[1].count = 0;
    g_arm9_0214C320.mainStacks[1].base[0] = base1;
    g_arm9_0214C320.mainStacks[2].count = 0;
    g_arm9_0214C320.mainStacks[2].base[0] = base2;
    g_arm9_0214C320.mainStacks[3].count = 0;
    g_arm9_0214C320.mainStacks[3].base[0] = base3;
    g_arm9_0214C320.mainStacks[4].count = 0;
    g_arm9_0214C320.mainStacks[4].base[0] = base4;
    func_arm9_0204B7AC(0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff);
}
