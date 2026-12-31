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
extern char g_arm9_02080BE0[];
extern void func_arm9_02049938(void);
extern void sub_02049a70(void);
extern void func_arm9_02049AB4(void);
extern void sub_020499b0(void);
extern void sub_02081110(void);
extern void sub_02049eb4(void);
extern void sub_0204b464(void);
extern void sub_0204c0a8(void);
extern void sub_02049d94(s32, s32, s32, s32);
extern void sub_02049e24(s32, s32, s32, s32);
extern void sub_02049b14(void);

void func_arm9_020498A0(void)
{
    u8 *q;
    g_arm9_0214C320.flags = 0;
    sub_02049a70();
    func_arm9_02049AB4();
    sub_020499b0();
    sub_02081110();
    sub_02082320(g_arm9_02080BE0, 2);
    q = sub_02082320((char *)func_arm9_02049938, 0xf00d);
    *(s32 *)(q + 0x1c) = 0;
    sub_02049eb4();
    sub_0204b464();
    sub_0204c0a8();
    sub_02049d94(0, 1, 2, 3);
    sub_02049e24(0, 1, 2, 3);
    g_arm9_0214C320.callbackCount = 0;
    sub_02049b14();
}
