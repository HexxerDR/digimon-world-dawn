#include "types.h"

/* The display module's variables (DWDS display.c), 0x0214C320-0x0214C378. */
typedef struct {
    u8 subLayers;           /* 0x00 */
    u8 ready;               /* 0x01 */
    u8 mainLayers;          /* 0x02 */
    u16 flags;              /* 0x04 */
    void *transferEnd;      /* 0x08 */
    s32 callbackCount;      /* 0x0C */
    void *transferData;     /* 0x10 */
    s32 taskId;             /* 0x14 */
    s32 subPriorities[4];   /* 0x18 */
    s32 mainPriorities[4];  /* 0x28 */
    s16 mainOffsets[4][2];  /* 0x38 */
    s16 subOffsets[4][2];   /* 0x48 */
} Display0214C320;

extern char g_arm9_0204BC9C[];
extern Display0214C320 g_arm9_0214C320;
extern s32 g_arm9_0218EA7C;
extern u8 *sub_02082320(char *, s32);
extern void sub_020c33e4(u8 *);
extern void sub_020c5200(s32, s32);
extern void sub_020c51c8(s32, s32);
extern s32 sub_020c4538(s32);

void func_arm9_0204BBE8(void)
{
    u8 *o = sub_02082320(g_arm9_0204BC9C, 0xf000);

    sub_020c33e4(o + 0x3c);
    sub_020c33e4(o + 0x40);
    sub_020c33e4(o + 0x44);
    g_arm9_0214C320.taskId = *(s32 *)(o + 0x14);
    *(s16 *)(o + 0x1c) = 0;
    *(s16 *)(o + 0x1e) = -1;
    *(s16 *)(o + 0x20) = -1;
    *(s16 *)(o + 0x22) = -1;
    *(s16 *)(o + 0x24) = -1;
    *(s16 *)(o + 0x26) = -1;
    *(s32 *)(o + 0x38) = 1;
    *(s16 *)(o + 0x28) = 0;
    *(s16 *)(o + 0x2a) = 0x10;
    *(s32 *)(o + 0x2c) = -1;
    *(s32 *)(o + 0x34) = -1;
    *(s32 *)(o + 0x30) = -1;
    sub_020c5200(0, g_arm9_0218EA7C);
    sub_020c51c8(0, g_arm9_0218EA7C);
    *(s32 *)(o + 0x2c) = sub_020c4538(g_arm9_0218EA7C);
}
