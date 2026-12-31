#ifndef SHARED_ARM9_GAME_J_H
#define SHARED_ARM9_GAME_J_H
/* Functions of the arm9 module that the script commands (arm9_0203e12c, queue O10 of merge wave 4) call across files and
   arm9_game.h, _b to _i do not declare, in address order. Types from the installed definitions;
   where the ROM shows something else it is noted. The commands hand over script values: 02049800 returns s16 (02041B58 and
   43 others hand its result to an s16 parameter unextended, and 02064800 gets it so from 0204048C, but extended from 02040764). */
#include "types.h"

struct DigimonData;
struct MapChar;
struct BgLoad;

void sub_0202eb48(void);
s32 sub_02030b1c(s32 a);
void sub_02033268(void);
s32 sub_02033948(void); /* SaveData.money; its only caller 02046118 compares it signed (ble) */
u32 sub_02033c1c(s32 a);
void sub_02034038(void);
void sub_02039204(void);
s32 sub_02039210(void);

void sub_0203d324(void);
u16 *sub_0203d424(s32 i, u16 *dst);
u16 *sub_0203d748(s16 i); /* ROM narrow 1 of 1 (020438B4) */
u16 *sub_0203d75c(s16 i); /* the same */

void sub_02049a40(void);
void sub_02049a98(s32 a);
u32 sub_02049aa4(void);
u16 *sub_0204b12c(void *load); /* BgLoad of arm9_020497b0 */
u16 *sub_0204b158(void *load);
void sub_0204b66c(s32 a, s16 *x, s16 *y); /* the partner of 0204B694 */
void sub_0204c114(void);
void sub_0204d0a8(s32 a);
void sub_0204d11c(s32 a);

void sub_020505f8(u16 number, u16 b, u16 c, u16 mode, u16 id);
void sub_0205093c(void *out, u16 i, u16 mode); /* out: four halfwords */
s32 sub_02050c6c(void);
void sub_02050c88(u16 mode, u16 id);
void sub_02050ccc(u16 mode, u16 id);
void sub_020537dc(void); /* task */
void sub_02053abc(void); /* task */
void sub_020548cc(s32 a, s32 b, s32 c, s32 d, s32 e);
u8 sub_02054924(void);
void sub_0205871c(void); /* task */
u32 sub_020588e8(void);

u8 sub_0205ee2c(u32 id, s32 n);
void sub_020618f0(u32 i, u32 flags);
void sub_02061924(u32 i, u32 flags);
void sub_02061aa8(u32 i, u32 flags);
void sub_02062a64(void *character, u8 v); /* MapChar of arm9_0206018c */
void sub_02062b8c(void *character, s32 v);
void sub_02064304(s32 i);
void sub_0206431c(s32 i);
void sub_02064800(s32 i, u8 a, s16 b, s16 c, s8 d);
void sub_020648d8(s32 i, u8 a, s32 b, s32 c, s8 d);
void sub_02064960(s32 i, u8 a, s32 b, s32 c, s8 d);
u8 sub_0206501c(s32 i);
void sub_020650d0(u16 a, s16 b, u8 c);
void sub_02065130(u16 a, s16 b, u8 c);
u8 sub_0206550c(s32 i);
u8 sub_02065538(s32 i);
void sub_02065564(void);
void sub_020655c0(void);
/* These six: their only callers, the script commands 02040F00, 02040F78, 02041008 and 02041058, extend a to u8 and d to s8 and hand over
   the s16 of 02049800 as b and c; the values go into the s16 table 02173DC0 */
void sub_0206561c(u8 a, s16 b, s16 c, s8 d);
void sub_020656d0(u8 a, s16 b, s16 c, s8 d);
void sub_02065784(u8 a, s16 b, s16 c, s8 d);
void sub_02065840(u8 a, s16 b, s16 c, s8 d);
void sub_020658fc(u8 a, s16 b, s16 c, s8 d);
void sub_020659c0(u8 a, s16 b, s16 c, s8 d);
void sub_02065a84(void);
void sub_02065ad4(void);
/* a of 02065B24, B88, DF4, E58, FFC and 02066060: each has one caller, a script command: it hands over the s16 of 02049800 unextended,
   so not u16, and the value goes into the s16 table 02173DC0. 02065BEC and 02065C50 get it extended to u8 */
