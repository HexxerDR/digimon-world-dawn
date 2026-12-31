#ifndef SHARED_ARM9_LIB_G_H
#define SHARED_ARM9_LIB_G_H
/* Library functions that the arm9 game code of merge wave 2, stage C (queues O3 to O7) calls and arm9_lib.h, _b to _f do
   not declare, in address order. Recognised by their bytes ; types from the
   SDK headers, SDK structs and handles stay void * or s32. GUESS = not proven. */
#include "types.h"

/* GX: extended palettes. Banks: halfwords of the state 02130848. 02001178 and 020011A8 are not in the library list, they
   have the form of their neighbours */
s32 sub_02001178(void);
s32 sub_02001188(void); /* GX_GetBankForSubBGExtPltt */
s32 sub_02001198(void); /* GX_GetBankForOBJExtPltt */
s32 sub_020011a8(void);
void sub_02002930(void); /* GXS_EndLoadOBJExtPltt */
void sub_0200297c(const void *src, u32 offset, u32 size); /* GXS_LoadOBJExtPltt */
void sub_020029f0(void); /* GXS_BeginLoadOBJExtPltt */
void sub_02002a14(void); /* GXS_EndLoadBGExtPltt */
void sub_02002a60(const void *src, u32 offset, u32 size); /* GXS_LoadBGExtPltt */
void sub_02002ad4(void); /* GXS_BeginLoadBGExtPltt */
void sub_02002af8(void); /* GX_EndLoadOBJExtPltt */
void sub_02002b50(const void *src, u32 offset, u32 size); /* GX_LoadOBJExtPltt */
void sub_02002bc4(void); /* GX_BeginLoadOBJExtPltt */
void sub_02002c34(void); /* GX_EndLoadBGExtPltt */
void sub_02002c98(const void *src, u32 offset, u32 size); /* GX_LoadBGExtPltt */
void sub_02002d18(void); /* GX_BeginLoadBGExtPltt */
void sub_02003620(const void *src, u32 offset, u32 size); /* GXS_LoadOBJPltt */
void sub_02003688(const void *src, u32 offset, u32 size); /* GX_LoadOBJPltt */

void sub_02006c28(u32 parameter); /* OS_ResetSystem: the body keeps r0 alone (mov r4, r0), u32 as in the SDK; no bl to it in the ROM */

/* NNS sound. handle: one word of the caller's object; heap: 0218EA7C */
void sub_020c33e4(void *handle); /* NNS_SndHandleInit by its body */
void sub_020c33f0(s32 flag); /* NNS_SndPlayerPauseAll. One parameter: the ROM overwrites r1 before it reads it */
void sub_020c3454(void *handle, s32 fadeFrame); /* NNS_SndPlayerStopSeq by its body */
void sub_020c444c(s32 heap, s32 level); /* NNS_SndHeapLoadState */
s32 sub_020c4538(s32 heap); /* NNS_SndHeapSaveState */
s32 sub_020c51c8(s32 bankNo, s32 heap); /* NNS_SndArcLoadBank */
s32 sub_020c5200(s32 seqArcNo, s32 heap); /* NNS_SndArcLoadSeqArc */
s32 sub_020c5238(s32 seqNo, s32 heap); /* NNS_SndArcLoadSeq */
s32 sub_020c544c(void *handle, s32 seqArcNo, s32 index); /* NNS_SndArcPlayerStartSeqArc */
s32 sub_020c54e4(void *handle, s32 seqNo); /* NNS_SndArcPlayerStartSeq */

#endif
