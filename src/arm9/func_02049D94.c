#include "types.h"
#include "arm9_ca.h"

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

extern Display0214C320 g_arm9_0214C320;
extern void func_arm9_02049DC0(void);

void func_arm9_02049D94(s32 bg0, s32 bg1, s32 bg2, s32 bg3)
{
    g_arm9_0214C320.mainPriorities[0] = bg0;
    g_arm9_0214C320.mainPriorities[1] = bg1;
    g_arm9_0214C320.mainPriorities[2] = bg2;
    g_arm9_0214C320.mainPriorities[3] = bg3;
    func_arm9_02049B28((void *)func_arm9_02049DC0);
}
