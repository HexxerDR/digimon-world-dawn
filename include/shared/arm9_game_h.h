#ifndef SHARED_ARM9_GAME_H_H
#define SHARED_ARM9_GAME_H_H
/* Game functions that cross a file border in merge wave 3, stage A (queues S14, S15, S16), and that no other shared header
   declares, in address order. Same rules and same words as arm9_game_e.h: "ROM narrow n" = n calls extend
   the value right before the call, "lost" = the matched definition is a forwarder that shows no parameter or no result.
   `void *` for objects; the note names the type (structs_h.h, structs.h, globals.h) */
#include "types.h"
#include "shared/structs.h"
#include "shared/structs_h.h"

/* ---- Files that are installed already: types of their definitions ---- */

/* o: Tween (six words from +0): moves a point; 0202BEE8: not 0 = at the end */
void sub_0202bdec(s16 t, s16 *p, void *o); /* t: 020E05FC+310 hands over an ldrsh, the body stores it in +2, which 0202BEE8 reads with ldrsh; 02044568 needs s16 for
   the order of its arguments */
s32 sub_0202bee8(void *o);
s32 sub_0202c044(u16 a, s16 x, s16 y); /* 020D13CC hands over its own parameters unextended: they have these types too */
void sub_0202e298(u32 screens, s32 level); /* level: 0 to 100 */
s32 sub_0202e700(u32 mask);
void sub_020304a0(void *mon); /* DigimonData */
s32 sub_02030528(s32 a);
void sub_020309a4(s32 i, s32 v);
s32 sub_020309b4(s32 id);
s32 sub_02030ab0(s32 a);
s32 sub_02030b2c(s32 id); /* 020D2E7C and others hand over the id of a DigimonData */
s32 sub_02030c34(void);
s32 sub_02033994(s16 a);
void sub_02033cac(void);
void sub_02033fb8(u32 time, u32 *hours, u32 *minutes, u32 *seconds);
s32 sub_020340e0(void);
void *sub_020342dc(void *mon); /* mon: DigimonData; result: its lineage */
void sub_02034348(void *lineage); /* K3: 020E3FEC leaves the result of 020342DC in r0 */
void sub_02034438(void);
/* a: 020E2988 loads it with ldrsh and does not extend it, 020347BC reads the stored halfword with ldrsh. text: 020E2988 hands over
   the result of 0203D720, 020347BC gives the stored word to 0203CC88 */
void sub_02034774(s16 a, u16 *text);
s32 sub_02034af8(void *mon, void *mon2); /* DigimonData, also in the next two */
s16 sub_02035818(void *mon, void *mon2);
s32 sub_02035970(s32 a, s32 b, void *mon, u16 *text, void *mon2, u16 *text2);
void sub_02035ed8(void *mon, u8 b, u8 c, u8 d, u8 e, u16 f);
s32 sub_02036c80(void);
void sub_020384f0(u8 a, u8 b, u8 c, u8 d, u16 e);
s32 sub_0203913c(void);
/* v: 64 bits in r0, r1 (friend code). Writes digits, returns the place behind them */
u16 *sub_0203d88c(unsigned long long v, s32 digits, u16 *text, u32 flags);
s32 sub_0203eba0(void); /* lost: result of 0203E908, 3 of 3 callers use it */
void sub_0204b464(void);
void sub_0204b694(s32 a, s16 *x, s16 *y);
s32 sub_0204bf88(void);
void sub_020503dc(u8 id, s8 slot); /* slot: ROM narrow 1 of 1, here and in the next */
void sub_0205041c(u8 id, s8 slot);
u8 sub_02053dac(void);
void sub_0205b53c(void *mon); /* DigimonData */
u8 sub_0205b9c0(void);
void sub_02080a80(void);
void sub_02080a9c(s32 v); /* K3: 020EE444 sets r0 at both calls */
/* No parameter: ROM 020EE53C calls it with the r0 of the call before; the body reads none. (The library list calls it
   EXT_TestTickCounter: a chance hit) */
void sub_02080b84(void);
void sub_0208112c(s32 v);

/* ---- 020CC8C4 to 020D1274: O8 and older slices ---- */

