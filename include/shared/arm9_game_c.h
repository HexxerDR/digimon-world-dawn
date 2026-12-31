#ifndef SHARED_ARM9_GAME_C_H
#define SHARED_ARM9_GAME_C_H
/* Game functions of the arm9 module that ov06 and ov07 call and arm9_game.h / arm9_game_b.h / arm9_args.h do not declare
   (stage B), in address order. Same rules and same words as arm9_game_b.h.
   "ROM narrow n" = n calls extend right before the call. "ROM wide" = a wider value is handed over unextended.
   "lost" = the matched definition is a thin forwarder without that parameter or result. GUESS = not proven.
   "K3" = some bodies call it with another number of arguments; the ROM backs this line. */
#include "types.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/structs_c.h"

Rect16 sub_0202b6e8(s32 id); /* by value: hidden pointer in r0, id in r1 */
void sub_0202b7fc(s32 v, s32 id);
void *sub_0202b8fc(s32 i, s32 id); /* entry of 0x0c bytes or 0 */
s32 sub_0202bb44(s16 a, s32 b, s32 id); /* ROM narrow 3 of 3 */
s32 sub_0202c064(u16 i, s16 x, s16 y); /* lost: result of 0202C084. ROM narrow 3, 3, 3 */
void sub_0202d01c(u16 a, u16 *b, u16 *c); /* b, c: definition s32; texts, they go on to 0202D068 */
s32 sub_0202d05c(void); /* lost: jump to 0202DE1C */
void sub_0202e550(void *p); /* one byte, 0xff = none */
void *sub_0202e58c(s32 id); /* record of 0x78 bytes or 0 */
void sub_0202e5d4(s32 id, u32 bits);
void sub_0202e5f0(s32 id, u32 bits);
s32 sub_0202e610(s32 a, s32 key, u32 mask);
void sub_0202e678(s32 a, u32 mask);
void sub_0202e6c8(u32 mask);
u32 sub_0202e9d0(void);
s32 sub_020306a8(s32 v);
u16 sub_020306ec(s32 i);
s32 sub_020307fc(s32 a); /* a: ROM narrow u8 4, 14 hand over a call result. K3: ov07, six functions leave it out */
u16 sub_02030c10(s32 id); /* lost: 02030C20 of the record */
u16 sub_02030c20(void *mon); /* 0 when mon is 0. K3: ov06 and ov07 leave the argument out */
s32 sub_0203109c(void *mon, s32 id, void *out); /* out: one halfword */
s32 sub_0203154c(void *ctx, s32 v, void *out);
s32 sub_020324dc(void *mon, s32 key, s32 slot);
s32 sub_02032540(void *mon);
s32 sub_02032a5c(void *mon, s32 b, s32 c);
s32 sub_02032aa4(s32 id);
void *sub_02032d88(u16 i); /* definition u32; ROM ldrh 16, narrow 2 */
void *sub_02032db8(s32 v);
void sub_02033028(s32 a, s32 b);
s16 sub_02033064(void); /* definition s32; ROM ends in lsl 16 / asr 16 */
s32 sub_020333c4(u16 i, s32 b, s32 c, u16 d, u16 e); /* i: ROM narrow 1; b: ROM wide 5 */
void sub_020334cc(u32 i, u16 v); /* v: ROM narrow 4 of 4 */
void sub_020334f8(u32 i, u16 v); /* the same */
s16 sub_0203383c(s32 id, s32 v);
s32 sub_0203387c(s32 id, s32 v);
s32 sub_02033b1c(void);
s32 sub_02033c64(long v); /* long: ov02 0223B980 */
void sub_02033d10(void);
s32 sub_02033d64(void);
s32 sub_02033f00(s32 *hours, s32 *minutes, s32 *seconds); /* the third may be 0; the play time in 1/64 seconds: / 230400, % 230400 / 3840, % 3840 / 64 */
u16 *sub_0203441c(s32 id); /* lost: text of 0203DE9C, 5 of 5 callers use it */
void sub_02034470(s32 a, s32 b, s16 c, s8 d); /* c, d: ROM narrow 1 of 1 (ov06 02287620: lsl 24 / asr 24); d: definition u8 */
void sub_02034d00(void *o);
s32 sub_02035088(void *mon);
void sub_02035a2c(void);
s32 sub_02035e48(void);
/* Result: the task id of 020824B8, 5 of 5 callers use it. Parameters five to eight on the stack */
s32 sub_0203bfc4(u16 *a, s32 b, s32 c, s32 d, s16 e, s16 f, u16 g, u16 h); /* a: a text, goes to 0203C5FC and 0203D840 */
/* text: result of a text function in most calls. x, y: 0204367C+a4 and 02043798+a4 hand over sums unextended. g: font id, goes on to 0204F2C8 / 0204F324;
   only constants in the ROM */
