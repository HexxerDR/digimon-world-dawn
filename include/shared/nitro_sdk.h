/* Functions of NitroSDK that the game calls, with the names for its registers and flags. The types are those of the game's own code. */
#ifndef SHARED_NITRO_SDK_H
#define SHARED_NITRO_SDK_H
#include "types.h"

/* ---- constants ---- */

/* Interrupts, for OS_SetIrqFunction and OS_EnableIrqMask */
enum {
    OS_IE_V_BLANK = 1,              /* vertical blank */
    OS_IE_FIFO_RECV = 0x40000       /* a message from the ARM7 has come */
};

/* A word in the shared part of the main memory: the ARM7 writes the buttons X and Y and the state of the lid there */
enum {
    HW_BUTTON_XY_BUF = 0x027fffa8,
    PAD_DETECT_FOLD_MASK = 0x8000   /* the lid is closed */
};

/* reg_GX_DISPCNT and reg_GXS_DB_DISPCNT: which parts of the picture the main and the sub screen show */
enum {
    DISPLAY_BG0 = 0x100,
    DISPLAY_BG1 = 0x200,
    DISPLAY_BG2 = 0x400,
    DISPLAY_BG3 = 0x800,
    DISPLAY_SPRITES = 0x1000,
    DISPLAY_ALL = 0x1f00
};

/* Banks of the video memory, for GX_SetBankForBG and its sisters */
enum {
    GX_VRAM_A = 1,
    GX_VRAM_B = 2,
    GX_VRAM_C = 4,
    GX_VRAM_D = 8,
    GX_VRAM_E = 0x10,
    GX_VRAM_F = 0x20,
    GX_VRAM_G = 0x40,
    GX_VRAM_H = 0x80,
    GX_VRAM_I = 0x100,
    GX_VRAM_LCDC_ALL = 0x1ff
};

/* How the tiles of a sprite lie in the video memory: one behind the other, 128 KB of them */
enum {
    GX_OBJVRAMMODE_CHAR_1D_128K = 0x200010
};

/* Addresses and sizes of the video memory; DB = sub screen */
enum {
    HW_BG_VRAM = 0x06000000,        /* tiles and tile maps of the backgrounds */
    HW_BG_VRAM_SIZE = 0x80000,
    HW_DB_BG_VRAM = 0x06200000,
    HW_DB_BG_VRAM_SIZE = 0x20000,
    HW_OBJ_VRAM = 0x06400000,       /* tiles of the sprites */
    HW_OBJ_VRAM_SIZE = 0x40000,
    HW_DB_OBJ_VRAM = 0x06600000,
    HW_DB_OBJ_VRAM_SIZE = 0x20000,
    HW_LCDC_VRAM = 0x06800000,      /* the whole video memory in one piece, as GX_SetBankForLCDC shows it */
    HW_LCDC_VRAM_SIZE = 0xa4000,
    HW_PLTT = 0x05000000,           /* colours of the backgrounds and the sprites */
    HW_DB_PLTT = 0x05000400,
    HW_PLTT_SIZE = 0x400,
    HW_OBJ_PLTT = 0x05000200,       /* colours of the sprites */
    HW_DB_OBJ_PLTT = 0x05000600,
    HW_OBJ_PLTT_SIZE = 0x200,
    HW_OAM = 0x07000000,            /* places and pictures of the sprites */
    HW_DB_OAM = 0x07000400,
    HW_OAM_SIZE = 0x400
};

/* A background's control register (reg_G2_BG0CNT and its sisters) */
enum {
    BG_CONTROL_PRIORITY = 3,        /* 0 = in front of the other backgrounds */
    BG_CONTROL_KEEP = 0x43,         /* the SDK's functions keep the priority and the mosaic */
    BG_CONTROL_TILES = 2,           /* shift: the tiles stand so many times 0x4000 bytes behind the start of the memory */
    BG_CONTROL_MAP = 8,             /* shift: and the tile map so many times 0x800 bytes */
    BG_CONTROL_64X32 = 0x4000       /* size of the tile map */
};

/* Second and third parameter of G2x_SetBlendAlpha_ (names of the SDK): the layers that become translucent, and what may shine through */
enum {
    GX_BLEND_PLANEMASK_BG0 = 1,
    GX_BLEND_PLANEMASK_BG1 = 2,
    GX_BLEND_PLANEMASK_BG2 = 4,
    GX_BLEND_PLANEMASK_BG3 = 8,
    GX_BLEND_PLANEMASK_OBJ = 0x10,      /* sprites */
    GX_BLEND_PLANEMASK_BD = 0x20,       /* the colour behind everything */
    GX_BLEND_ALL = 0x3f
};

