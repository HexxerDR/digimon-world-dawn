#ifndef SHARED_ARM9_GAME_B_H
#define SHARED_ARM9_GAME_B_H
/* Game functions of the arm9 module that ov00, ov01, ov02 (without the battle file) and ov14 call and arm9_game.h /
   arm9_args.h do not declare (stage A), in address order. Same rules and same words as arm9_game.h:
   types from the matched definition, corrected where the ROM shows more.
   "ROM narrow n" = n calls extend right before the call. "ROM wide" = a wider value is handed over unextended.
   "lost" = the matched definition is a thin forwarder without that parameter or result. GUESS = not proven.
   "K3" = some bodies call it with another number of arguments; the ROM backs this line. */
#include "types.h"
#include "shared/structs.h"
#include "shared/structs_b.h"

void sub_0202cc2c(s16 a, s32 b, s32 c); /* a: definition s16, no extension and no wide value seen */
s32 sub_020304f4(void);
s32 sub_02030574(s32 v); /* K3: ov00 021FC15C */
s32 sub_020305b8(u8 v); /* ROM narrow 1 of 1 */
s32 sub_020305fc(u8 v); /* ROM narrow 1 of 1 */
s32 sub_02030640(u8 v); /* ROM narrow 2 of 2 */
/* v of the next two: u16, because the forwarder does not extend it for 02030B7C / 02030BB0 (definition s32) */
void sub_02030b64(s32 id, u16 v);
void sub_02030b98(s32 id, u16 v);
void *sub_02032c38(s32 id); /* enemy record or 0 */
void *sub_02032e4c(u16 id); /* record of 0x1c bytes or 0; definition s32 (u32). id: ROM narrow 2 (ov02 02248DDC, 0224BED8), else ldrh */
void *sub_02032e70(u16 id); /* definition u32; ROM narrow 2, else ldrh */
void *sub_02032ea0(void);
void sub_02032f4c(const void *src);
u8 sub_02033258(void);
s32 sub_020338c4(s32 add);
s32 sub_02033908(void);
u32 sub_02033918(s32 add);
void sub_02033db8(s32 v);
void sub_02033dc8(void);
s32 sub_02033ddc(void);
void *sub_020344b0(s32 i);
s32 sub_02034604(s32 id);

/* Text and tables. u16 * = address of a string of halfwords */
void *sub_0203d390(s32 id); /* id: definition u16; ROM wide 9 of 12. Result: definition u32; address of the text table 0213E7F8, goes to 0203D714 */
/* Loads text b of file a into new memory and returns it (r0 = result of 0204A05C). a: 0203D794+50 extends a computed value. b: definition
   s32; ROM narrow s16 7, ldrsh 1 */
u16 *sub_0203d4a0(s16 a, s16 b);
u16 *sub_0203d528(s16 id); /* definition s32: result of 0203D714; id: ROM narrow 16, ldrsh 25 */
/* Number to text; lost: result of 0203D86C, 19 of 19 callers use it */
u16 *sub_0203da18(s32 v, u16 *buf, u32 flags);
/* lost d: r3 goes on to 0203D86C, all 17 calls set it. b, d: as a, d of 0203D86C, to which they go. Result: see 0203DBAC */
u16 *sub_0203dc1c(s16 a, u32 b, s32 c, u32 d);
u16 *sub_0203deb4(u16 i); /* lost: result of 0203D714. ROM narrow 10 */
u16 *sub_0203defc(u16 i); /* lost, the same. ROM narrow 7 of 7 */

void *sub_0203e4f4(void); /* lost: task object of 02082478 */
s32 sub_0203e58c(s32 v); /* K3: ov00 022036B0 */
s32 sub_0203e5b4(s32 i);
void sub_0203e5c8(void *p, s32 b);
void sub_0203ec28(u16 v); /* ROM narrow 1 */
void sub_02049c54(u8 m); /* this one and the next three: only constants in the ROM, u8 as in the definition */
void sub_02049ca0(u8 m);
void sub_02049cf0(u8 m);
void sub_02049d40(u8 m);
void sub_02049e24(s32 bg0, s32 bg1, s32 bg2, s32 bg3);
/* lost: result of 0204A084 (s32), left uncut. b UNDECIDABLE: the callers hand over -1 or an ldrsh, and it goes on unextended to the s32 of
   0204A084 / 0204A1D8, so s16 and s32 give the same code; s32 as in those two */
