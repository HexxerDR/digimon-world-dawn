#ifndef SHARED_ARM9_GAME_H
#define SHARED_ARM9_GAME_H
/* Game functions of the arm9 module that ov11, ov12, ov15, ov16 and ov17 call, in address order.

   Where the types come from:
   - return type and parameters: the matched definition in src/arm9, not the callers.
   - mwccarm does not extend a narrow parameter again inside the callee, so a matched definition with s32 is no
     evidence against s16/u8. The CALLERS in the ROM show it (argtypes.py): an extension right before the call means a
     narrow parameter; a halfword load or a computed value handed over without extension means a wide one.
     "ROM narrow n" = n calls extend. "ROM wide n" = n calls hand over a wider value unextended (work_sd1/wide.py). Where
     both occur the parameter is wide and the narrow calls hold a cast or a narrow variable: a wide value handed to a
     narrow parameter would always be extended.
   - "lost": the matched definition is a thin forwarder without the parameter or the result (the register just passes
     through); the type is that of the function behind it.
   - pointers to task objects, records and parameter blocks are void *: every user has its own struct for them.
   - GUESS = not proven by the definition or the ROM. */
#include "types.h"
#include "shared/structs.h"

s32 sub_0202a5f4(void);
void sub_0202a610(s32 a);
/* Creates a cursor task, returns its id. fn: a callback or 0; definition s32, ov17 hands over functions. */
s32 sub_0202a7c4(s16 a, s32 b, void *fn); /* b: definition s16; ROM wide 4 */
void sub_0202b404(s32 id);
void sub_0202b7b8(s32 id); /* lost: r0 goes on to 02082478 */
void sub_0202b7d4(s32 id); /* lost, the same */
s32 sub_0202b828(s32 id); /* lost, the same */
s32 sub_0202b8b0(void *task); /* returns -1 or a halfword of the object */
/* Definition u16 for a to d. ROM wide: loaded with ldrsh or shifted, handed over unextended. */
s32 sub_0202b93c(s32 x, s32 y, s32 w, s32 h, u16 e, s32 id);
s32 sub_0202ba14(s16 a, u16 b, s32 id); /* a: ROM narrow 4 of 4 computed values */
s32 sub_0202bf7c(u16 a); /* a: ROM narrow 2. Result: every path of the ROM sets r0 (0 or the result of 0202C064 / 0202C044), all callers test it */
void sub_0202c1a8(s32 a, s32 b, s32 c, s32 d, s32 e, u16 f);
void sub_0202c1ec(u16 *a, s16 b, s8 c, s8 d, u16 e); /* a: definition s32; callers hand over texts (0202E574, 0203D714, 0203DF14). ROM narrow 3, 5, 5 */
void sub_0202cb34(void);
s32 sub_0202cbc4(void);
u32 sub_0202cbf8(void);
s32 sub_0202d068(u16 a, u16 *b, u16 *c, u16 *d, s16 e, s16 f, s16 g); /* b, c, d: texts (results of 0203D440) or 0 */
s32 sub_0202de1c(void);
void sub_0202de40(void);
void sub_0202de5c(void);
/* a: goes on unextended to the u16 of 0204CCA4 / 0204CD00; b, c are extended there = wide */
void sub_0202e000(u16 a, s32 b, s32 c);
void sub_0202e088(u16 a, s32 b, s32 c);
/* a of these two: extended at 020428E0+44, goes on unextended to the u16 of 0204CD5C / 0204CDB4; b, c are extended there */
void sub_0202e110(u16 a, s32 b, s32 c);
void sub_0202e1bc(u16 a, s32 b, s32 c);
void sub_0202e268(u32 a, s32 b);
void sub_0202e2c8(s32 a, s32 b, s16 c);
/* a, b: definition s16; ROM hands over ldrh values unextended, so not s16. b: stored with strh, no wide call = u16. d: ROM
   narrow 2. */