/* reg_GX_POWCNT: the picture of the main engine is on the upper screen, else on the lower one */
enum {
    POWCNT_MAIN_ON_TOP = 0x8000
};

/* ---- types ---- */

/* A sprite as the hardware wants it; nitro/gx/g2_oam.h */
typedef struct GXOamAttr {
    u32 attr01;
    u16 attr2;
    u16 _3;
} GXOamAttr;

/* What OS_GetOwnerInfo fills (OSOwnerInfo of the SDK) */
typedef struct OwnerInfo {
    u8 language;
    u8 color;
    u8 month;
    u8 day;
    u16 name[10];       /* 0x04 */
    u16 nameLength;     /* 0x18 */
    u16 comment[26];
    u16 commentLength;  /* 0x4e */
} OwnerInfo; /* 0x50 */

/* ---- functions, by the file that defines them ---- */

/* lib/nitro/gx/GX.c */
void GX_Init(void);
s32 GX_VBlankIntr(s32 enable);
void GX_DispOff(void);
void GX_DispOn(void);
void GX_SetGraphicsMode(s32 dispMode, s32 bgMode, s32 bg0As2d3d);
void GXS_SetGraphicsMode(s32 mode);
void FX_Init(void);

/* lib/nitro/gx/GX_vramcnt.c */
/* bank: GX_VRAM_...; the functions with a result return the banks that were set before */
void GX_SetBankForBG(s32 bank);
void GX_SetBankForOBJ(s32 bank);
void GX_SetBankForBGExtPltt(s32 bank);
void GX_SetBankForOBJExtPltt(s32 bank);
void GX_SetBankForLCDC(s32 bank);
void GX_SetBankForSubBG(s32 bank);
void GX_SetBankForSubOBJ(s32 bank);
void GX_SetBankForSubBGExtPltt(s32 bank);
void GX_SetBankForSubOBJExtPltt(s32 bank);
u32 GX_ResetBankForBG(void);
u32 GX_ResetBankForOBJ(void);
u32 GX_ResetBankForBGExtPltt(void);
u32 GX_ResetBankForOBJExtPltt(void);
void GX_ResetBankForTex(void);
void GX_ResetBankForTexPltt(void);
void GX_ResetBankForClearImage(void);
u32 GX_ResetBankForSubBG(void);
u32 GX_ResetBankForSubOBJ(void);
u32 GX_ResetBankForSubBGExtPltt(void);
u32 GX_ResetBankForSubOBJExtPltt(void);
s32 GX_DisableBankForLCDC(void);
s32 GX_GetBankForBGExtPltt(void);
s32 GX_GetBankForOBJExtPltt(void);
s32 GX_GetBankForSubBGExtPltt(void);
s32 GX_GetBankForSubOBJExtPltt(void);

/* lib/nitro/gx/GX_bgcnt.c */
void *G2_GetBG0ScrPtr(void);
void *G2S_GetBG0ScrPtr(void);
void *G2_GetBG1ScrPtr(void);
void *G2S_GetBG1ScrPtr(void);
void *G2_GetBG2ScrPtr(void);
void *G2S_GetBG2ScrPtr(void);
void *G2_GetBG3ScrPtr(void);
void *G2S_GetBG3ScrPtr(void);
void *G2_GetBG0CharPtr(void);
void *G2S_GetBG0CharPtr(void);
void *G2_GetBG1CharPtr(void);
void *G2S_GetBG1CharPtr(void);
void *G2_GetBG2CharPtr(void);
void *G2S_GetBG2CharPtr(void);
void *G2_GetBG3CharPtr(void);
void *G2S_GetBG3CharPtr(void);

/* lib/nitro/gx/GX_g2.c */
/* reg: address of the register */
void G2x_SetBGyAffine_(u32 reg, const void *matrix, s32 centerX, s32 centerY, s32 x, s32 y); /* matrix: four words */
void G2x_SetBlendAlpha_(u32 reg, s32 plane1, s32 plane2, s32 ev1, s32 ev2);

