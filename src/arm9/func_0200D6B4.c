#include "types.h"
#include "nitro_hwreg.h"

/* PM_GoSleepMode (NitroSDK pm.c, ntrtwl template; Dawn waits before the card test) */

typedef volatile u16 vu16;
typedef volatile u32 vu32;

extern u8 data_021328D8[];
extern u8 data_021328E0[];

void func_0200d394(void *list);
s32 func_02006b84(void);
void func_02006b98(s32 irq);
s32 func_020039bc(s32 mask);
s32 func_02003a3c(s32 mask);
void func_02006fd0(void);
s32 func_02006bf4(s32 ticks);
s32 func_02018b54(void);
s32 func_0200d588(void);
void func_0200d924(u32 *top, u32 *bottom);
s32 func_0200da88(u32 a, u32 b);
u32 func_0200dd20(u16 a, u16 b);
s32 func_0200d5c4(s32 a, s32 b, s32 c, s32 d);
s32 func_0200db54(s32 a);
void func_0200d99c(void);

static inline u16 OS_DisableIrq_(void)
{
    u16 prep = reg_OS_IME;
    reg_OS_IME = 0;
    return prep;
}

static inline u16 OS_EnableIrq_(void)
{
    u16 prep = reg_OS_IME;
    reg_OS_IME = 1;
    return prep;
}

static inline u16 OS_RestoreIrq_(u16 enable)
{
    u16 prep = reg_OS_IME;
    reg_OS_IME = enable;
    return prep;
}

static inline u32 OS_GetVBlankCount_(void)
{
    return *(vu32 *)0x027FFC3C;
}

void func_arm9_0200D6B4(u32 trigger, u32 logic, u16 keyPattern)
{
    u16 prepIrq;
    s32 prepIntrMode;
    s32 prepIntrMask;
    s32 powerOffFlag = 0;
    u32 preTop;
    u32 preBottom;
    u32 preGX;
    u32 preGXS;
    s32 preLCDPower;

    func_0200d394(*(void **)data_021328D8);

    prepIrq = OS_DisableIrq_();
    prepIntrMode = func_02006b84();
    prepIntrMask = func_020039bc(0x3fffff);

    {
        s32 intr = 0x40000;
        (void)func_02003a3c(intr);
    }

    (void)func_02006b98(prepIntrMode);
    (void)OS_EnableIrq_();

    if (trigger & 8) {
        if (*(u16 *)0x027FFC40 == 2) {
            trigger &= ~8;
        }
    }

    if (trigger & 0x10) {
        if (!func_02018b54()) {
            trigger &= ~0x10;
        }
    }

    preGX = reg_GX_DISPCNT;
    preGXS = reg_GXS_DB_DISPCNT;
    preLCDPower = func_0200d588();

    (void)func_0200d924(&preTop, &preBottom);
    (void)func_0200da88(2, 0);

    {
        vu32 vcount = OS_GetVBlankCount_();
        while (vcount == OS_GetVBlankCount_()) {
        }
        vcount = OS_GetVBlankCount_();

        reg_GX_DISPCNT = reg_GX_DISPCNT & ~0x30000;
        reg_GXS_DB_DISPCNT &= ~0x10000;

        while (vcount == OS_GetVBlankCount_()) {
        }
        vcount = OS_GetVBlankCount_();
        while (vcount == OS_GetVBlankCount_()) {
        }
    }

    {
        u16 param;
        param = (u16)(trigger | preTop << 5 | preBottom << 6);
        while (func_0200dd20(param, (u16)(logic | keyPattern)) != 0) {
        }
    }

    func_02006fd0();
    func_02006bf4(0x996a00);

    if ((trigger & 8) && (reg_OS_IF & 0x100000)) {
        powerOffFlag = 1;
    }

    if (!powerOffFlag) {
        if (preLCDPower == 1) {
            (void)func_0200d5c4(1, 1, 1, 0);
        } else {
            (void)func_0200db54(1);
        }

        reg_GX_DISPCNT = preGX;
        reg_GXS_DB_DISPCNT = preGXS;
    }

    (void)func_02006b84();
    (void)func_02003a3c(prepIntrMask);
    (void)func_02006b98(prepIntrMode);
    (void)OS_RestoreIrq_(prepIrq);

    if (powerOffFlag) {
        func_0200d99c();
    }

    func_0200d394(*(void **)data_021328E0);
}