void sub_0202e2e8(s32 a, u16 b, s32 c, s16 d);
void sub_0202e370(s32 a, u16 b, s32 c, s16 d);
void sub_0202e450(void);
void sub_0202e464(void);
/* x, y: definition s16; ROM wide 2 and 2, 10 and 4. Result: definition u16; the s32 of 0207A944 / 0207AAA8 (or -1) unextended */
s32 sub_0202e4a0(u16 a, s32 x, s32 y, u16 d, u16 e, s16 f, u16 g, s16 h);
s32 sub_0202e4f8(u16 a, s32 x, s32 y, u16 d, u16 e, s16 f, u16 g, s16 h);
u16 *sub_0202e574(s16 a); /* lost: result of 0203D714 (text). a: extended at 0202C1A8+14, no wide call; its siblings 0203D440 and 0203D720 take an s16 */
void sub_0202e748(void);
/* 0x0202E85C, the only function here that has a real name. */
void SetDigimonLevel(void *mon, s32 level);
void sub_0202ea00(s32 a);
void sub_0202ea98(s32 id); /* one caller declares s32; the function behind it, 0202BD68, is void */
s32 sub_0202eafc(s32 a); /* definition s16; ROM wide 7 */
void sub_0202eb88(s32 mode);

u16 *sub_020304ec(void *mon); /* mon + 8: its name; definition s32. Nine uses go into the text parameter of 0203DB84 */
s32 sub_02030698(s32 i);
s32 sub_020306dc(s32 i);
s32 sub_02030714(s32 i);
void sub_02030b7c(void *mon, u16 b);
void sub_02030bb0(void *mon, u16 b);
s32 sub_02030c64(s32 a);
void sub_02030d14(s32 a);
void sub_02030d44(s32 id, void *dst);
void *sub_02032ae4(s32 id); /* record of 0x164 bytes or 0 */
s32 sub_02032b74(void);
void *sub_02032ba4(s32 i);
void *sub_02032e88(void);
s32 sub_02032e94(void); /* lost: result of 0202A560 */
s32 sub_02033000(s32 a);
void sub_020330b8(s32 a);
s32 sub_020330f0(s32 a);
s32 sub_020331d4(s32 a);
void sub_02033208(s32 a);
s32 sub_02033448(u16 idx, s32 x, s32 y, s32 d, u16 e); /* idx: extended at 02069768+26c, no wide call. x: definition s16; ROM wide 6 of 6. d: see 0207AAA8 */
void sub_020339e4(s32 a);
void *sub_02033c34(s32 idx);

/* Text: these return the address of a string of halfwords. The definitions spell the address u32, s32 or s16 *, or
   lost it; u16 * because 0203DB14 and 0203C60C read it as u16 *. */
u16 *sub_0203bfac(s16 i); /* lost: 0203D714. i: extended at 02056E8C+18, no wide call */
u16 *sub_0203c5e8(u16 *text); /* ROM: loads only r1 = 0x101, jumps to u16 *0203C60C(u16 *, s32) */
void sub_0203d3dc(void);
u16 *sub_0203d40c(s32 i);
void sub_0203d43c(void);
u16 *sub_0203d440(s16 i); /* ROM narrow 7 */
u16 *sub_0203d714(const void *table, u32 i); /* table: definition u32; an address in all 171 calls, result = table + ((u32 *)table)[i] */
u16 *sub_0203d720(s16 i); /* ROM narrow 37 */
/* lost: result of 0203D88C (end of the text); 32 callers use it. a: unsigned, the ROM widens it to 64 bits with mov r1, #0.
   d: flags, tested bit by bit in 0203D88C */
u16 *sub_0203d86c(u32 a, s32 b, u16 *text, u32 d);
u16 *sub_0203db84(s16 a, u16 *text); /* returns the text of slot a (0203DC4C) in r0; text goes to 0203C5E8 */
/* a: extended in ov06 0228AA50+b58, no wide call. Result: jumps to 0203DC1C, whose last call is 0203DB84, so r0 = its text. No caller reads it, but
   0204DFE0 has the ROM's registers only when the call gives a value (8 words off with void); the other callers fit both */
u16 *sub_0203dbac(s16 a, s32 b, s32 c);
u16 *sub_0203df14(u16 i); /* lost: 0203D714. i: extended at 020E77BC+134c, no wide call */
u16 *sub_0203df2c(s32 i);

