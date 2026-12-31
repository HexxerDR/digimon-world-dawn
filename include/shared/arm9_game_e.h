#ifndef SHARED_ARM9_GAME_E_H
#define SHARED_ARM9_GAME_E_H
/* Game functions that cross a file border inside merge wave 2 (arm9 0x020297D0 to 0x02082858) and that arm9_game.h, _b,
   _c, _d / arm9_args.h do not declare, in address order per stage.
   "ROM narrow n" = n calls extend right before the call. "ROM wide" = a wider value is handed over unextended.
   "lost" = the matched definition is a thin forwarder without that parameter or result. GUESS = not proven.
   "K3" = some bodies call it with another number of arguments; the ROM backs this line. */
#include "types.h"
#include "shared/structs_e.h"

/* ---- stage A: queues S8, S9, S10 ---- */
unsigned long long sub_0202a5a0(void);
void sub_0202e8d8(void *save); /* clears and fills a block of 0x7b2c bytes */
s32 sub_02030850(s32 idx); /* -1 or the byte at +3 of the record of 02032BA4 */
u32 sub_02032eac(s32 idx); /* word of 021357C8 + 0x260, one of the first five that is not 0. idx: 02073B6C hands on its unsigned a (cmp, bhs)
   unextended, and a - 3 to 02032EFC; the body compares signed (movgt). The cut at 0206659C+3c is that caller's own */
u32 sub_02032efc(s32 idx); /* the same for entries five to seven; ROM wide 1 (02073B6C) */
void sub_02033dec(void);
void sub_020341f4(void *rec, const void *a, u16 *nameA, const void *b, u16 *nameB); /* names go on to 020342E4 */
void sub_02034314(u16 *dst, const u8 *src); /* bytes to halfwords, up to 0xff */
s32 sub_0203450c(s32 id, s16 b); /* b: a level; its only caller 02055734+74 gives the s16 local that it also hands to the s16 b of 02055810 */
void sub_0203bfa8(void);
void sub_0203db5c(void);
void sub_0203e534(void);
void sub_0203e998(void);
void sub_0203eb5c(void);
s32 sub_0203ebb4(void); /* lost: result of 0204CF78 */
/* type, idx (-1 = take a free one; extended inside, so 32-bit), size, source. Returns the index */
s32 sub_0204a084(s32 type, s32 idx, s32 size, const void *src); /* size: ROM wide 4 */
s32 sub_0204a1d8(s32 type, s32 idx, s32 size, const void *src);
s32 sub_0204ba28(u8 i, s32 d); /* i of these two: 02051330+e8 and +114 mask it with 0xff right before the call */
s32 sub_0204baa0(u8 i, s32 d);
void sub_0204bb18(s32 i, u32 key); /* key: masked with 0x3ff inside */
void sub_0204bb80(s32 i, u32 key);
void sub_0204c22c(void);
void sub_0204c244(void);
void sub_0204c25c(void);
s32 sub_0204d5d0(s32 a, s32 b, s32 c, s32 d, s16 e, s16 f, s16 g); /* lost: index from 0204D670. a: ROM wide 3 */
void sub_0204d7d4(s32 a, s32 b); /* a: definition u16; ROM wide 2 of 2, goes on to the s32 of 0204CBA0 */
void sub_0204d7f8(s32 a, s32 b); /* a: ROM wide 2, narrow 1 */
void sub_0204e458(s8 a, s8 b); /* only constants in the ROM; the body stores them in the s8 layer numbers 021699E8 to EB */
void *sub_0204f324(u16 id); /* twin of 0204F2C8: record of 0x2c bytes. id: ROM ldrh 3 */
/* id: 020525B0 and 02052518 hand over their wide id unextended; it goes on to the s32 of 0204FBDC */
void sub_0204fc90(s32 id, s32 x, s32 y, s32 w, s32 h, const u16 *src);
void sub_0204fd1c(s32 id, s32 x, s32 y, s32 w, s32 h, const u16 *src);
void sub_02051654(void *dst, u16 v, s32 n); /* v: definition u32, both callers load a halfword. n: ROM narrow 1 */
void sub_02052164(void *text, u16 v); /* +0x08 */
void sub_0205216c(void *text, u16 v); /* +0x0a */
void sub_02052174(void *text, u16 id); /* id goes on to 0204F324 / 0204F2C8 and is stored with strh; only constants in the ROM */
/* id: goes on to 0204F2C8 / 0204F324, which compare it with the u16 id of the record; every ROM call hands over a halfword */
u16 *sub_02052344(u16 id, s32 b); /* definition u8 *: address of halfwords */
u16 *sub_02052388(u16 id, s32 b);
u16 sub_020523cc(u16 id, s32 b);
u16 sub_02052420(u16 id, s32 b);
/* x, y: definition s32; ROM narrow 2 of 3, the third is ldrsh. id: 02051A04 hands over its s32 id unextended */
void sub_02052518(void *text, s16 x, s16 y, s32 id);
void sub_020540a4(void);
void *sub_02058ea4(s32 i); /* record of 0x2c bytes, 0216CF6C */
void sub_02058ee4(s32 i);
void sub_0205904c(s32 i, u8 v); /* v: strb */
void sub_02059094(s32 i, u8 v);
void sub_020590f4(s32 i, u16 v); /* v: strh */
void sub_02066194(s32 id, u16 v); /* v: definition s16, only stored with strh; ROM narrow u16 1 */
void sub_020662a4(s32 id);
void sub_02066d04(s32 id); /* goes on to 02061B58 */
void sub_02075c2c(void);
u8 sub_02075ec0(void);
s32 sub_0207dcd0(const char *path, void *dst); /* reads a whole file, returns its size */
void sub_02080434(const char *path, s32 idx, void *dst); /* reads part idx of a file */
void sub_02081110(void);
void sub_020cd26c(void *o, const u16 *text);
s32 sub_020ce924(void); /* loads a halfword with sign */

/* Overlays */
void func_ov16_022A50E4(void);
s32 func_ov16_022A5EA0(void);

#endif
