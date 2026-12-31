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
extern s32 g_arm9_0214C378[0x20];
extern void (*g_arm9_0214C3F8[0x20])(s32);
extern void sub_02006fdc(void);

void func_arm9_02049B38(void (*f)(s32), s32 a)
{
    s32 i;

    if (g_arm9_0214C320.callbackCount >= 0x20) {
        sub_02006fdc();
    }
    for (i = 0; i < g_arm9_0214C320.callbackCount; i++) {
        if (g_arm9_0214C3F8[i] == f) {
            g_arm9_0214C3F8[i] = f;
            g_arm9_0214C378[i] = a;
            return;
        }
    }
    g_arm9_0214C3F8[g_arm9_0214C320.callbackCount] = f;
    g_arm9_0214C378[g_arm9_0214C320.callbackCount] = a;
    g_arm9_0214C320.callbackCount++;
}