void sub_0203e548(void);
void sub_0203e8ec(s32 i, s16 v); /* v: definition u16; ROM narrow s16 6 */
s32 sub_0203e908(s32 i);
void sub_0203e950(u8 a); /* ROM narrow 43 */
void sub_0203ebc4(u8 a); /* ROM narrow 10 */

void sub_02049a58(void);
void sub_02049a70(void);
void sub_02049ab4(void);
void sub_02049acc(void);
void sub_02049d94(s32 a, s32 b, s32 c, s32 d);
void sub_02049f5c(void *req);
/* Definition void. ROM: the new top address stays in r0, and the callers (also 0203C60C) use it as the memory. */
void *sub_0204a05c(s32 size);
u16 *sub_0204a3a4(void *req); /* lost parameter */
u16 *sub_0204a3d0(void *req); /* lost parameter */
void sub_0204a3fc(s32 a, void *gfx);
/* b, d: definition u8; ROM narrow s8 1 and 2 */
u16 sub_0204b184(void *gfx, s8 b, u16 c, s8 d, s16 e, s16 f, s16 g, s16 h, s16 i, s16 j);
u16 sub_0204b20c(void *gfx, s8 b, u16 c, s8 d, s16 e, s16 f, s16 g, s16 h, s16 i, s16 j);
void sub_0204b62c(s32 a, s16 b, s16 c);
void sub_0204b64c(s32 a, s16 b, s16 c);
void sub_0204b934(u8 bg, u16 key); /* ROM narrow 4, 2 */
void sub_0204b99c(u8 bg, u16 key);
void sub_0204becc(s32 a);
void sub_0204bfa4(s32 a); /* definition u16; ROM: 3 ldrsh values unextended */
void sub_0204c158(void);
void sub_0204c19c(void);
void sub_0204c1b4(void);
void sub_0204c1fc(void);
void sub_0204c214(void);
void sub_0204c8ac(s32 a, s32 b, s16 c); /* a: ROM wide 45. c: ROM narrow */
void sub_0204c98c(s32 a, s32 b, s16 c); /* a: ROM wide 2, narrow 2. c: ROM narrow 1 */
/* a: wide: 0203C984+6c, 0203CC88+6c, 0204EDBC+13c, 0204EF08+13c hand over sums unextended; the 5 calls that extend do it for their own
   u16. b: ROM wide 2, narrow 2 */
void sub_0204cba0(s32 a, s32 b, const void *c); /* c: definition s32; 0204CBC8 behind it hands it to 020075BC as the source */
void sub_0204cbb4(s32 a, s32 b, const void *c); /* the same */
/* c: ov02 0223DDC4 extends its values to u16 before the calls. d, e: ROM narrow 3, 12. Result: 0223DDC4 stores r0 of all four */
s32 sub_0204cca4(s32 a, s32 b, u16 c, s16 d, s16 e);
s32 sub_0204cd00(s32 a, s32 b, u16 c, s16 d, s16 e);
s32 sub_0204cd5c(s32 a, s32 b, u16 c, s16 d, s16 e);
s32 sub_0204cdb4(s32 a, s32 b, u16 c, s16 d, s16 e);
s32 sub_0204cf44(void);
s32 sub_0204cf78(s32 a); /* lost: result of 0204CFA0 */
s32 sub_0204cf8c(s32 a); /* lost, the same */
void sub_0204d030(s32 a);
void sub_0204d044(s32 a);
s32 sub_0204d180(s16 a, s16 b, s16 c, s32 d, s16 e); /* lost: index from 0204D1E0. ROM narrow 5, 1, 1 */
s32 sub_0204d1b0(s16 a, s16 b, s16 c, s32 d, s16 e);
void sub_0204d430(s32 a);
void sub_0204d444(s32 a);
s32 sub_0204d620(s32 a, s32 b, s32 c, s32 d, s16 e, s16 f, s16 g); /* lost: index from 0204D670 */

