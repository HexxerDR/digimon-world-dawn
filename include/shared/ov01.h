#ifndef SHARED_OV01_H
#define SHARED_OV01_H
/* Overlay 1: functions and variables that another file of the overlay, arm9 or another overlay uses (,
   stage A). Name = name of the definition in src. The functions of overlay 1 that overlays.h declares keep that name.
   Same words as in arm9_game_b.h. */
#include "types.h"

void func_ov01_021FA900(void);
void func_ov01_021FABA0(void);
void func_ov01_021FABDC(void);
void func_ov01_021FAC14(void);
void func_ov01_021FAC30(void);
/* ROM: the only caller (021FF1D0 +cc, +10c) loads all three with ldrh. ov07 022920EC calls overlay 0's 021FAC98 */
void func_ov01_021FAC48(u16 a, u16 b, u16 c);
void func_ov01_021FAC98(u16 a, u16 b, u16 c);
/* idx: the only caller 021FF1D0 (+134, +15c) loads it with ldrh, as it does for the two above */
void func_ov01_021FACE8(u16 idx);
void func_ov01_021FAD2C(u16 idx);
/* c, d: definition u16; ROM narrow s16 1 of 1 */
void func_ov01_021FB6F8(u16 a, s32 b, s16 c, s16 d, u16 e, u32 f);
void func_ov01_021FB938(u16 a, s32 b, s16 c, s16 d, u16 e, u32 f);
u8 func_ov01_021FC204(s32 idx);
u8 func_ov01_021FC238(s32 idx);
void func_ov01_021FC26C(s16 a, s16 b); /* ROM: every computed value is extended before the call (ov02 0222FBAC, 0223DDC4) */
void func_ov01_021FC280(void);
void func_ov01_021FC294(void);

void func_ov01_021FE848(u16 a, s16 *b, s16 *c); /* a: definition u32; ROM narrow 7 of 7 */
void func_ov01_021FE990(u16 a, s16 *b, s16 *c); /* a of these two: ov02 0222FBAC, 0223B980 and 0223DDC4 extend to u16 */
s32 func_ov01_021FEAD8(u16 a, s16 *b, s16 *c);
void func_ov01_021FECB8(u16 a, s32 b); /* a: definition u32; goes on unextended as the u16 of 021FEC18; else only constants */

void func_ov01_021FEFCC(void);
void func_ov01_021FF07C(u16 a);
u8 func_ov01_021FFA6C(void);
void func_ov01_021FFBB4(void);
void func_ov01_021FFC28(void);
void func_ov01_021FFC60(void);

/* Owner ov01_021fa900. Offset of the windows: three variables, not one struct: ov01_021fefcc (021FFC78, 021FFD5C, 021FFF2C)
   has one literal for each address. The owner file reaches them, and its two tasks 02207548 and 0220754C, through the
   literal 02207540 */
extern u8 DAT_02207540;  /* 1 = the offset is not added */
extern s16 DAT_02207542; /* y */
extern s16 DAT_02207544; /* x */

#endif