s32 sub_020ccc20(s32 screen, s32 a, s32 b, s32 c, s32 d); /* returns a number, -1 = none; 020CCCAC takes it */
void sub_020cccac(s32 screen, s32 id);
s32 sub_020cd630(void *farm, s32 id); /* farm: SaveFarm; id: of a DigimonData */
s32 sub_020cd834(s32 id, void *farms); /* farms: SaveFarm[4] */
s32 sub_020cdcc4(void);
s32 sub_020cdd2c(void);
/* 0 or a block of 0x37a0 bytes: gets a copy of SaveData.digimon (0x28 records) before the farms train them */
void sub_020ce5bc(void *digimon);
void sub_020d11c4(s32 screen, s32 i, u16 v); /* i: 020E63E4+138 hands over a loaded word unextended, so not u16; s32 as in the next two */
void sub_020d1254(s32 screen, s32 i);
void sub_020d1274(s32 screen, s32 i);

/* ---- S14 ---- */

u16 *sub_020d2e7c(void *mon); /* DigimonData. Result: text of 0203DEB4 or 020CD308, or 0 */
/* Message window (file 020D2EA8). 020D3A8C and 020D3AA4 set it up, 020D3AB4, 020D3AC4 and 020D3AD4 open it with text a, 020D3AE4
   and 020D3B28 ask for the answer (-1 = not yet), 020D3B34 closes it */
void sub_020d3a8c(u8 a, u8 b, u8 c);
void sub_020d3aa4(u8 a);
void sub_020d3ab4(u16 a, s32 b); /* a: definition s32; ROM narrow 2 (020E77BC) of 33, the others are constants */
void sub_020d3ac4(u16 a, s32 b); /* a: constants only; the body hands r0 on unextended to the u16 of 020D3A04 */
/* a: number of a text: 020D3A04 hands it on unextended to the u16 of 0203DEB4 and 0203DF14. 020D7334 (called by 020D63E4, no
   extension between) returns only such numbers: u16 too */
void sub_020d3ad4(u16 a, s32 b);
s32 sub_020d3ae4(s32 a);
s32 sub_020d3b28(void); /* lost: result of 020D3AE4's kind, 12 of 12 callers use it */
void sub_020d3b34(void);
unsigned long long sub_020d3b40(u16 *digits); /* 12 letters to a number */

/* List of friends (file 020D4994) */
void sub_020d49ec(void);
void sub_020d4a44(void);
s32 sub_020d4a64(void);
s32 sub_020d4a80(void);
u16 *sub_020d4a90(void); /* definition u8 *; a text: name + 2 in a list of 0x12 bytes each, or 0212EB58 (empty) */
s32 sub_020d4ac0(void);
void sub_020d4ad0(s32 a);

/* Two scenes of the same form: 020D5AA4 puts the addresses of these ten into its table */
void sub_020d61a4(s32 a, s32 b, s32 c);
s32 sub_020d621c(void);
void sub_020d6234(s32 a);
void sub_020d6298(void);
s32 sub_020d62b8(void);
void sub_020d76b4(s32 a, s32 b, s32 c);
s32 sub_020d774c(void);
void sub_020d7764(s32 a);
void sub_020d77c8(void);
s32 sub_020d77e8(void);

/* ---- S15: what the consoles send each other (file 020D9A2C). Further lines (020D9A2C, 020D9A54, 020D9A74 to 020D9AC4,
   020D9B24, 020D9C24) in arm9_args.h, arm9_game.h and arm9_game_c.h ---- */

void sub_020d9a40(void);
void sub_020d9ad8(void *profile); /* WirelessProfile, copied to 021F81A0 */
void sub_020d9b48(void); /* makes and frees the WirelessPair */
void sub_020d9be0(void);
void sub_020d9c34(void); /* makes and frees the WirelessParty */
void sub_020d9cd0(void);
void *sub_020d9d14(void); /* WirelessParty; definition s32 (a loaded word), all 7 callers read through it */

/* ---- O9: wireless ---- */

