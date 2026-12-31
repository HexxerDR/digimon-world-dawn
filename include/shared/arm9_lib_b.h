#ifndef SHARED_ARM9_LIB_B_H
#define SHARED_ARM9_LIB_B_H
/* Library functions in the arm9 module that ov00, ov01, ov02 and ov14 call and arm9_lib.h does not declare (d1,
   stage A). No C file in src: recognised by their bytes , types from the SDK
   headers; SDK structs stay void *. */
#include "types.h"

void *sub_0200233c(void); /* G2S_GetBG3CharPtr */
void *sub_020023ec(void); /* G2S_GetBG2CharPtr */
void *sub_02002434(void); /* G2_GetBG2CharPtr */
void *sub_02002534(void); /* G2S_GetBG3ScrPtr */
void *sub_020025b4(void); /* G2_GetBG3ScrPtr */
void *sub_02002640(void); /* G2S_GetBG2ScrPtr */
void *sub_020026c0(void); /* G2_GetBG2ScrPtr */
/* G2x_SetBlendAlpha_: the SDK versions spell the register address u32, u32 * or vu16 *; u32 as in most callers */
void sub_02002860(u32 reg, s32 plane1, s32 plane2, s32 ev1, s32 ev2);

/* OS_SPrintf. SDK: int (char *, const char *, ...); void * because the callers use s8 *, char * and void * */
s32 sub_02004934(void *dst, const void *fmt, ...);

void sub_02007788(const void *src, void *dst); /* MI_UncompressLZ16 */
void sub_02007860(const void *src, void *dst); /* MI_UncompressHuffman */
void sub_02007938(const void *src, void *dst); /* MI_UncompressRL16 */

/* File system. The SDK type of the file is FSFile * (0x48 bytes on the caller's stack) */
s32 sub_0200a8f0(void *file, s32 offset, s32 origin); /* FS_SeekFile */
/* FS_ReadFile. ROM: sets r3 = 0 and jumps to 0200AC48, the result stays in r0 (14 calls use it); the matched
   definition is void */
s32 sub_0200a95c(void *file, void *dst, s32 size);
s32 sub_0200aa98(void *file); /* FS_CloseFile */
s32 sub_0200aae0(void *file, const char *path); /* FS_OpenFile */
void sub_0200ae30(void *file); /* FS_InitFile */

float sub_020287b0(float x); /* square root of a float's bits: all 13 callers give it the result of a float function (020279B8, 02028540) and its result to one (020284CC, 02028500); asm in src */

/* NNS G2d */
const void *sub_020c7658(const void *bank, u16 idx); /* NNS_G2dGetAnimSequenceByIdx */
/* The next five: file in memory, address of the pointer that receives the unpacked block. SDK result BOOL */
s32 sub_020c77e8(void *file, void *out); /* jump to 020C77F4, which reads r0 and r1, writes *out and returns 1 or 0. The file in src lost all three */
s32 sub_020c791c(void *file, void *out); /* NNS_G2dGetUnpackedCellBank */
s32 sub_020c79b0(void *file, void *out); /* NNS_G2dGetUnpackedBGCharacterData */
s32 sub_020c7a10(void *file, void *out); /* NNS_G2dGetUnpacked(BG)CharacterData, the other one of the two */
s32 sub_020c7ad0(void *file, void *out); /* NNS_G2dGetUnpackedPaletteData */
s32 sub_020c7b20(void *file, void *out); /* NNS_G2dGetUnpackedScreenData */
void sub_020c8088(void *anim, u16 frame); /* NNS_G2dSetCellAnimationCurrentFrame */
void sub_020c80b0(void *anim, const void *seq); /* NNS_G2dSetCellAnimationSequence */
void sub_020c80cc(void *anim, const void *seq, const void *bank); /* NNS_G2dInitCellAnimation: bank to +0x30, seq to 020C80B0, as in the SDK */

#endif