s32 sub_0204a32c(s32 a, s32 b, void *res);
s32 sub_0204a368(long a, s32 b, void *res); /* lost: result of 0204A1D8; the rest as above. long: ov02 0222AE78, 0222B234 */
void sub_0204a8e0(s32 id, s32 x, s32 y, s32 w, s16 h, u16 fill);
void sub_0204a984(long id, s32 x, s32 y, s32 w, s16 h, u16 fill); /* long: the same two */
/* Result: ldrsh. i: ROM narrow 3. d: lost, r1 goes on to 0204B84C / 0204B898; ROM wide 4 */
s16 sub_0204b8e4(u8 i, s32 d);
s16 sub_0204b90c(u8 i, s32 d);
void sub_0204bf00(void);
void sub_0204bf38(void);
void sub_0204bf60(void);
/* Empty brackets on purpose, the ONE case: 0203EF9C +10 puts a number into r0 for this call, the eight other
   callers set nothing, and the body overwrites r0 at once. Only a function declared without a parameter list allows both */
void sub_0204bfc4();
void sub_0204c1cc(void);
void sub_0204c1e4(void);
s32 sub_0204cf24(void); /* lost: result of 0204CF78(-1) */
s32 sub_0204cf34(void); /* lost: result of 0204CF8C(-1) */
/* As 0204D180: lost result (index from 0204D500). a: extended in ov00 022033B0+f0 and 022034D0+f0. b, c: the same values go to 0204D180
   there (+c4), where 020CCC20+40 extends both to s16. e: ldrsh [sp, #0x10] in the body. d UNDECIDABLE: only halfword loads and constants
   arrive, and the body hands it on without an extension; s32 as in 0204D180 */
s32 sub_0204d4a0(s16 a, s16 b, s16 c, s32 d, s16 e);
s32 sub_0204d4d0(s16 a, s16 b, s16 c, s32 d, s16 e);
void sub_0204e864(void *a, void *b); /* writes one byte through each */
void sub_0204fbf8(s32 id, s32 b, s32 c); /* b, c: definition u16; ROM wide (ldrsh, mvn) */

void sub_02053dbc(void);
void sub_02053e34(const void *src);
void sub_02053eac(s8 i, const void *src); /* i: ROM narrow 1 of 1 */
s32 sub_02053f00(s32 a, u16 b);
s32 sub_02053f78(s32 a, u16 b);
s32 sub_02053ff0(s32 a, u16 b);
void sub_02054040(s32 i, u8 v);
void sub_0205428c(s32 key, u16 *a, s32 *b);
/* The function overwrites r0 and r1 before it reads them, but both callers set them (r0 extended to u16, r1 a
   constant): the parameters are real and unused */
void sub_02054304(u16 a, s32 b);
u8 sub_02054844(void);
u8 sub_0205497c(u16 id);
s16 sub_0205498c(u16 id, void *a, void *b);
s32 sub_02054b04(u16 id, void *a);
s32 sub_02054d10(u16 id); /* lost: r0 goes on unextended to the u16 of 02032D88 */
s16 sub_02054da8(u16 id, s32 b); /* definition s32; ROM ends in lsl 16 / asr 16. id: as 02054D10 */
u8 sub_02054df8(u8 id); /* definition u16; ROM narrow 1, else ldrb */
/* kind: ROM narrow u8 2 (020555BC, 020556C4), else constants. v: two calls extend; ov02 0224BC78 hands it over unextended = wide */
s32 sub_02054ef0(u8 kind, s32 v, s16 *ids);
s32 sub_0205547c(s32 a, s32 b);
s32 sub_0205551c(s32 a, s32 b);
s32 sub_0205556c(s32 a, s32 b);
s32 sub_02055ca0(s32 key);
s32 sub_02055d18(s32 a);
s32 sub_02056c2c(u8 a); /* definition s32; ROM narrow 1 of 1 */
s32 sub_02056c54(u8 a);