/* lib/nitro/gx/GX_load2d.c */
void GX_LoadBGPltt(const void *src, u32 offset, u32 size);
void GXS_LoadBGPltt(const void *src, u32 offset, u32 size);
void GX_LoadOBJPltt(const void *src, u32 offset, u32 size);
void GXS_LoadOBJPltt(const void *src, u32 offset, u32 size);
void GX_LoadBG0Scr(const void *src, u32 offset, u32 size);
void GXS_LoadBG0Scr(const void *src, u32 offset, u32 size);
void GX_LoadBG1Scr(const void *src, u32 offset, u32 size);
void GXS_LoadBG1Scr(const void *src, u32 offset, u32 size);
void GX_LoadBG2Scr(const void *src, u32 offset, u32 size);
void GXS_LoadBG2Scr(const void *src, u32 offset, u32 size);
void GX_LoadBG3Scr(const void *src, u32 offset, u32 size);
void GXS_LoadBG3Scr(const void *src, u32 offset, u32 size);
void GX_LoadBG0Char(const void *src, u32 offset, u32 size);
void GXS_LoadBG0Char(const void *src, u32 offset, u32 size);
void GX_LoadBG1Char(const void *src, u32 offset, u32 size);
void GXS_LoadBG1Char(const void *src, u32 offset, u32 size);
void GX_LoadBG2Char(const void *src, u32 offset, u32 size);
void GXS_LoadBG2Char(const void *src, u32 offset, u32 size);
void GX_LoadBG3Char(const void *src, u32 offset, u32 size);
void GXS_LoadBG3Char(const void *src, u32 offset, u32 size);
void GX_BeginLoadBGExtPltt(void);
void GX_LoadBGExtPltt(const void *src, u32 offset, u32 size);
void GX_EndLoadBGExtPltt(void);
void GX_BeginLoadOBJExtPltt(void);
void GX_LoadOBJExtPltt(const void *src, u32 offset, u32 size);
void GX_EndLoadOBJExtPltt(void);
void GXS_BeginLoadBGExtPltt(void);
void GXS_LoadBGExtPltt(const void *src, u32 offset, u32 size);
void GXS_EndLoadBGExtPltt(void);
void GXS_BeginLoadOBJExtPltt(void);
void GXS_LoadOBJExtPltt(const void *src, u32 offset, u32 size);
void GXS_EndLoadOBJExtPltt(void);

/* lib/nitro/os/OS_interrupt.c */
void OS_SetIrqFunction(u32 mask, void *function); /* OS_IE_... */
u32 OS_EnableIrqMask(u32 mask);

/* lib/nitro/os/OS_spinLock.c */
s32 OS_GetLockID(void);
void OS_ReleaseLockID(u16 lockId);

/* lib/nitro/os/OS_printf.c */
s32 OS_SPrintf(void *dst, const void *fmt, ...);

/* lib/nitro/os/OS_cache.c */
void DC_InvalidateRange(void *start, u32 size);
void DC_FlushRange(const void *start, u32 size);
void DC_WaitWriteBufferEmpty(void);

/* lib/nitro/os/OS_init.c */
void OS_Init(void);

/* lib/nitro/os/OS_arena.c */
void *OS_GetArenaHi(s32 arena);
void *OS_GetArenaLo(s32 arena);
void *OS_AllocFromArenaLo(s32 arena, u32 size, u32 align);

/* lib/nitro/os/OS_tick.c */
void OS_InitTick(void);

/* lib/nitro/os/OS_alarm.c */
void OS_InitAlarm(void);

/* lib/nitro/os/OS_system.c */
u32 OS_EnableInterrupts(void);
s32 OS_DisableInterrupts(void); /* returns the old state */
s32 OS_RestoreInterrupts(s32 state);
void OS_WaitVBlankIntr(void);

/* lib/nitro/os/OS_reset.c */
void OS_ResetSystem(u32 parameter);

/* lib/nitro/os/OS_ownerInfo.c */
void OS_GetMacAddress(u8 *address); /* 6 bytes */
void OS_GetOwnerInfo(void *info); /* OwnerInfo */

/* lib/nitro/os/OS_terminate_proc.c */
void OS_Terminate(void);

/* lib/nitro/mi/MI_memory.c */
void MIi_CpuClear16(u16 v, void *dst, u32 size);
void MIi_CpuCopy16(const void *src, void *dst, u32 size);
void MIi_CpuClear32(u32 value, void *dst, u32 size);
void MIi_CpuCopy32(const void *src, void *dst, u32 size);
void MIi_CpuClearFast(u32 value, void *dst, u32 size);
void MI_CpuFill8(void *dst, u8 value, u32 size);
void MI_CpuCopy8(const void *src, void *dst, u32 size);

/* lib/nitro/mi/MI_uncompress.c */
void MI_UncompressLZ16(const void *src, void *dst);
void MI_UncompressHuffman(const void *src, void *dst);
void MI_UncompressRL16(const void *src, void *dst);

/* lib/nitro/fs/FS_file.c */
/* file: an FSFile of the SDK, 0x48 bytes */
void FS_Init(u32 dma);
void FS_InitFile(void *file);
s32 FS_OpenFile(void *file, const char *path);
s32 FS_CloseFile(void *file);
s32 FS_ReadFileAsync(void *file, void *dst, s32 size);
s32 FS_ReadFile(void *file, void *dst, s32 size);
s32 FS_SeekFile(void *file, s32 offset, s32 origin);

