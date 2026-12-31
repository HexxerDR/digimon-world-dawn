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
extern void sub_0204c6ac(void);
extern void sub_02049ed8(void);
extern void sub_0204b4ac(void);
extern u16 Rand(u16 n);

void func_arm9_02049938(void)
{
    if (((s32 *)sub_0208245c())[7] == 0) {
        sub_0204c6ac();
        sub_02049ed8();
        sub_0204b4ac();
        while (g_arm9_0214C320.callbackCount > 0) {
            g_arm9_0214C320.callbackCount--;
            g_arm9_0214C3F8[g_arm9_0214C320.callbackCount](g_arm9_0214C378[g_arm9_0214C320.callbackCount]);
        }
    }
    Rand(0xffff);
}