s32 sub_0203c984(void *text, s32 x, s32 y, u16 d, u16 e, u16 f, u16 g, u16 h);
s32 sub_0203cc88(void *text, s32 x, s32 y, u16 d, u16 e, u16 f, u16 g, u16 h);
/* x, y by value: the body stores r0 to r3 first; callers write the upper half alone (strh) and load the word */
void sub_0203d14c(s32 id, Split32 x, Split32 y);
void sub_0203d174(s32 id);
void sub_0203d1c0(s32 id);
s32 sub_0203d21c(s32 id); /* lost: id goes on to 02082478 */
void sub_0203d234(s32 id); /* lost, the same */
u16 *sub_0203d68c(s16 v, void *a, void *b, void *c); /* v: ROM narrow 22 of 22. Result: definition s32; that of 0203C5E8 or 0 */

/* Text. u16 * = address of a string of halfwords */
u16 *sub_0203d76c(s32 id); /* lost: id. Record + 8 = name; goes to the text parameter of 0203DB84 (ov06 02283DE0) */
u16 *sub_0203d800(s16 i); /* lost: result of 0203D714. ROM ldrsh 6, narrow 1 */
u16 *sub_0203d9a4(s32 v, s32 b, u16 *buf); /* result of 0203D86C */
void sub_0203dbbc(s16 a, s32 v);
u16 *sub_0203dc60(u32 i); /* definition s32: table + table[i] or 0; goes to the text parameter of 0203DB84 */
u16 *sub_0203de28(u32 i); /* the same */
u16 *sub_0203decc(u16 i); /* lost: result of 0203D714. ROM narrow 15 of 15 */
u16 *sub_0203dee4(u16 i); /* lost, the same. ROM narrow 2 of 2 */

/* The other three parameters of the definition are not set by any caller. Result: definition s32; the body ends in and #0xff,
   ov06 02294318 hands it unextended to 0203EBC4 */