void sub_020dbefc(s32 v);
u32 sub_020dc004(void);
/* 020DC0A0 to 020DC3AC call the functions of the interface that 021FA820 points to; without one they return 0 */
s32 sub_020dc0a0(void); /* definition u32; 020D9050 compares the result signed (movge, movle) */
s32 sub_020dc0d4(s32 a);
void sub_020dc114(void *src, s32 size);
s32 sub_020dc194(void); /* number of entries. Definition u32; 020D7A74 and 020D8A0C compare the result signed (ble) */
u32 sub_020dc1c8(s32 i, void *out); /* out: 0x50 bytes, FriendName first; 020D7A74 also hands over 0 */
s32 sub_020dc204(void *text, s32 length); /* text: letters of a FriendName */
s32 sub_020dc28c(void *roster); /* FriendRoster */
u32 sub_020dc2cc(void);
void sub_020dc300(void *fn);
s32 sub_020dc334(const void *data, s32 size, s32 c); /* K3: 020D9A84 leaves all three in r0 to r2 */
u32 sub_020dc378(void);
void *sub_020dc3ac(void); /* lost: result of 020DD25C (address of the received data), 3 of 3 callers read through it */

/* FriendRoster (first parameter of all) */
s32 sub_020dc86c(void *roster, s32 force);
s32 sub_020dc8f0(void *roster);
s32 sub_020dc928(void *roster);
s32 sub_020dc960(void *roster);
s32 sub_020dc9b0(void *roster);
unsigned long long sub_020dc9f8(void *roster); /* lost: result of 02096D20 (library), all callers use r0 and r1 */
s32 sub_020dca24(void *roster, void *data); /* data: FriendData, written */
s32 sub_020dca88(void *roster, s32 i, void *name); /* name: FriendName, written; 0 = none */
s32 sub_020dcac8(void *roster, unsigned long long code); /* 0 or -1 to -5 */
s32 sub_020dcbb0(void *roster, FriendData data, void *name); /* name: FriendName, read. Returns the place or -1 to -3 */
s32 sub_020dcd58(void *roster, unsigned long long code, void *name);
void sub_020dcde4(void *roster, s32 i);
s32 sub_020dce94(void *roster, s32 i);
void sub_020dcf18(void *roster);

void sub_020df874(u16 *src, u16 *dst, u32 n); /* letters of the game to those of a FriendName */
u16 *sub_020df8c8(u16 *src, u16 *dst, u32 n); /* and back; returns the place behind the last one */

/* ---- S15 ---- */

void sub_020e0e30(s32 a);
s32 sub_020e0e80(void);
void sub_020e2814(void);
s32 sub_020e28a4(void);

/* ---- S16 ---- */

/* out: the chosen record is stored there (020E4810); farm: SaveFarm; digimon: DigimonData[0x28]; items: SaveItem[50] */
void sub_020e4558(s32 a, DigimonData **out, void *farm, void *digimon, void *items);
u32 sub_020e4620(void);
void sub_020e5fb8(void);
void sub_020e6044(void);
s32 sub_020e6064(void);
s32 sub_020e6080(void);
void sub_020e7090(s32 a, s32 b);
void sub_020e7100(void);
s32 sub_020e7120(void);
void sub_020e713c(s32 a);
void sub_020e71e0(void);
void sub_020e723c(s32 a);
void sub_020e72e0(void);
void sub_020e731c(s32 a, s32 b);
void sub_020e73b0(void);
void sub_020e7518(void *o); /* task object of file 020E7614 */
void sub_020e75a8(void *o); /* the same */
void sub_020e7614(void);
s32 sub_020e76a4(void);
/* state by value (r3 and stack), then three words: 020E8FEC and 020EB8D8. The matched definition had one struct of 0x20 bytes:
   the same registers and places */
void sub_020e905c(void *digimon, void *farms, void *items, DigimonListState state, s32 b, s32 c, u32 flags);
void sub_020eb360(void *digimon, void *farms, void *items, s32 d);
s32 sub_020eb3ec(void);
void sub_020edb6c(void *mon); /* DigimonData */
void sub_020edc08(void);
s32 sub_020edc28(void);
s32 sub_020edc44(void);
void sub_020edc5c(s32 mode);

#endif