void sub_0204e82c(s32 a, s32 b);
void sub_0204e848(s32 a, s32 b);
/* files: a result of 0205ADF0; 0204E9E4 behind it opens them. d: goes on unextended to the s8 of 0204E9E4 (0204E8D4 extends) */
void sub_0204e89c(char *const *files, s8 b, s32 c, s8 d);
/* c of the next three: some calls extend to s8, others hand over ldrb, ldrsh or computed values unextended = wide */
/* Result s32: UNDECIDABLE beyond LIKELY (our decision): only 020E946C needs it, every other caller fits s8 as well and no
   caller uses the full word; the bodies cut the value to s8 themselves (+0x70 lsl, +0x78 asr). s32 as 0204EDBC and 0204EF08 */
s32 sub_0204e8d4(s32 a, s32 slot, s32 c);
s32 sub_0204e95c(s32 a, s32 slot, s32 c);
s32 sub_0204edbc(s32 a, s32 slot, s32 c);
s32 sub_0204ef08(s32 a, s32 slot, s32 c);
void sub_0204f208(u32 key);
void sub_0204f25c(u32 key);
void sub_0204f384(s32 slot); /* lost. ROM: ldrsb, ldrsh and ldrb values handed over unextended = wide */
void sub_0204f4a4(s32 slot); /* lost, the same */
/* Window from a WindowDesc (0x30 bytes, structs_e.h), returns its number: u8, as in the definition. 0204D8BC, ov06 02290F6C and
   ov12 022AB12C fit u8 as soon as the byte at +0x0c of the block is u8 (ROM: ldrb) */
u8 sub_0204f510(void *cfg);
/* Record of 0x48 bytes or 0. id: 14 calls extend to u8, but ov17 022A5BC4 hands over a word unextended = wide. */
void *sub_0204fbdc(s32 id);
void sub_0204fc2c(u8 id, s32 b, s32 c, s32 d, s32 e); /* b, c: definition u16; ROM wide */
s32 sub_0204fc64(u8 id);
/* y: definition s32; ROM: no wide call (constants, ldrsh, ldrsb). ov07 02291FD0 loads its s16 y from the stack anew for this
   call and for 02051724, whose y is wide: the two types differ. The bodies fit s16 with y + row */
void sub_0204fda8(u8 id, s32 x, s16 y, s32 w, s16 h, s32 tile);
void sub_0204fe74(u8 id, s32 x, s16 y, s32 w, s16 h, s32 tile);
void sub_0204ff40(s32 id); /* definition u8; ROM: 72 calls, none extends = wide */
void sub_0204ff5c(s32 id, s32 b, Rect16 rect, s32 d, s32 e);
/* a: goes on unextended to the u16 of 0207A944 / 0207AAA8; ROM narrow 2 (020EDC5C, 020EE22C), no wide call. x, y: definition
   s16; ROM wide. d: wide: ov17 022A7170+1a0 and +1dc hand over sums unextended, the body cuts the value to u16 itself. slot: the
   body loads the whole word (ldr) */
s32 sub_0205014c(u16 a, s32 x, s32 y, s32 d, s32 e, s32 f, u16 g, s16 h, s32 id, s32 slot);
u8 sub_020502a0(s32 id, s8 b); /* id: definition u8, ROM wide. b: 020DFA00+434 extends an ldrsh to s8, no wide call */
void sub_02050304(s32 id, s32 b, s32 x, s32 y);
void sub_02050368(s32 id, s32 b, s32 c);
void sub_02050378(s32 id, s32 b, s32 c, s32 d);
void sub_02051330(void *text);
/* id: definition u8, ROM wide. x, y: ROM wide 27, 8. g: 19 calls extend to u16, but ov16 022A5A9C hands over its counter unextended = wide. text: definition s32; it gets the results of the text
   functions above. */
void sub_02051724(s32 id, s32 b, s32 x, s32 y, s32 e, u16 *text, s32 g, u16 h, u16 i);
/* id: goes on to 0204FBDC (s32), none of 76 calls extends. c: ROM wide 6. e, h: the body loads whole words (ldr [sp, #0x40],
   [sp, #0x4c]). h: 02056EF0+f8 and 02056FF8+174 hand over a byte + 2 / + 1 without extension = wide; the (u8) in ov14 and
   020EA920 are those callers' own (K4). i, j: the body loads them with ldrb [sp, #0x50] and ldrh [sp, #0x54] */