u8 sub_0203e578(s32 a);
void sub_0203e7d4(u8 id);
s16 sub_0203e924(u8 i); /* ROM narrow 1, ldrb 8 */
void sub_0203ebf8(s32 i, s32 n, s16 v); /* i: 19 calls hand over a call result, 23 ldrb. v: ROM narrow 27 */
void sub_0203ec14(s32 i, u16 v);
void sub_02049bc8(u8 v);
u16 *sub_0204d85c(s32 i);
void sub_0204d87c(void *mon); /* definition s32: it stores the word; ov07 0229420C hands over its mon record */
s32 sub_0204e354(void);
void sub_0204e880(void *a, void *b);
void sub_0204e8b8(char *const *files, s8 id, s32 a, s8 slot); /* the same with 0204EB04 (sub screen) */
s8 sub_0204ece4(s32 a, s32 b, s32 c);
s8 sub_0204ed50(s32 a, s32 b, s32 c);
void sub_0204ffe4(s32 a, s32 b, Rect16 rect, s32 c, s32 d);
void sub_020502c4(u8 a, s32 b);
void sub_02050a04(void *out, u16 i, u16 w); /* out: four halfwords */
void sub_02051274(void);
/* text: definition s32; it goes on to 02052E3C and there to 0203C5E8 (020518C0 hands it to 020517E8) */
void sub_020517e8(u8 a, s32 b, s32 c, s32 d, s32 e, u16 *text, s32 g, s32 h, u8 i, u16 j, u16 k);
void sub_020518c0(u8 a, s32 b, s32 c, s32 d, s32 e, u16 *text, s32 g, s32 h, u8 i, u16 j, u16 k);
void sub_0205294c(void);
void sub_02052964(void);
void sub_0205297c(void);
void sub_02052994(void);
void sub_020529dc(void);
void sub_020529f4(void);
u16 sub_02052e08(void *text, u16 *str); /* text goes on to 02052A0C, str (definition s32) to 0203C5E8 */
u16 sub_02052e94(void *text, u16 *str); /* both go on to 02052A0C */
void sub_02052ec8(void *o);
void sub_02052f98(void *o);
void sub_0205335c(void *o);
void sub_020533b4(void *o, s32 a, s32 b, u8 id);
void sub_0205353c(void *o);
void sub_02054fa4(void);
s32 sub_0205f0fc(s32 key);
void *sub_0205f204(s32 id, s32 slot); /* the third parameter of the definition is overwritten before use, as in 0205F190 */
void *sub_0205f300(u16 id, s16 n); /* id: definition u32, ROM ldrh 3; n: definition s32, ROM narrow 2 */
void *sub_0205f498(u16 id); /* lost: id goes on to 0205F2CC. Entry of 8 bytes or 0. ROM narrow 1, ldrh 2 */
s16 sub_0205f5a0(void);
s16 sub_0205f5e8(void);
s16 sub_0205f638(void);
s16 sub_0205f6e0(void *out, void *t);
s16 sub_0205f748(void *out, void *t);
u16 sub_0205f804(s32 id, u8 slot); /* lost: both go on to 0205F190. slot: ov07 02296C6C+70 extends an ldrsh to u8, else constants */
s32 sub_0205f820(s32 a, s32 b, s32 c);
u32 sub_0205f8fc(s32 id, s32 key);
void sub_0205ffd0(s32 i, s16 b, u8 c); /* b: definition s32; ROM narrow 1, the other call computed */
void sub_02060494(s32 v);
void sub_0206143c(u16 a, s32 x, s32 y, u16 d, u32 i); /* x, y: ROM wide */
void sub_02061ca8(u32 i); /* compared unsigned with 0x30; one caller extends to u16 */
void sub_0206622c(s32 i); /* lost: goes on to 02062338 */
void sub_02066c34(s32 i); /* definition u16, but 020D1254 hands on an ldr word unextended, as to its partner 02066C44; ldrh 6; the cut in
                             020412D8 stands in front of 02066C44 in 020412F0 too, so it is that caller's own */
