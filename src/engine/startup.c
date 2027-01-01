/* arm9 0x02080548-0x02080718, 4 functions: start-up, the first call of NitroMain. It starts the SDK, the heaps, the file system, the tasks,
 * the keys, the touch screen, the debug text and the sound, clears the video memory and takes its banks away from everything.
 * No variables of its own.
 * The heaps (game_heap.c) and the keys (keys.c) are files of their own: 0x02080548 loads 0x0218EA0C and 0x0218EA10 each by its own
 * address, the heap functions reach both from the start of their .bss. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/digimon.h"
#include "shared/engine.h"
#include "shared/heap.h"
#include "shared/nitro_sdk.h"
#include "shared/nitro_system.h"
#include "shared/sound.h"

enum {
    REG_POWER_ON_SUB = 0x10000,             /* reg_GXS_DB_DISPCNT: the sub screen's engine shows its picture */
    FS_DMA_NOT_USE = -1,                    /* name of the SDK */
    OAM_OUT_OF_SIGHT = 0xc0                 /* a sprite in line 192, the first one below the screen */
};

void Video_Init(void);
void Video_ClearSprites(void);
void Video_ReleaseBanks(void);

/* 0x02080548 The first call of NitroMain: SDK, video, heaps, file system, tasks, keys, touch screen, debug text and sound */
void Game_InitHardware(void)
{
    s32 tableSize;
    void *table;
    u32 used;
    u32 peak;
    u16 ime;

    OS_Init();
    OS_InitTick();
    OS_InitAlarm();
    RTC_Init();
    FX_Init();
    GX_Init();
    GX_DispOff();
    reg_GXS_DB_DISPCNT &= ~REG_POWER_ON_SUB;    /* sub screen off */
    OS_SetIrqFunction(OS_IE_V_BLANK, Game_VBlankInterrupt);
    OS_EnableIrqMask(OS_IE_V_BLANK);
    ime = reg_OS_IME;
    reg_OS_IME = 1;                             /* interrupts on */
    GX_VBlankIntr(1);
    Video_Init();
    Heap_Init();
    OS_EnableIrqMask(OS_IE_FIFO_RECV);
    FS_Init(FS_DMA_NOT_USE);

    /* the table of all files stays in memory: first its size, then the table itself */
    tableSize = FS_TryLoadTable(0, 0);
    table = NNS_FndAllocFromExpHeapEx(gHeap, tableSize, 4);
    if (table != 0) {
        Heap_CountAlloc();
    }
    if (Overlay_IsMapLoaded() != 0) {
        used = Heap_GetUsedSize();
        peak = gHeapPeak;
        gHeapPeak = (used > peak) ? used : peak;
    }
    FS_TryLoadTable(table, tableSize);

    Task_InitAll();
    Keys_Init();
    Touch_Init();
    DebugText_InitLayer();
    Sound_Init();
    OS_WaitVBlankIntr();
    GX_DispOn();
    reg_GXS_DB_DISPCNT |= REG_POWER_ON_SUB;     /* sub screen on */
}

/* 0x02080660 Takes all video memory banks away and clears the whole video memory */
void Video_Init(void)
{
    Video_ReleaseBanks();
    GX_SetBankForLCDC(GX_VRAM_LCDC_ALL);
    MIi_CpuClearFast(0, (void *)HW_LCDC_VRAM, HW_LCDC_VRAM_SIZE);
    GX_DisableBankForLCDC();
    Video_ClearSprites();
}

/* 0x02080690 Moves all sprites of both screens out of sight and clears the sprite palettes */
void Video_ClearSprites(void)
{
    MIi_CpuClearFast(OAM_OUT_OF_SIGHT, (void *)HW_OAM, HW_OAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_OBJ_PLTT, HW_OBJ_PLTT_SIZE);
    MIi_CpuClearFast(OAM_OUT_OF_SIGHT, (void *)HW_DB_OAM, HW_OAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_DB_OBJ_PLTT, HW_OBJ_PLTT_SIZE);
}

/* 0x020806E4 Takes the video memory banks away from everything that uses them (GX_ResetBankFor...) */
void Video_ReleaseBanks(void)
{
    GX_ResetBankForBG();
    GX_ResetBankForBGExtPltt();
    GX_ResetBankForClearImage();
    GX_ResetBankForOBJ();
    GX_ResetBankForOBJExtPltt();
    GX_ResetBankForSubBG();
    GX_ResetBankForSubBGExtPltt();
    GX_ResetBankForSubOBJ();
    GX_ResetBankForSubOBJExtPltt();
    GX_ResetBankForTex();
    GX_ResetBankForTexPltt();
}
