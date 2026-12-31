#ifndef SHARED_ARM9_GAME_G_H
#define SHARED_ARM9_GAME_G_H
/* Game functions that cross a file border inside merge wave 2, stage C (queues O3 to O7), and that no other shared header
   declares, in address order. Same rules and same words as arm9_game_e.h. */
#include "types.h"
#include "shared/structs.h"
#include "shared/structs_c.h"

Rect16 sub_0202b618(s32 id); /* by value: hidden pointer in r0, id in r1; as 0202B6E8 */
/* Definition s32 (s32). ROM: the result goes unextended to the u16 a of 02060F88 (0203FC64) and 0206143C (0203FDC0), and a
   comes back unextended as the result; 4 of 7 callers pass their own u16 on */
u16 sub_020307b4(u16 a);

/* Text rows. Result: definitions s32, u32 and u16; ROM: that of 0207A944 / 0207AAA8, no extension, callers store the word */
s32 sub_020332d4(u32 a, s16 x, s16 y, u16 d, u16 e); /* x, y: ROM narrow 6 of 6 */
s32 sub_0203334c(u32 a, s16 x, s16 y, u16 d, u16 e);
s32 sub_02033524(s32 a, s32 x, s32 y, u16 d, u16 e); /* x, y: definition s16; ROM wide 1 of 1 (02069768) */
s32 sub_020335c0(s32 a, s32 x, s32 y, u16 d, u16 e); /* the same */
void sub_0203365c(s32 a, u16 i); /* i: definition s32; ROM narrow 1 of 1 */
void sub_02033688(s32 a, u16 i);
s32 sub_020336b4(u32 a, s16 x, s16 y, u16 d, u16 e); /* x, y: ROM narrow 3 of 3 */
s32 sub_02033724(u32 a, s16 x, s16 y, u16 d, u16 e);
void sub_02033794(u32 a, u16 i); /* i: definition s32; ROM narrow 1 of 1 */
void sub_020337e8(u32 a, u16 i);

/* Texts, as 0203DC60 */
u16 *sub_0203d818(s16 a); /* result of 0203D4A0 */
u16 *sub_0203dcd4(u32 i);
u16 *sub_0203ddb4(u32 i);
u16 *sub_0203de9c(u16 i); /* lost result: jump to 0203D714. i: definition s32; ROM narrow 1 of 1 */

void sub_0203c890(u16 *text, void *info, s16 width); /* writes line ends into text; info: text block, goes on to 0203DF40. width: ROM narrow 2 of 2 */
s32 sub_0203dab8(u16 *text); /* number of letters */
s32 sub_0203db04(u16 *text, void *info); /* lost: result of 0203DF40 (width), 4 of 4 callers use it */
/* a: ROM narrow 2 of 2. x, y, w: go on unextended to the s16 of 0204ABB4, their callers have ldrsh values or s16 parameters.
   buffer: 0204ABB4 adds 2 * index and hands it on */
void sub_0204ab0c(u8 a, s16 x, s16 y, s16 w, s16 h, u16 *buffer);
void sub_0204ab60(u8 a, s16 x, s16 y, s16 w, s16 h, u16 *buffer);
/* rect by value: the body pushes r0 to r3 and reads four ldrsh */
void sub_0204ae50(Rect16 rect, s16 srcW, void *src, s16 x, s16 y, s16 dstW, u16 *dst, s16 size, u16 tile);
void sub_0204fbbc(void);
/* draws a text into tiles. Callers 020D54BC, 020E6CB4, 020EA920: id is an ldrb value in 3 of 3, flags cut to u16 in 1 of 3 */
void sub_02051940(u8 id, s32 x, s32 y, s32 w, s32 h, u16 *str, s32 tile, u16 font, u16 flags);
void sub_0205215c(void *text, u16 v); /* only constants in the ROM */
u16 sub_02053ec8(s32 id); /* id of a DigimonRec; item id or 0xffff, compared with ldr'd 0xffff by 13 of 13 callers */
u16 sub_02053f40(s32 id);
u16 sub_02053fb8(s32 id);
void sub_02054854(u8 v); /* stored with strb; the callers hand over ldrb values and constants. So 0205488C and 02054914 */
void sub_0205488c(u8 v);
void sub_02054914(u8 v);
s32 sub_02055020(s32 mode, s32 id, void *mon); /* mode is only compared with 1 */
s32 sub_020550e8(s32 mode, s32 id, void *mon);
s32 sub_020551b0(s32 mode, s32 id, void *mon);
s32 sub_02055278(s32 mode, s32 id, void *mon);
s32 sub_02055bd0(void *mon, s32 *add); /* add: eight words */
s32 sub_0205ae10(void);
s32 sub_0205ae60(void);
s32 sub_0205ae98(void);
s32 sub_0205aeec(void);
u8 sub_0205ef5c(u16 id); /* id: definition u32; ROM narrow 4 of 4 */
/* out: list of s16, 0206700c reads its entries with ldrsh */
s16 sub_0205f678(s16 *out, void *bag);
s16 sub_0205f7a4(s16 *out, u16 *bag); /* result: the body ends in lsl #16, asr #16, as 0205F678 and the others of the family */
void sub_020745b4(void *o);
void sub_0207d4e4(s32 i);

/* Lists of four words per entry, 0 = end, -1 = free */
void sub_0207d54c(void *list, u32 n);
/* fn: address of the function kept in the entry (word, compared with 0 and -1). end: 0207D67C calls it with the entry and its buffer */
s32 sub_0207d5a4(void *list, void *fn, void *entryOut, void *bufferOut, s32 size, void (*end)(void *entry, void *buffer));
s32 sub_0207d67c(void *list);
s32 sub_0207d704(void *list); /* K3: definition with two more parameters, both overwritten before use; no caller sets r1, r2 */
void sub_0207d750(void *entry);

void sub_0207df98(u16 *pal, s32 start, s32 end, u16 color);
void sub_0207e050(u16 *pal, s32 start, s32 end, u16 color); /* color: a colour of 16 bits, its only caller loads it with ldrh, as all 6 of the twin 0207DF98 (s32 would give the same code) */
void *sub_02081d00(const char *path); /* address of the loaded file or 0; path goes to 0200AAE0 (FS_OpenFile) */
void *sub_02081ebc(void *dst, const char *path); /* as 02081E68 */
void *sub_02081f64(void *dst, const char *path);
void *sub_0208200c(void *dst, const char *path);
s32 sub_020cc230(s32 x, s32 want);
void sub_020cd0f8(void);
void sub_020dc844(void *p); /* the library list calls it CARD_LockRom, but the code does two calls on an object */
void sub_020e5b6c(void);

#endif