void sub_020672a4(s32 id, void *o, s32 bg, s32 tile, u16 palette, u16 flags);
void sub_020673dc(u16 id, void *o, s32 bg, s32 tile, u16 palette, u16 flags); /* id: ROM narrow 6 of 6 */
void sub_02067514(u8 a, u32 f);
void sub_02067588(void *o, s32 b, s16 c, s16 d, u16 e); /* o: address in all 31 calls; b: definition s16, ROM wide 28 */
void sub_020686c8(s8 a, s8 b); /* both go on unextended to the s8 of 0204E89C */
void sub_02068770(void);
void sub_020688c0(s16 i, void *src);
s32 sub_02068cd8(void);
void sub_02068ce0(s16 i);
void sub_02068e00(s16 i);
void sub_02068ecc(s16 i, void *b); /* definition u32: it stores the word; arm9 02078D18 hands over object + 0x18, ov06 a record */
s32 sub_02069dc0(s32 i); /* not read by the function, but all 16 callers set it to a constant */
void sub_0206b654(s16 i, void *src);
void sub_0206bbcc(s16 i);
void sub_0206bcb0(s16 i);
void sub_0206bd38(s16 i, u16 v);
void sub_0206c64c(s16 i, void *src);
void sub_0206d084(s16 i);
void sub_0206d0dc(s16 i);
void sub_0206d180(s16 i);
void sub_0206d2d8(s16 i, void *o);
void sub_0206d49c(s16 i, void *o); /* definition s32; o goes on to 0206D2D8, which reads through it */
void sub_0206de4c(s16 i, void *src);
void sub_0206df24(s16 i);
void sub_0206dfdc(s16 i); /* empty function; all 4 callers set r0 to a constant */
void sub_0206dfe0(s16 i, u16 v, s32 w); /* w is not read, but all 21 callers set it (word loads, constants) */
void sub_0206e1fc(s16 i, void *src);
void sub_0206e484(s16 i);
void sub_0206e4c0(s16 i);
void sub_0206e500(s16 i, void *src);
void sub_0206e700(s16 i, void *src);
s32 sub_0206ea90(u16 v); /* definition u32; every caller ldrh, 0205FA10 loads the same field ldrsh for an s16 parameter */
void sub_0206ead4(s16 i);
void sub_0206eb8c(s16 i);
void sub_0206ebf4(s16 i, u16 v);
void sub_0206f0dc(s16 i, void *src);
void sub_0206f5c8(s16 i);
void sub_0206f5f4(s16 i);
void sub_0206f680(s16 i, void *mon); /* definition s32: it stores the word; its only user (ov07 02296C3C) hands over the record that goes to 0204D87C */
void sub_020700d8(s16 i, void *src);
void sub_0207045c(s16 i);
void sub_020704e8(s16 i);
void sub_02070548(s16 i, u16 v);
void sub_02070a90(s16 i, void *src);
void sub_0207100c(s16 i);
void sub_02071050(s16 i);
void sub_020710d0(s16 i, s32 kind, s32 c);
s16 *sub_020711bc(s16 i); /* the list of a record (+0x340, filled by 0205F7A4) or 0. i: smlabb */
void sub_02071724(s16 i, void *src);
void sub_02071910(s16 i);
void sub_0207199c(s16 i);
void sub_020719dc(s16 i, u16 v);
void sub_02071ca4(s16 i, void *src);
void sub_02072030(s16 i);
void sub_02072070(s16 i);
void sub_020720dc(s16 i, s32 kind, s16 v);
s16 *sub_02072158(s16 i); /* the same, +0x468 */
void sub_02072428(s16 i, void *src);
void sub_02072808(s16 i);
void sub_020728c0(s16 i);
void sub_02072910(s16 i, void *src);
/* h, and a of the next: definition s32; a text (result of 0203D528), stored at 0217EB74 + 0x18, from there to 02051724 */
void sub_02072f30(u8 id, u16 x, s16 y, s32 w, s16 e, u16 f, u16 g, u16 *h, s32 k);
void sub_02073160(u16 *a, s32 b);
void sub_0207332c(void);
void sub_02073c64(s16 x, s16 y, u16 z); /* x, y: the body adds offsets that can be negative (table 02119200, ldrsh) and uses the sums as words; callers only constants */
void sub_02073e78(s32 a, s32 b);
void sub_02073f5c(s32 a, u16 b); /* b goes on unextended to the u16 of ov02 022292F8 */
u16 sub_02073fc0(s32 i);
void sub_02074040(void);
/* definition s32; i: ROM narrow 2 of 2; x, y: the body hands them on unextended to the s16 a, b of ov02 02229304 */
void sub_02074120(u16 i, s16 x, s16 y);
void sub_020741e0(s16 x, s16 y); /* as 02073C64 */
void sub_020742d0(void *out, u32 mask, s32 kind);
void sub_02077854(s32 id); /* lost: goes on to 020778DC */
void sub_02077880(s32 id); /* lost, the same */
void sub_02077b48(s32 a, s32 b); /* lost: jump to 02077940 */
void sub_02077b54(s32 a, s32 b); /* lost: jump to 02077A44 */
u8 sub_02078638(void);
void sub_0207c1e8(s32 i, u16 v);
s32 sub_0207d400(s32 i); /* K3: ov06 02293D34 */
void sub_0207ed64(void *a, void *b, void *c, void *d); /* as 0207EDAC: a, b words; c, d halfwords */
/* x: goes on unextended to the s16 x of 02052474. flags: stored as the first word of the text block (0207EF4C stores 1 there) */
void sub_0207f064(s16 x, s16 y, void *text, s32 flag, u16 color, u32 flags, s16 width);
/* i: ov06 02290158 has the ROM's order of its two loads (+58, +5c) only with u16; s16 and s32 are 2 words off. (It hands over an s8 field;
   the compiler does not extend that for a u16) */
