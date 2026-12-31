#ifndef SHARED_ARM9_LIB_E_H
#define SHARED_ARM9_LIB_E_H
/* Library functions that the arm9 game code of merge wave 2 calls and arm9_lib.h, _b, _c, _d do not declare (d2,
   ), in address order. Recognised by their bytes ; types from the SDK headers,
   SDK structs stay void *. Where the SDK result is a bool it is s32. Every caller is in the ROM order of the arguments.
   GUESS = not proven. */
#include "types.h"

/* stage A: queues S8, S9, S10 */
s32 sub_02003c48(void); /* OS_GetLockID */
void sub_02003ca0(u16 lockId); /* OS_ReleaseLockID; ROM narrow */
void sub_02007478(u32 value, void *dst, u32 size); /* MIi_CpuClear32 */
void sub_0200748c(const void *src, void *dst, u32 size); /* MIi_CpuCopy32 */
s32 sub_0200b178(s32 target, u32 id); /* FS_UnloadOverlay */
s32 sub_0200b1cc(s32 target, u32 id); /* FS_LoadOverlay */
void sub_0200bc20(void *digest, void *context); /* DGT_Hash1GetDigest_R */
void sub_0200bce4(void *context, const void *src, u32 size); /* DGT_Hash1SetSource */
void sub_0200bdd8(void *context); /* DGT_Hash1Reset */
void sub_0200eb08(u16 lockId); /* lock the backup bus: jumps with r1 = 2 to 0200ED5C. ROM narrow 2 of 2 */
void sub_0200eb18(u16 lockId); /* the same for unlock (0200EE00). ROM narrow 1. K3: 0202A390 ff. leave the argument out */
s32 sub_0200eb68(void); /* CARD_GetResultCode */
s32 sub_0200eb7c(void); /* CARD_IsAvailable */
s32 sub_0200f200(void); /* lost: a bare jump, its only caller uses the result */
s32 sub_0200f20c(s32 type); /* CARD_IdentifyBackup */
s32 sub_0200f354(void); /* word at +0x20 of the card state 021329C0 (the library name found for it is a chance hit) */
u32 sub_0200f37c(void); /* CARD_GetBackupTotalSize */
s32 sub_0200f390(void); /* CARD_GetCurrentBackupType */
/* CARDi_RequestStreamCommand: src, dst, size, callback, its argument, async, request, retries, mode */
s32 sub_0200f3a4(u32 src, u32 dst, u32 size, void *callback, void *arg, s32 async, s32 type, s32 retry, s32 mode);
void sub_0200f6ac(void); /* CARD_Init */
u32 sub_0201926c(u32 x); /* MATH_CountPopulation */
u32 sub_0201db5c(const void *str); /* strlen */
void *sub_0201db78(void *dst, const void *src); /* strcpy */
void *sub_0201dc40(void *dst, const void *src, u32 size); /* strncpy */
unsigned long long sub_02028cd8(unsigned long long a, unsigned long long b); /* _ll_udiv: normally written a / b; 0203D88C calls it by hand */

#endif