void sub_02065b24(s16 a);
void sub_02065b88(s16 a);
void sub_02065bec(u8 a);
void sub_02065c50(u8 a);
void sub_02065cb4(void);
void sub_02065d04(void);
void sub_02065d54(void);
void sub_02065da4(void);
void sub_02065df4(s16 a);
void sub_02065e58(s16 a);
void sub_02065ebc(void);
void sub_02065f0c(void);
void sub_02065f5c(void);
void sub_02065fac(void);
void sub_02065ffc(s16 a);
void sub_02066060(s16 a);
void sub_020660c4(s32 i);
void sub_020660e0(s32 i);
void sub_020660fc(s32 i, u16 v);
void sub_020667e4(s32 i, s32 v);
void sub_020669c4(s32 i, s32 v);
void sub_02066ba4(s32 i);
void sub_02066bdc(s32 i);
void sub_02066c14(s32 i);
void sub_02066c54(s32 i);
void sub_02066c64(s32 i);
void sub_02066c74(s32 i);
void sub_02066c84(s32 i);
void sub_02066c94(s32 i);
void sub_02066ca4(s32 i);
void sub_02066cd4(s32 i);
void sub_02066ce4(s32 i);
void sub_02066cf4(s32 i);
void sub_02066d14(s32 i);
void sub_02066d24(s32 i);
void sub_02066d34(s32 i);
void sub_02066d60(s32 i);
void sub_02066d8c(s32 i);
void sub_02066d9c(s32 i);
void sub_02066dac(s32 i);
void sub_02066dbc(s32 i);

void sub_0207728c(void *thread); /* lost parameter: its only caller 0203F480 sets r0 (mov r0, r5); the body does not read it */
u8 sub_020772f4(void);
u16 sub_02080acc(void);
u16 sub_02080adc(void);
u16 sub_02080afc(void);

void sub_020c9fc0(s32 a);
s32 sub_020ca004(void);
void sub_020cb6bc(s32 a, s16 *b, s16 *c, s16 *d, s16 *e);
void sub_020cb790(void); /* task */
void sub_020d1470(void);
s32 sub_020d14bc(void);
void sub_020d5bd8(void);
s32 sub_020d5c00(void);
void sub_020d9d24(u8 a);
void sub_020d9d34(void); /* task */
/* a: number of the thread that waits, stored as a byte. Not u8: the only callers 020469EC (+8) and 02046A14 (+34) load a halfword and do not
   extend it. u16 or u32 UNDECIDABLE, both give the same code */
void sub_020df9c0(u32 a);
void sub_020e0238(u32 a, s16 b); /* b: 02046A14 loads it with ldrsh and does not extend it */
u32 sub_020e05b8(s16 a, u16 b, u16 c); /* a: its only caller 02046708 hands over the s16 of 02049800 unextended; stored in the s16 pattern */
s32 sub_020e0a18(u32 a);
void sub_020e0a40(u32 a);
void sub_020e5b38(void);
s32 sub_020e5b50(void);
void sub_020e5cbc(void);
s32 sub_020e5d04(void);
void sub_020e6dcc(void);
s32 sub_020e6e14(void);
void sub_020e6e50(void);
s32 sub_020e6e68(void);
void sub_020e8b70(s32 a);
s32 sub_020e8bcc(void);

/* Pairs of start and "is it over", tables 0211DA8C and 0211DAA0 of arm9_0203e12c */
void sub_0205ec50(void);
u8 sub_0205ec5c(void);
void sub_0205ec78(void);
u8 sub_0205ec84(void);
void sub_0205eca0(void);
u8 sub_0205ecac(void);
void sub_0207d7b4(void);

#endif
