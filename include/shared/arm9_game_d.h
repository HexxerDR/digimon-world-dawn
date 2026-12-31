#ifndef SHARED_ARM9_GAME_D_H
#define SHARED_ARM9_GAME_D_H
/* Game functions of the arm9 module that ov13, ov07 file 0229DC28 and ov02 file 02227E20 call and arm9_game.h, _b, _c /
   arm9_args.h do not declare (stage C), in address order. Same rules and same words as arm9_game_b.h.
   "ROM narrow n" = n calls extend right before the call. "ROM wide" = a wider value is handed over unextended.
   "lost" = the matched definition is a thin forwarder without that parameter or result. GUESS = not proven.
   "K3" = some bodies call it with another number of arguments; the ROM backs this line. */
#include "types.h"
#include "shared/structs_b.h"

s32 sub_0202a560(void);
s32 sub_0202b868(s32 id); /* lost: id goes on to 02082478 */
void sub_0202bca4(s32 a, s32 id);
void sub_0202bce8(s32 a, s32 id);
s32 sub_0202bfe0(u16 a); /* a goes on unextended to the u16 of 0202C064. Result: every path sets r0, as in 0202BF7C */
void sub_0202deac(void);
void sub_0202df54(void);
void sub_0202e7a8(void *thread); /* empty function; ov02 sets r0 to 0, 0203F360 calls it through the table 0211DA7C with the script thread */
void sub_0202e7ac(void *thread); /* called only through that table; does not read r0 */
u16 sub_02030700(s32 i);
void *sub_02032ccc(u32 id); /* definition s32: record of 0x48 bytes (02056A94 copies that much) or 0 */
s16 sub_02033124(void);
void sub_0203315c(s32 id);
s32 sub_02033244(s32 a); /* goes on to 0202EAFC */
s32 sub_02033a08(s32 id, s32 d);
s32 sub_02033a94(s32 id, s32 d);
s32 sub_02033b88(s32 id, s32 d); /* d: arm9 02048E80 hands over the s32 of 02049800 unextended = wide; ov02 0222FBAC extends to s16 */
u16 sub_02034134(s16 add); /* only constants in the ROM */
u16 sub_02034164(s16 add); /* the same */
void sub_020344e4(void);
s32 sub_02034664(void);
u32 sub_02034698(s32 i);
s32 sub_020346c8(s32 i, s32 k);
s32 sub_0203d20c(s32 id); /* lost: id goes on to 02082478. Loads a halfword with sign */

/* Text. u16 * = address of a string of halfwords */
u16 *sub_0203d4d0(s32 a, s32 b, s32 c); /* K3: ov07 022A3300 has a fourth argument, but the function never reads r3 */
u16 *sub_0203d5d0(s16 id); /* definition s32; ROM narrow 4, ldrsh 3. Result of 0203D4A0 */
u16 *sub_0203d734(s32 i); /* definition s32: table + table[i] */
u16 *sub_0203d77c(s16 i); /* lost: result of 0203D714. ROM narrow 8 */
u16 *sub_0203d794(s16 i); /* definition s32; ROM narrow 1, ldrsh 1. Result of 0203D4A0 */
u16 *sub_0203d840(u16 *src, u16 *dst); /* copies up to the end mark, returns its place in dst */

void sub_02049a88(void);
void sub_02049b28(void *fn); /* definition s32; all 7 calls hand over a function */
/* a to d: definition u16; ROM: 4 of 5 calls load all four with ldrsh, 0204AD28 hands on its own s16, no wide call. e: ldrsh
   and computed s16 values. f, g: definition u32; ROM: addresses (0204F510 f = table + 0x0c, 0204AD28 g = start + 4) */
