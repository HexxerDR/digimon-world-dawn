#ifndef SHARED_ARM9_LIB_F_H
#define SHARED_ARM9_LIB_F_H
/* Library functions that the arm9 game code of merge wave 2, stage B (queues S11, S12, S13) calls and arm9_lib.h, _b to
   _e do not declare, in address order. Recognised by their bytes ; types
   from the SDK headers, SDK structs and handles stay void * or s32. GUESS = not proven. */
#include "types.h"

/* GX */
void sub_02000e3c(s32 dispMode, s32 bgMode, s32 bg0As2d3d); /* GX_SetGraphicsMode */
void sub_02000eb0(void); /* GX_DispOn */
void sub_02000efc(void); /* GX_DispOff */
s32 sub_02000f44(s32 enable); /* GX_VBlankIntr: returns the old state, no caller uses it */
void sub_02000f74(void); /* GX_Init */
void sub_02001544(s32 bank); /* GX_SetBankForSubOBJExtPltt */
void sub_020015d0(s32 bank); /* GX_SetBankForSubBGExtPltt */
void sub_0200165c(s32 bank); /* GX_SetBankForSubOBJ */
void sub_020016d8(s32 bank); /* GX_SetBankForSubBG */
void sub_02001784(s32 bank); /* GX_SetBankForLCDC */
void sub_02001c94(s32 bank); /* GX_SetBankForOBJExtPltt */
void sub_02001d4c(s32 bank); /* GX_SetBankForBGExtPltt */
void sub_02001e60(s32 bank); /* GX_SetBankForOBJ */
void sub_02001fcc(s32 bank); /* GX_SetBankForBG */
s32 sub_02001230(void); /* GX_DisableBankForLCDC: the old bank (0224CB28 in ov03 stores it) */
/* Not in the library list: load an address and jump (0200150C, 02001304), as 02001438 ff. in arm9_lib.h: void or u32 */
void sub_02001460(void);
void sub_02001474(void);
void sub_02001488(void);
void *sub_0200248c(void); /* G2S_GetBG1CharPtr */
void *sub_020024ac(void); /* G2_GetBG1CharPtr */
void *sub_0200274c(void); /* G2S_GetBG1ScrPtr */
void *sub_0200276c(void); /* G2_GetBG1ScrPtr */
void *sub_020027a0(void); /* G2S_GetBG0ScrPtr */
void *sub_020027c0(void); /* G2_GetBG0ScrPtr */
/* G2x_SetBGyAffine_: register address, matrix (four words), centre x, y, position x, y */
void sub_0200287c(u32 reg, const void *matrix, s32 centerX, s32 centerY, s32 x, s32 y);
/* GXS_ and GX_Load...(src, offset, size) */
void sub_02002e1c(const void *src, u32 offset, u32 size); /* GXS_LoadBG3Char */
void sub_02002e84(const void *src, u32 offset, u32 size); /* GX_LoadBG3Char */
void sub_02002eec(const void *src, u32 offset, u32 size); /* GXS_LoadBG2Char */
void sub_02002f54(const void *src, u32 offset, u32 size); /* GX_LoadBG2Char */
void sub_02002fbc(const void *src, u32 offset, u32 size); /* GXS_LoadBG1Char */
void sub_02003024(const void *src, u32 offset, u32 size); /* GX_LoadBG1Char */
void sub_0200308c(const void *src, u32 offset, u32 size); /* GXS_LoadBG0Char */
void sub_020030f4(const void *src, u32 offset, u32 size); /* GX_LoadBG0Char */
void sub_0200315c(const void *src, u32 offset, u32 size); /* GXS_LoadBG3Scr */
void sub_020031c4(const void *src, u32 offset, u32 size); /* GX_LoadBG3Scr */
void sub_0200322c(const void *src, u32 offset, u32 size); /* GXS_LoadBG2Scr */
void sub_02003294(const void *src, u32 offset, u32 size); /* GX_LoadBG2Scr */
void sub_020032fc(const void *src, u32 offset, u32 size); /* GXS_LoadBG1Scr */
void sub_02003364(const void *src, u32 offset, u32 size); /* GX_LoadBG1Scr */
void sub_020033cc(const void *src, u32 offset, u32 size); /* GXS_LoadBG0Scr */
void sub_02003434(const void *src, u32 offset, u32 size); /* GX_LoadBG0Scr */
void sub_020036f0(const void *src, u32 offset, u32 size); /* GXS_LoadBGPltt */
void sub_02003758(const void *src, u32 offset, u32 size); /* GX_LoadBGPltt */

/* OS */
u32 sub_02003a04(u32 mask); /* OS_EnableIrqMask: returns the old mask */
void sub_02003b94(u32 mask, void *function); /* OS_SetIrqFunction */
void sub_02005ce4(const void *start, u32 size); /* DC_FlushRange */
void sub_02005d3c(void); /* OS_Init */
void *sub_02005d8c(s32 arena, u32 size, u32 align); /* OS_AllocFromArenaLo */
void *sub_02006058(s32 arena); /* OS_GetArenaLo */
void *sub_0200606c(s32 arena); /* OS_GetArenaHi */
void sub_020065d8(void); /* OS_InitTick */
void sub_02006a0c(void); /* OS_InitAlarm */
u32 sub_02006b70(void); /* OS_EnableInterrupts: reads no register. K3: 0207D7B4 hands over 1 and the old IME by hand */
void sub_02006c00(void); /* OS_WaitVBlankIntr. void as in the SDK; both callers discard r0 */

/* File system, touch panel, clock */
s32 sub_0200a96c(void *file, void *dst, s32 size); /* FS_ReadFileAsync: sets r3 itself (mov r3, #1) and jumps to 0200AC48, so three parameters, as in the SDK */
void sub_0200ae60(u32 dma); /* FS_Init */
u32 sub_0200ae9c(void *dst, u32 size); /* FS_TryLoadTable: with 0, 0 the size needed */
void sub_0200c790(void *dst, const void *raw); /* TP_GetCalibratedPoint */
s32 sub_0200ccf8(void *dst); /* TP_WaitRawResult */
void sub_0200cd50(void); /* TP_RequestSamplingAsync: the body reads no register it is given, its caller 02080BE0 sets none */
void sub_0200cdf0(const void *param); /* TP_SetCalibrateParam */
s32 sub_0200cf38(void *param); /* TP_GetUserInfo */
void sub_0200cfe4(void); /* TP_Init */
void sub_0200e81c(void); /* RTC_Init */

/* NNS */
void sub_020c2a28(void); /* NNS_SndMain */
void sub_020c2a5c(void); /* NNS_SndInit */
void sub_020c4300(void *archive, const void *path, s32 heap, s32 loadSymbol); /* NNS_SndArcInit: path to 0200AC04 (r1), heap and loadSymbol to 020C40E4; no result (r0 is an address at the end) */
s32 sub_020c46dc(void *start, u32 size); /* NNS_SndHeapCreate: handle, kept in an s32 as in the matched code */
s32 sub_020c5538(s32 heap); /* NNS_SndArcPlayerSetup */
void sub_020c6790(s32 priority, s32 heap);
u32 sub_020c6d00(s32 heap); /* NNS_FndGetTotalFreeSizeForExpHeap */
s32 sub_020c6db8(void *start, u32 size, u32 flags); /* NNS_FndCreateExpHeapEx: handle, s32 as in 020C6D68 */
s32 sub_020c7a80(void *file, void *out); /* NNS_G2dGetUnpackedPaletteCompressInfo */

#endif