void sub_02051a04(s32 id, s32 b, s32 c, s32 d, s32 e, u16 *text, s32 g, s32 h, u8 i, u16 j, u16 k);
void sub_02051bc4(void *text);
void sub_02052474(s16 x, s16 y, void *text); /* ROM narrow 2, 2 */
void sub_020525b0(void *text, s32 x, s32 y, s32 id); /* x, y: ROM wide 29, 31. id: 02051724 hands over its wide id unextended */
void sub_020529ac(void);
void sub_020529c4(void);
/* str: only read (ldrh), 0205FAF0's title is constant data */
s32 sub_02052a0c(void *text, const u16 *str, u16 i, s32 limit); /* definition u16; 02052E08, 02052E3C, 02052E94 cut its result to u16 */
void sub_020537a0(s32 bit); /* one caller declares s32; ROM jumps to 0202BD2C, which is void */
void sub_020537b4(s32 bit);
s32 sub_020537c8(s32 bit); /* lost: result of 0202BDAC */
s32 sub_02055810(void *a, s16 b); /* b: 02055860+50 extends level + 1 for this call only (its own counter stays 32 bits); all other calls ldrsh */
/* Not called by the five files; settled because the brief asks for it. ROM: ends in lsl 16 / lsr 16 = u16. */
u16 sub_02055d70(void *a, s32 n);
void sub_020586dc(void);
s32 sub_02058700(void);
void sub_02058854(void);
void sub_02058898(u8 a, u8 b, u8 c, void *d); /* d: definition u32; its callers hand over addresses */
void sub_020588d4(u8 a, u8 b);
void sub_020588f8(u32 a);

/* The paths of palette, characters and screen of background i, or 0. Table 02124C88; its users hand the words to 02081E68 ... */
char *const *sub_0205adf0(s32 i);
void sub_0205b154(s32 x, s32 y);
void sub_0205b1a4(s32 x, s32 y);
void sub_0205b1ec(u8 angle); /* ROM narrow 3 */
s32 sub_0205b2b8(void *mon); /* both callers set r0; it goes on to 02034060 */
s32 sub_0205b318(void);
void sub_0205b32c(void);
u32 sub_0205b330(void);
void *sub_0205b340(void);
void sub_0205b350(s32 a, s32 b);
void sub_0205b380(void);
s32 sub_0205fb14(void *cfg);
void sub_0205fc44(s32 h);
void sub_0205ffa0(s32 h, s32 v); /* v: definition u16; ROM hands over ldrsh values unextended */
void sub_0205ffb8(s32 h); /* lost parameter */
void sub_02060004(s32 h, u16 *ids); /* list of ids: 0205FB14 stores the ids of its setup block at the same +0x28 */
u16 **sub_0206006c(void); /* table of texts, the first field of the setup block of 0205FB14 */
void sub_020603a0(void);
void sub_020603f0(void);
void sub_02060440(s32 a);
void sub_020604e8(void);
void sub_02060524(void);
s32 sub_02060a74(u16 a, s16 b, s16 c, u16 d);
void sub_02060f88(u16 a, s32 b, s32 c, u16 d, u32 i); /* b, c: wide: 0203FF34+4c, +a4 and +fc hand over a halfword - 1 unextended */
void sub_02061b58(u32 i, u32 flags);
void sub_02061c68(void);
void sub_02061c88(void);
void sub_02061d5c(u32 i); /* wide: 02037658+10c hands over a word, 020391C4+24 an ldrsh, both unextended; the body compares unsigned (pophs) */
void *sub_02062338(u32 i); /* record of 0x130 bytes or 0 */
void *sub_02062370(u32 i);
void sub_020664ac(void);
void sub_02066dcc(s32 i, u16 k);
void sub_02066e84(s32 i, u16 k);
void sub_02067670(void *a, s32 b, s16 c); /* b: definition s16; ROM wide 2 of 3 */
void sub_020677e0(void);
void sub_02067828(void);
void sub_02067c30(void);
void sub_02067cc0(void *req);
s32 sub_02067db4(u8 id);
void sub_02067fa8(void *req);
s32 sub_02068024(u8 id);
void sub_0206871c(s8 a, s8 b); /* both go on unextended to the s8 of 0204E8B8 */
void sub_020687a0(void);
s32 sub_020687d0(s32 a, s32 b, s32 c, s32 d);
void sub_02069768(s16 i, void *cfg);
void sub_02069dc8(s16 i);
void sub_02069fc8(s16 i);
void sub_0206a030(s16 i, void *mon);