void sub_0204add4(s16 a, s16 b, s16 c, s16 d, s16 e, void *f, void *g, s16 h, u16 i);
void sub_0204ba04(s32 i);
/* c: ov13 022A6468 and ov09 0228E5D0 hand over c + 0xe40 unextended = wide. step: ROM narrow 3, else constants */
void sub_0204ca6c(u32 c, s32 n, s16 step, u16 *pal);
void sub_0204d094(s32 a);
void sub_0204d108(s32 i);
u16 *sub_0204d81c(s32 i); /* ROM wide 24 */
u16 *sub_0204d82c(s32 i); /* 12 calls extend to s16, 2 to u16, others hand over computed values = wide */
u16 *sub_0204d86c(s32 i);
void sub_0204f2b0(s32 slot); /* lost: goes on to 0204F384 */
void sub_0204f2bc(s32 slot); /* lost, the same */
void *sub_0204f2c8(u16 id); /* record of 0x2c bytes (0204F4FC) or 0; definition u16 *. id: ROM ldrh or constant, no wide call */
void sub_0204f4dc(void);
void *sub_0204f4fc(s32 i); /* record of 0x2c bytes; definition s32 */
void sub_0205045c(u16 *buf, s32 w, s32 h, u16 fill, s32 pct);
void sub_0205167c(void *text);
void sub_02052648(void *text, s32 x, s32 y);
void sub_020527d8(void *text, s32 x, s32 y);
void sub_02053444(void *o, s32 x, s32 y); /* definition s16; ROM wide 2 and 2 */
void sub_02053d9c(u8 v); /* ROM narrow 1 */
void *sub_02053e28(void);
void *sub_02053e58(s8 i); /* record of 0x164 bytes; definition s32 for both. ROM narrow 1 of 1 */
void *sub_02053e6c(s32 id); /* record of 0x164 bytes or 0 */
u8 sub_02054030(s32 i);
void sub_02054050(u16 id);
void sub_02054834(u8 v);
void sub_02054864(u8 bits);
u8 sub_0205487c(void);
u8 sub_0205489c(void);
/* definition u16. ROM: ov00 022037E8 (ldrsh) and 02049800 hand their s16 results over unextended, so not u16; 020548BC reads
   the same field (0216C5AE) with ldrsh: s16 */
void sub_020548ac(s16 v);
s16 sub_020548bc(void);
void *sub_02054908(void);
s32 sub_02054934(void);
s32 sub_02054e08(u8 id, s32 b); /* id: definition s32; ROM narrow 1, ldrb 2 */
/* The next four: lost result (02055020, 020550E8, 020551B0, 02055278 return the sum in r0; 3 of 3 callers use it). The
   third parameter of the definitions is not set by any caller: it is a local. K3 */
s32 sub_02054fdc(s32 mode, s32 id);
s32 sub_020550a4(s32 mode, s32 id);
s32 sub_0205516c(s32 mode, s32 id);
s32 sub_02055234(s32 mode, s32 id);
s32 sub_020552fc(s32 mode, s32 id);
s32 sub_0205534c(s32 mode, s32 id);
s32 sub_020553e4(s32 mode, s32 id);
s32 sub_020554cc(s32 mode, s32 id);
s32 sub_020555bc(s32 mode, s32 id, u8 i); /* i: definition s32; ROM narrow 3 of 3 */
s32 sub_020556c4(s32 mode, s32 id, u8 i); /* the same */
/* Result UNDECIDABLE: r0 holds the result of 02055734 at the end, its only caller discards it; s32 as in the forwarders 02055800, 02055848 and
   020558D0 next to it, which pass theirs on */
s32 sub_020557e8(s32 id, s32 *add);
u32 sub_02055800(s32 id); /* lost: id goes on to 02032AE4 */
s32 sub_02055848(s32 id, s16 b); /* lost: result of 02055810, 5 of 5 callers use it */
s32 sub_020558d0(s32 id, u32 b); /* lost: result of 02055860, its caller uses it */
void sub_02055b1c(s32 id, s16 *out); /* id goes on to 02032AE4 */
/* Neither parameter is read (02055C88 returns 0 at once), but both callers set both: a s16 (narrow 1, ldrsh 1), b with
   ldrsh and ldrb = wide. K3: the definition has none */
void sub_02055c90(s16 a, s32 b);

/* Sprites (02058E64: object of 0x2c bytes with this id) and the 0x220-byte objects at 0216FD60 (0205A3F8: index) */
s32 sub_02058c64(u16 a, s16 b, s16 c, u16 d, u16 e, s32 id);
s32 sub_02058e28(s32 id); /* lost parameter */
void *sub_02058e64(s32 id); /* object or 0 */
void sub_02058f10(s32 id); /* lost parameter */
void sub_02058f3c(s32 id, s16 x, s16 y); /* x, y: definition u16; ROM narrow s16 13, 3 */
/* x, y by value, one word each: the function pushes r0-r3 and reads them there. Definition: one struct of 16 bytes for x,
   y, e, f; the callers use four arguments. e, f: ROM narrow u16 10, 12; read with ldrh */