/* lib/nitro/fs/FS_rom.c */
u32 FS_TryLoadTable(void *dst, u32 size); /* with 0, 0 it returns the size needed */

/* lib/nitro/fs/FS_overlay.c */
s32 FS_LoadOverlay(s32 target, u32 id);
s32 FS_UnloadOverlay(s32 target, u32 id);

/* lib/nitro/dgt/hash1.c */
void DGT_Hash1Reset(void *context);
void DGT_Hash1SetSource(void *context, const void *src, u32 size);
void DGT_Hash1GetDigest_R(void *digest, void *context);

/* lib/nitro/spi/tp.c */
void TP_Init(void);
s32 TP_GetUserInfo(void *param);
void TP_SetCalibrateParam(const void *param);
void TP_RequestSamplingAsync(void);
s32 TP_WaitRawResult(void *dst);
void TP_GetCalibratedPoint(void *dst, const void *raw);

/* lib/nitro/spi/pm.c */
s32 PM_SetLCDPower(s32 on);

/* lib/nitro/rtc/external.c */
void RTC_Init(void);

/* lib/nitro/card/CARD_common.c */
s32 CARD_IsAvailable(void);
s32 CARD_GetResultCode(void);
void CARD_LockBackup(u16 lockId);
void CARD_UnlockBackup(u16 lockId);

/* lib/nitro/card/CARD_backup.c */
s32 CARDi_RequestStreamCommand(u32 src, u32 dst, u32 size, void *callback, void *arg, s32 async, s32 type, s32 retry, s32 mode);
s32 CARD_GetCurrentBackupType(void);
u32 CARD_GetBackupTotalSize(void);
s32 CARD_GetBackupPageSize(void);
s32 CARD_IdentifyBackup(s32 type);
s32 CARD_TryWaitBackupAsync(void);

/* lib/nitro/card/CARD_rom.c */
void CARD_Init(void);

/* lib/nitro/wm/wm_system.c */
u16 WM_GetAID(void);

/* lib/nitro/wm/wm_sync.c */
s32 WM_SetIndCallback(void *callback);
u16 WM_GetAllowedChannel(void); /* one bit per channel */
s32 WM_GetLinkLevel(void);
u16 WM_GetDispersionBeaconPeriod(void);
u16 WM_GetDispersionScanPeriod(void);
u16 WM_GetNextTgid(void);

/* lib/nitro/wm/wm_standard.c */
s32 WM_Initialize(void *work, void *callback, u16 dma);
s32 WM_Reset(void *callback);
s32 WM_End(void *callback);
s32 WM_SetParentParameter(void *callback, const void *param);
s32 WM_StartParent(void *callback);
s32 WM_EndParent(void *callback);
s32 WM_StartScan(void *callback, const void *param);
s32 WM_EndScan(void *callback);
s32 WM_StartConnectEx(void *callback, const void *bssDesc, const u8 *ssid, s32 powerSave, u16 authMode);
s32 WM_Disconnect(void *callback, u16 aid);

/* lib/nitro/wm/wm_mp.c */
s32 WM_StartMP(void *callback, u16 *recv, u16 recvSize, u16 *send, u16 sendSize, u16 mpFreq);
s32 WM_EndMP(void *callback);

/* lib/nitro/wm/wm_ds.c */
s32 WM_StartDataSharing(void *info, u16 port, u16 aidBitmap, u16 dataLength, s32 doubleMode);
s32 WM_EndDataSharing(void *info);
s32 WM_StepDataSharing(void *info, const u16 *sendData, void *receiveData);
u16 *WM_GetSharedDataAddress(void *info, void *receiveData, u16 aid);

/* lib/nitro/wm/wm_ks.c */
s32 WM_StartKeySharing(void *buf, u16 port);
s32 WM_EndKeySharing(void *buf);

/* lib/nitro/wm/wm_etc.c */
s32 WM_SetWEPKey(void *callback, u16 mode, const u16 *key);
s32 WM_SetGameInfo(void *callback, const u16 *info, u16 size, u32 ggid, u16 tgid, u8 attr);
s32 WM_MeasureChannel(void *callback, u16 ccaMode, u16 edThreshold, u16 channel, u16 measureTime);

/* lib/nitro/math/math.c */
u32 MATH_CountPopulation(u32 x);

/* lib/nitro/math/qsort.c */
void MATH_QSort(void *head, u32 num, u32 width, void *cmp, void *stack); /* cmp: function that compares two */

/* lib/nitro/cht/pictocatch.c */
s32 CHT_IsPictochatParent(const void *bssDesc); /* 1 = the console found runs PictoChat */

#endif