s32 sub_02073428(const s16 *rects, s32 n); /* only reads */
s32 sub_020743d4(u16 *a);
void sub_0207445c(s32 i, s16 *value, s16 target, s16 step); /* 0207448C reads all three back with ldrsh and adds step to *value until target */
s32 sub_0207448c(s32 i);
s32 sub_020774a4(s32 a, void *cfg);
void sub_0207765c(s32 h);
s32 sub_020778ac(s32 h); /* lost parameter; result ldrsh or 0 */
void sub_020778c4(s32 h, s32 v); /* v: definition u16; ROM: 30 calls hand over ldrsh values unextended */
void sub_02078658(s32 h); /* lost parameter */
u32 sub_02079f30(void);

/* x, y: definition s16; ROM wide more than 50 each. a, d, e: ROM narrow 3 and 4, 6 and 2, 1 and 1 */
s32 sub_0207a944(u16 a, s32 x, s32 y, u16 d, u16 e);
s32 sub_0207aaa8(u16 a, s32 x, s32 y, s32 d, u16 e); /* d: ov12 022A76B4 hands over its s32 unextended (mov r3, fp) = wide */
void sub_0207ac0c(void);
void sub_0207ac30(void);
void sub_0207ac54(s32 i);
void sub_0207ad14(s32 i);
/* b, c: definition u8, u16; ROM hands over ldrsh and ldrh values unextended = wide */
void sub_0207c034(s32 i, s32 b, s32 c);
void sub_0207c078(s32 i, s32 b, s32 c); /* b: wide: 02037658+184 hands over a sum unextended; the 9 calls that extend to s8 do it for their own value */
u8 sub_0207c0bc(s32 i);
void sub_0207c21c(s32 i, u16 bits);
void sub_0207c250(s32 i, u16 bits);
void sub_0207c284(s32 i, u16 bits);
void *sub_0207c338(s32 i); /* record of 0x58 bytes or 0 */
/* x, y: wide: 0203642C+1b8, 02036330+b8 and 02037658+170 hand over sums unextended */
void *sub_0207c37c(s32 i, s32 x, s32 y);
void *sub_0207c3c8(s32 i, s32 x, s32 y);
void *sub_0207c414(s32 i, Fx32 x, Fx32 y);
void sub_0207d260(s32 i, u16 v); /* v: definition u8; ROM narrow u16 3 */
void sub_0207d298(s32 i, u16 v);
void sub_0207d358(s32 i, u16 v);
/* file: definition s32; it goes on to 020C7A80, which reads the file. Result: definition s32; 23 callers shift it lsr, none asr */
u32 sub_0207e2e4(void *file, void *pal);
s32 sub_0207e360(void *cfg);
void sub_0207e450(s32 h); /* lost parameter */
void *sub_0207e8e0(s32 h); /* lost: object of 0207EB8C */
s16 sub_0207e8ec(s32 h); /* lost parameter */
void sub_0207e9d8(s32 h, s32 d);
s16 sub_0207ea2c(s32 h); /* lost parameter */
void sub_0207eee8(s16 a, s16 b, s16 c, s16 d);
/* a: goes on unextended to the s16 x of 02052474; ROM narrow 1 of 1. c: definition s32; a text (goes to 020743D4 and 02052A0C) */
void sub_0207ef4c(s16 a, s16 b, u16 *c, s32 d, u16 e);
void sub_0207f158(void *a, s32 b, u16 c, u16 d); /* c, d go on unextended to the u16 i and p of 0207F1D0; c: callers only constants */
void sub_0207f194(void *a, s32 b, s32 c, s32 d);
void sub_0207f324(void *gfx, s32 b, s32 c, s32 d, s16 e, s16 f, s16 g, s16 h, s16 i, s16 j, s16 k, s16 l);
void sub_0207f710(void *gfx, s32 b, s32 c, s32 d, s16 e, s16 f, s16 g, s16 h, s16 i, s16 j, s16 k);
void sub_0207f990(void *gfx);
void sub_0207fc20(void *a); /* definition s32, stored at +0x24; 0207FD7C reads a word through it */
u8 sub_0207fd5c(void);