void sub_02058908(void);
void sub_02058b74(void);
/* a: extended at 02059940+184, ov02 0222C934+180, 0222D774+144 and 0223DDC4+20c0 (there from an ldrsh); the word of 02059940+408 is a u16
   local kept on the stack. b, c: definition u16; ROM narrow s16 5, 5. e: the body reads it with ldrh; all callers fit. long: ov02 022444F4 */
s32 sub_02058b9c(u16 a, s16 b, s16 c, u16 d, u16 e, long id);
s32 sub_02058dcc(s32 id); /* lost parameter */
void sub_02058eb8(s32 id); /* lost parameter */
void sub_02059024(s32 id, u8 b);
void sub_020590cc(s32 id, u16 b);
void sub_020592d4(void);
void sub_0205967c(void);
void sub_02059724(void);
void sub_02059914(s8 i); /* i of these six: definition u8 or s32; ROM narrow s8, no other */
void sub_02059940(s8 i, s16 x, s16 y);
void sub_02059e38(s8 i);
void sub_0205a1d4(s8 i, u16 v);
void sub_0205a238(s8 i, s32 id, s16 a, s16 b);
void sub_0205b30c(s32 a); /* empty function; its caller sets r0 */
s32 sub_0205b310(void);
s32 sub_0205b320(void);
void sub_0205b328(void);
void sub_0205b368(s32 a, s32 b);
void sub_0205b38c(void);
s32 sub_0205ecc8(u16 id, s16 n); /* id: ROM narrow 2 */
void *sub_0205f190(s32 id, s32 slot); /* the third parameter of the definition is overwritten (mvn r2, #0) before use */

s32 sub_02060560(u16 a, s16 b, s16 c, u16 d); /* a: ROM narrow 9, no wide call */
void sub_02061c38(u32 i, u32 mask);
void *sub_020623a8(u32 mask); /* record of 0x130 bytes or 0 */
void *sub_020623f4(u32 mask);
void sub_02062b9c(void *p, s32 v); /* v: definition u16; ROM: ldrsh and ldrb values unextended */
void sub_02064050(s32 i); /* K3: ov00 02200808 */
void sub_020640d8(s32 i); /* K3: ov00 022009DC */
void sub_0206659c(void);
void sub_020667a8(void);
void sub_02066f3c(s32 i, u16 v);
void sub_02066f54(s32 i, u16 v);

/* oam: two words. The definition has two more parameters that no caller sets; the ROM never reads r2, r3 as handed
   over, they are its locals */
void sub_020752f8(void *oam, u16 v);
void sub_020754a4(void *oam, u16 v);
void sub_0207a6a4(s32 a, s32 b, s32 c, s32 d, u16 e, s32 i); /* b, c: definition s16; ROM wide 2, 2 */
void sub_0207a7f0(s32 a, s32 b, s32 c, s32 d, u16 e, s32 i); /* ROM wide 4, 1 */
void sub_0207c134(s32 i, s16 v);
void sub_0207c174(s32 i, s16 v);
void sub_0207c1b4(s32 i, u16 v);
void sub_0207c2bc(s32 i, u16 mask);
void *sub_0207c2f4(s32 i); /* record of 0x58 bytes or 0 */
void sub_0207d320(s32 i, u16 v); /* v: definition u8; ROM narrow u16 33 */
s32 sub_0207d390(s32 i);
void sub_0207d47c(s32 i);
void sub_0207d4b0(s32 i);
void sub_0207d518(s32 i);
void sub_0207d83c(s32 i);
void sub_0207d850(s32 i);
u8 sub_0207d864(s32 i);
void sub_0207d958(s32 a, void *src, s32 off, s32 h); /* h: definition u16; ROM: 4 of 4 load a word */
/* h, i: the body hands their addresses to 0207DA60, which reads and writes halfwords. a, c, d, f, g UNDECIDABLE: the only caller, ov02
   02250BE0, sets them to constants and the body reads none of them; s32 as in 0207D958. dst: gets an address, not read either */