void sub_02058f78(s32 mode, s32 id, Split32 x, Split32 y, u16 e, u16 f);
void sub_02058ffc(s32 id, u16 a, u16 b); /* a, b: only constants arrive; stored in +0x10 and +0x12, the fields of d and e of 02058B9C (e: ldrh [sp, #0x18]) */
void sub_02059074(s32 id, u8 b);
u16 sub_020590bc(s32 id); /* lost parameter */
void *sub_02059750(s8 i); /* record of 0x28 bytes. definition s32; ROM narrow 4, ldrsb 9 */
void *sub_02059764(u8 i); /* record of 0x220 bytes. definition s32; ROM narrow 3 of 3 */
s32 sub_02059778(s32 i); /* ROM: 5 of 5 ldrsb */
void sub_020597a4(s32 i);
void sub_020597b8(void *o, s32 v);
void sub_02059860(void *o);
void sub_02059888(void *o, s32 a, s32 b);
void sub_02059e9c(s8 i, s16 x, s16 y); /* i: definition s32; ROM narrow 2. x, y: ROM narrow 2, 2 */
/* C in func_0205A138.c (pushes r0-r3 four bytes in front). As 02058F78: x, y by value. i: ROM narrow 2, ldrsb 15 */
void sub_0205a134(s32 mode, s8 i, Split32 x, Split32 y, u16 e, u16 f); /* e, f: read with ldrh; f only constants */
s32 sub_0205a1a8(s8 i); /* lost parameter; all calls ldrsb; 0205A1D4, 0205A238, 0205A34C and 0205A650 get the same number extended to s8 */
u8 sub_0205a34c(s8 i); /* lost parameter; ROM narrow 4 */
s32 sub_0205a3f8(s32 v);
void sub_0205a650(s8 i); /* lost parameter; ROM narrow 2 of 2 */
void sub_0205b180(s32 x, s32 y);
void sub_0205b1c8(s32 x, s32 y);
void sub_0205b238(s16 scale, u8 angle); /* definition s32; ROM narrow 2, 2 */

s32 sub_0205f034(void);
void *sub_0205f0ac(u16 id); /* entry of 0x0c bytes (ItemSlot, structs_c.h) or 0. id: definition s16; ROM: 2 ldrh unextended = not s16 */
void sub_0205faf0(void);
u16 *sub_020600f4(void *tbl); /* tbl: 0x1f5 pointers to halfwords. K3: ov07 022A1194 leaves it out; the ROM has the result of 0206006C in r0 */
void sub_0206018c(void);
void sub_02061a00(u32 i, u32 flags);
void sub_0206486c(s32 i, u8 a, s16 b, s16 c, s8 d); /* b, c: ROM ldrsh, or asr 16 of a shifted value */
u8 sub_02065048(s32 i); /* lost: goes on to 02062370 */
void sub_020650a4(s32 i); /* lost, the same */
void sub_02066c24(s32 i);
void sub_02066c44(s32 i); /* ldr 4, ldrh 3 */
void sub_0207bb6c(s32 i, s32 b); /* i goes on to 0207C2F4 (the definition calls it unused) */
void sub_0207bbcc(u16 i, s32 b); /* i goes on to 0207C338; ov02 0222DCE0+160 extends a byte - 0x80 to u16 for its only call */
void sub_0207d2d0(u16 v); /* definition s32; goes on unextended to the u16 of 0207D260 */
void sub_0207d2f8(u16 v); /* the same with 0207D298 */
u16 sub_0208116c(void);
void sub_02081b24(s16 v);
/* Text on the debug screen. C in func_02081B54.c (pushes r0-r3 four bytes in front). fmt: const void * as in 02004934 */
void sub_02081b50(s32 x, s32 y, const void *fmt, ...);
void sub_02081c98(s32 a);
s32 sub_020820cc(s32 n); /* random number, both signs */

s16 sub_020cb73c(s32 i); /* K3: ov07 022A0A40 leaves i out */
void sub_020cb754(s32 v);
u8 sub_020cb970(void);
void sub_020cc2bc(void);
/* Sprite list of the menus (ov08, ov09, ov13): entries of 0x10 bytes; i of the others = number in the list */
void sub_020cc4c8(void *list, u32 count);
void sub_020cc61c(void);
void sub_020cc730(void);
void sub_020cc7b4(u16 i, u16 v); /* definition s32 for i; ROM narrow 16 and more, no wide value */
void sub_020cc7e0(u16 i, s32 on); /* the same; ROM narrow 48 */
void sub_020cc81c(u16 i, s16 x, s16 y); /* definition s32; ROM narrow 2, 6, 45 */
void sub_020cc888(u16 *src, void *mon); /* mon: definition s32; result of 02032B4C or 0, kept at 021F7C34 */
s32 sub_020cde3c(u16 id); /* result: first word of the new entry or 0 */
s32 sub_020d9ab4(void); /* lost: result of 020DC0D4(1), its caller uses it */
s32 sub_020d9b30(void);

#endif