s32 sub_020801a8(s32 x, s32 y, s32 w, s32 h);
s32 sub_0208023c(void);
void sub_020807b4(void);
void sub_020807cc(void);
s32 sub_020807f4(void);
/* ROM: ldr r0, =address / ldrh r0, [r0, #n] / bx lr. No argument, returns u16. More of them: arm9_args.h */
u16 sub_0208113c(void);
u16 sub_0208114c(void);
u16 sub_0208115c(void);
u16 sub_0208118c(void);
u16 sub_0208119c(void);
void sub_02081cc4(void);
void sub_02081cdc(void);
/* The loaded block or 0: result of 02081D00, freed with 020C6D28 on failure; all 100 callers use it */
/* path: goes on to 0200AAE0 (FS_OpenFile) */
void *sub_02081e68(void *dst, const char *path);
void *sub_02081f10(void *dst, const char *path);
void *sub_02081fb8(void *dst, const char *path);
/* Tasks. 02082320: definition void; ROM: the new object stays in r0 up to the return. fn: address of the task
   function (stored at +0). void * because most bodies hand it over through a cast to void *. */
void *sub_02082320(void *fn, u16 priority);
void sub_020823d8(void *task);
void *sub_0208245c(void); /* definition s32 (a word loaded from 021EE204); its users read the object through it */

s32 sub_020cc8c4(void);
s32 sub_020cc8cc(void);
/* mon: definition s32; goes on to 02030C20. Result: definition s32; ldrsh, 020EDF48 hands it unextended to an s16 */
s16 sub_020cce50(s32 a, void *mon);
void *sub_020cd158(s32 i);
u16 *sub_020cd308(void *a); /* a + 8: a text, ov16 022A5A9C hands it to 02051724 */
s32 sub_020cd744(s32 a);
void sub_020d3598(s32 a, s32 b, s32 c, s32 d);
s32 sub_020d3618(void);
void sub_020d5c40(s32 a, s32 b);
s32 sub_020d5cd8(void);
u32 sub_020d99ec(void);
void sub_020d9a2c(void);
s32 sub_020d9a54(void);
s32 sub_020d9a74(void); /* lost: result of 020DC0D4, 5 of 6 callers compare it with 0 */
/* a: address, b: its size (arm9 020D92F8, 020E101C). Result UNDECIDABLE: all 32 callers discard it; s32, the result of 020DC334, as the
   forwarders 020D9A74, 020D9A90 and 020D9AA8 next to it pass theirs on */
s32 sub_020d9a84(const void *a, s32 b, s32 c);
u32 sub_020d9a90(void); /* lost: result of 020DC378 */
void *sub_020d9aa8(void); /* lost: result of 020DD25C, an address: source of 020075BC in ov02 0222F2E4, 0224DEA8 */
void sub_020d9ac4(void);
void *sub_020d9b24(void);
void *sub_020d9c24(void); /* definition s32 (a loaded word); 020E1F80 and ov12 read, write and copy through it */
void sub_020e8fec(DigimonListState state, s32 b, s32 c, s32 d); /* 020E905C behind it returns nothing (r0 is an address at its end); no caller reads r0 */
void sub_020e92e4(void);
s32 sub_020e9304(void);
u32 sub_020e9320(void);
void *sub_020e9400(void); /* definition s32 (a loaded word); its users read words through it */
void sub_020e9424(void *dst); /* DigimonListState *; ov12 hands over a computed address */

#endif