void sub_0207f1d0(void *o, s32 k, u16 i, u16 p, s16 a, s16 b, s16 c, s16 d, s16 e, s16 f, s16 g, s16 h); /* p: ROM narrow 1, ldrh 1 */
void sub_0207f5d4(void *o, s32 i, s32 p, s32 q, s16 a, s16 b, s16 c, s16 d, s16 e, s16 f, s16 g);
void sub_0207f84c(void *o, s32 i, s32 p, s32 q, s16 a, s16 b, s16 c, s16 d, s16 e, s16 f, s16 g, s16 h);
void sub_02080718(void); /* makes the heaps; called by 02080548 */
s32 sub_020807e4(void);
void sub_02080818(void); /* clears the key states; called by 02080548 */

void sub_020cbd84(u16 v);
void sub_020cbdb0(void);
s32 sub_020cbdc8(void);
s32 sub_020cc8e4(s32 on);
s32 sub_020cc924(s32 a, s32 b);
s16 sub_020cce24(s32 i); /* definition s32; ldrsh, 020EDF48 hands it unextended to an s16 */
s32 sub_020cce9c(void *mon);
s32 sub_020ccf04(void *a, void *b); /* two strings of halfwords, end 0xffff */
s16 sub_020ccfbc(s32 i);
s16 sub_020ccfd4(s32 i);
s16 sub_020ccfec(s32 i);
s32 sub_020cd004(s32 a, s32 b, s16 *out);
s16 sub_020cd044(s32 i);
s32 sub_020cd05c(s32 a, s32 b, s16 *out);
s32 sub_020cd09c(s32 i, void *out); /* out: halfwords */
s32 sub_020cd0cc(s32 i, s32 j);
void *sub_020cd0e8(s32 i); /* row of 8 bytes */
/* p of the next group: record of 0x7c.. bytes, first word = number or 0 */
s32 sub_020cd468(void *p);
s32 sub_020cd4cc(void *p);
void sub_020cd4e4(void *p, s32 v);
s32 sub_020cd50c(void *p);
s32 sub_020cd524(void *p);
void sub_020cd560(void *p, s32 v);
s32 sub_020cd588(void *p);
s32 sub_020cd5a0(void *p);
s32 sub_020cd5dc(void *p); /* K3: ov06 022877F8 */
s32 sub_020cd5f4(void *p); /* K3: ov06 02287734 */
s32 sub_020cd894(void *p, s32 key);
s32 sub_020cd978(s32 key);
void *sub_020cda0c(s32 key); /* record or 0 */
s32 sub_020cda6c(void *p);
s32 sub_020cda84(void *p, void *tbl); /* tbl: definition s32; goes on to 020CDDD4 */
s32 sub_020cdad8(void *p); /* K3: ov06 022878A8 */
void *sub_020cdc34(void *tbl, s32 key);
void *sub_020cdda0(void *tbl, s32 key);
s32 sub_020cddd4(void *tbl, s32 key); /* tbl goes on to 020CDDA0 */
s32 sub_020cde08(void *tbl, s32 key); /* the same */
s32 sub_020cdea4(s32 key);
s32 sub_020ce180(void *p, void *a, void *b, void *out); /* out: words */
s32 sub_020ce3c0(void *p, void *tbl, void *out); /* tbl: definition s32; goes on to 020CDDA0. out: words */
s32 sub_020ce564(s32 i); /* lost: goes on to 020CD158 */
s32 sub_020ce934(s32 i);
s32 sub_020ce964(s32 i);
s32 sub_020ce994(s32 i); /* ov06 022908C4 hands over its s32 unextended; the cut in ov13 022A8C44 is that caller's own */
s32 sub_020ce9c4(s32 i);
void *sub_020ce9f4(s32 i);
void *sub_020cea24(s32 i);
void *sub_020cea84(s32 i);
s32 sub_020ceab4(s32 i, s16 *out);
void *sub_020ceb00(s32 i);
s32 sub_020ceb30(s32 i);
s32 sub_020ceb60(s32 i);
void *sub_020ceb90(s32 i);
void *sub_020cebc0(s32 i);
void *sub_020cebf0(s32 i);
s32 sub_020cec20(s32 v);
s32 sub_020cec44(s32 i); /* lost: goes on to 020CEA24 */
s32 sub_020cece0(s32 i); /* lost: goes on to 020CEBC0 */
/* The next five change values of a creature; the last two of the first four get the old and the new value (0 = not wanted) */
void sub_020ced7c(void *mon, s32 mode, s32 v, s32 *before, s32 *after);
void sub_020cee50(void *mon, s32 v, s32 max, s32 *before, s32 *after);
void sub_020cef34(s32 which, void *mon, s32 v, s32 max, s32 *before, s32 *after);
void sub_020cf160(s32 which, void *mon, s32 v, s32 max, s32 *before, s32 *after);
void sub_020cf284(s32 which, void *mon, s32 v);
s32 sub_020cf668(s32 i, void *v); /* definition s32: it stores the word; all 7 callers hand over an address */
s32 sub_020cf7c0(s32 i, s32 v);
s32 sub_020cf88c(s32 i, s32 b, s32 c);
s32 sub_020cf91c(s32 i, s32 b);
s32 sub_020cf9a8(s32 i, s32 j, u32 mask);

