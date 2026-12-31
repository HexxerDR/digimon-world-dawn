#ifndef SHARED_OV14_H
#define SHARED_OV14_H
/* Overlay 14, and the functions of overlay 6 that overlay 14 calls (stage A). Name = name of the
   definition in src. Same words as in arm9_game_b.h. */
#include "types.h"

/* overlay 6 (the rest: ov06.h) */
void func_ov06_022861D4(s32 a, u8 b, u8 c, s16 d, s32 e);
void func_ov06_022867B8(void);
/* c: definition s32, stored; a text or 0: only use is the text parameter of 0203DB84 (0228A43C, 0228A8B0). 020E2988 hands over
   the word that 02035970 passes on to 020342E4 as a text, all others 0 */
void func_ov06_0228A2D4(s32 a, s32 b, u16 *c);
s32 func_ov06_0228A384(void);
s32 func_ov06_0228A3A0(s32 a, s32 b); /* reads r0 only, but all 7 callers set r1 (six 0, ov06 022962E8 its flag) */
void func_ov06_0228A3CC(s32 a, void *b, void *c, void *d); /* definition s32 x4; ov14 hands over three addresses, it only stores them */
void func_ov06_02290058(void *a, s32 b, s32 c, s32 d); /* a: definition s32, stored; 022902CC hands it to 020CD308, 020CDA84 and others that read through it */
void func_ov06_022900EC(void);
s32 func_ov06_0229010C(void);
void func_ov06_02290138(s32 a);

/* overlay 14 */
/* digimon: DigimonData[0x28], a copy of the records of the save data; 0 = those themselves. arm9 020E8CD4 hands over its block of
   0x37a0 bytes (0x28 records), which 020CE5BC filled from the save data; for 0 the function takes 02135A50, the first record */
void func_ov14_022A4CA0(void *digimon);
s32 func_ov14_022A4D28(void);
void func_ov14_022A4F78(void); /* task */
void func_ov14_022A527C(void);
s32 func_ov14_022A52D4(void);
void func_ov14_022A5370(void); /* task */
void func_ov14_022A560C(u8 a, u8 b);
void func_ov14_022A56A0(void);
s32 func_ov14_022A56C0(void);
/* No parameter: the body reads none and its only caller 022A5370+12c sets none. The call in arm9 0204608C+48 is for overlay 15's
   function at the same address (overlays_j.h) */
s32 func_ov14_022A56DC(void);
void func_ov14_022A56EC(s32 mode);
s32 func_ov14_022A57A4(void);
void func_ov14_022A5BA0(void); /* task */
void func_ov14_022A67EC(void);
s32 func_ov14_022A6844(void);
void func_ov14_022A68AC(void); /* task */
void func_ov14_022A6B1C(s32 a, s32 b);
void func_ov14_022A6BB4(void);
s32 func_ov14_022A6BD4(void);
s32 func_ov14_022A6BF0(void);
void func_ov14_022A6C08(s32 mode);
s32 func_ov14_022A6C70(void);
void func_ov14_022A6E9C(void); /* task */

#endif