void sub_0207d9bc(s32 a, void *src, s32 c, s32 d, void *dst, s32 f, s32 g, u16 h, u16 i);

/* Files */
void *sub_0207dbfc(const char *path); /* the file in memory or 0; path goes to 0200AAE0 (FS_OpenFile) */
u32 sub_0207dd30(void *out, const char *path); /* writes the address through out, returns the size */
u32 sub_0207de44(void *out, const char *path);
void sub_0207df58(void *dst, const void *a, const void *b); /* joins two texts */
void sub_0207e10c(const void *src, void *dst, u8 add, u32 n);
void sub_0207ec20(const void *src, void *dst, s32 x, s32 y, u16 w, u16 h); /* x, y: definition s16; ROM wide 6, 6 */
void sub_0207edac(void *a, void *b, void *c, void *d); /* a, b: words; c, d: halfwords, two users read them signed */
void sub_0207ee30(void *p);
void *sub_0208020c(u16 k);
u16 sub_02080aac(void);

s32 sub_02082090(s32 n); /* random number below n. Result: definition u16; five callers cut it to u16 again (ov02 02228968) = wide */
void sub_020823e8(u32 id); /* K3: ov14 022A56A0 and 022A6BB4; ROM: cmp r0, #1 / popls = unsigned */
void sub_0208244c(u32 priority); /* goes on to 02082400, which compares it unsigned (blo, pophi) */

void sub_020cc960(s32 f, u16 b, s32 c);
void sub_020cca80(s32 f, u16 b, s32 c);
s32 sub_020ccba0(s32 p);
s32 sub_020ccbdc(u32 a, s32 b);
s32 sub_020cccd4(s32 f);
/* No C in src under its own name. ROM: pushes r0-r3; r0 = four bytes, r1 = number of rows, r2 and r3 compared signed */
s32 sub_020ccd2c(Box8 box, s32 n, s32 x, s32 y);
u16 *sub_020ccee8(void *mon); /* K3: ov14 022A65A4; name of the record (020304EC) or the text 0211C03C; definition s32 */
s32 sub_020cd124(void);
void *sub_020cd7fc(s32 a);
s32 sub_020cdf4c(void *a, void *b);
s32 sub_020ce040(void *a, void *b, s32 *c, s32 *d);
s32 sub_020ce2e0(void *a, void *b, void *c);
s16 *sub_020ce81c(u16 id); /* definition u8 *(u32); all callers read halfwords; ROM narrow 1 */
void *sub_020ce888(u16 id); /* definition s32; ROM narrow 1 of 1 */
s32 sub_020cf314(void *ent, s32 count, s32 base, s32 flag);
s32 sub_020cf6bc(s32 i); /* K3: ov14 022A5AC0. Callers discard the result */
s32 sub_020cfb40(s32 i, s32 start, s32 a, s32 b);
void sub_020cfc44(s32 i, s32 b, s32 c, s32 d);
void sub_020cfd04(s32 i, s32 b);
void sub_020cfd94(s32 i, s32 b);
/* c: definition s16; ROM wide 1 and 44. d: definition s16; constants, and ov06 02295D88 hands over a whole register (mov r3, r7) */
void sub_020cfe24(s32 i, s32 b, s32 c, s32 d);
void sub_020cfec4(s32 i, s32 b, s32 c, s32 d);
void sub_020d2ee8(s32 a, s16 b, s16 c);
void sub_020d2f58(void);
s32 sub_020d2f78(void);
void sub_020e5bb0(s32 a); /* lost: r0 goes on to ov00 021FA95C */
void sub_020e5c14(void);
void sub_020e5c54(void);
void sub_020e9330(s32 a);

#endif