/* 020D0F38 to 020D13F8: first parameter = main or sub screen (which of two functions is called) */
s32 sub_020d0f38(s32 sub, u16 b, s32 x, s32 y, u16 e, u16 f); /* lost: result. x, y: ROM wide 3 */
void sub_020d0f7c(s32 sub, s32 i);
void sub_020d0f9c(s32 sub, s32 i, s16 c, s16 d); /* definition s32; ROM narrow 2 and 1, ldrsh 2 and 2 */
void sub_020d0fe8(s32 sub, s32 i, u16 v); /* v goes on unextended to a u16 */
void sub_020d1030(s32 sub, s32 i, u16 v); /* the same */
void *sub_020d1054(s32 sub, s32 i); /* lost: result */
void sub_020d1074(s32 sub, s32 i, u16 x, u16 y); /* definition s32; ROM (ov06 0228E108): x narrow u16 2, y a signed field loaded with ldrh 2, else constants */
void sub_020d10a0(s32 sub, s32 i, u16 v);
void sub_020d10c4(s32 sub, s32 i, u16 v);
s32 sub_020d1108(s32 sub, u16 b, s16 x, s16 y, u16 e); /* lost: result */
void sub_020d113c(s32 sub, s32 i);
void sub_020d115c(s32 sub, s32 i, s32 v);
void *sub_020d1180(s32 sub, s32 i); /* lost: result, 10 of 10 callers use it */
void sub_020d11a0(s32 sub, s32 i, u16 v);
void sub_020d11e8(s32 sub, s32 b, s32 c, s32 d);
void sub_020d1214(s32 sub, s32 i);
void sub_020d1234(s32 sub, s32 i);
s32 sub_020d1294(s32 sub); /* lost: result, 2 of 2 callers use it */
void sub_020d12b0(s32 sub);
void sub_020d12cc(s32 sub, s16 *x, s16 *y, void *a, void *b); /* a, b go on to 0207ED64 / 0207EDAC, which write a halfword each or take 0 */
void sub_020d131c(s32 sub, s16 x, s16 y, s32 v); /* definition s32; x, y go on unextended to s16 parameters (02203818, 022039EC) */
Rect16 sub_020d1348(s32 sub, s32 i); /* by value: hidden pointer in r0 */
/* object of 0207F158. d: definition s32; the body hands it on unextended to the u16 c of 0207F158 (d3) */
void sub_020d13f8(s32 sub, void *o, s32 c, u16 d, u16 e);

void sub_020d28ec(s32 a, s32 b, s32 c, s32 d);
void sub_020d2a70(u32 flags, s32 i);
/* text with a box by value (Box8) */
s32 sub_020d2b48(void *text, s32 n, s32 x, Box8 box, s32 v);
s32 sub_020d2be8(u8 screen, void *text, s32 n, s32 x, Box8 box, s32 v);
s32 sub_020d2c94(void *text, s32 x, Box8 box, s32 v);
s32 sub_020d2ce8(u8 screen, void *text, s32 x, Box8 box, s32 v, s32 w);
s32 sub_020d2d58(void *tbl, s32 key); /* lost: both go on to 020D2D78, which reads through tbl */
u8 sub_020d2db4(s32 i); /* K3: ov06 02289014 */
s32 sub_020d2dd8(void *o, s32 *out);
/* FriendRoster: number of friends = result of 0209FC90 (library, s32), a jump without an extension. ROM: three callers compare
   the full word, ov07 022935C8 extends it to its own s16 */
s32 sub_020dca74(void *roster);

#endif
