#ifndef SHARED_OVERLAYS_H
#define SHARED_OVERLAYS_H
/* Functions of overlays 0, 1 and 6 that ov11, ov12, ov15, ov16 and ov17 call. Types from the matched
   definitions. Pointer parameters that the definition spells s32 are marked. */
#include "types.h"

/* overlay 1 */
void sub_021fc2a8(void);
void sub_021fc63c(s32 a, s32 b);
/* a, d: ov17 022A6520+70 extends both to u16, ov02 022295D0+d4, 0223B2EC+4c0 and 0223DDC4+1604 extend d. x, y: ROM wide 14, 13
   of 23. */
void sub_021fc7d0(u16 a, s32 x, s32 y, u16 d, u32 slot, s32 e, u8 f, u8 g, s32 h);
/* x, y: definition s16; ROM wide 4 of 5 */
void func_021FCD24(u16 a, s32 x, s32 y, s16 d, u32 slot, u16 e, u8 f, u8 g, u32 h, u16 i, u8 j, u8 k);
void sub_021fd070(s32 flag);
void sub_021fd194(void);
void sub_021fd258(u32 idx, s32 b);
void func_021FD8BC(u32 idx, u32 bits, s32 sel);
void sub_021fd8f4(u32 idx, u32 bits, s32 sel);
void *func_021FD930(u32 idx, s32 sel); /* definition: u8 *; the caller reads halfwords from it */
/* b: ov11 022A8F50 and others hand over -1 (mvn), not 0xffff, so not u16 */
void func_021FD994(u32 idx, u16 a, s16 b, s32 sel);
void sub_021fdaa0(u32 idx, s32 b, s32 c);
void sub_021fec18(u32 idx, u16 b, s32 sel);
s32 func_021FED14(u32 idx, s32 b);

/* overlay 0 */
void func_02200C94(void);
void func_022036C8(void);

/* overlay 6 */
void sub_02285088(void *mon, u8 b, s16 c);
void func_ov06_022850FC(void *mon, u8 b, s16 c);
void sub_02285174(s32 a, u8 b, s16 c);
void sub_02286030(void *mon); /* DigimonData or 0, stored; arm9 020E99D4 hands over the pointer of its list entry, like the definition */
void sub_02286090(void);
void func_ov06_02286138(void);
void sub_02292de8(void *a); /* definition s32, stored; 02292E84 hands it to 020CD894, which reads through it */
s32 sub_02292e38(void);
void sub_0229623c(void);
s32 sub_02296294(void);

#endif
