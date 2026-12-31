#ifndef SHARED_OV00_H
#define SHARED_OV00_H
/* Overlay 0: functions that another file of the overlay, arm9 or another overlay uses (stage A).
   Name = name of the definition in src. 02200C94 and 022036C8 stand in overlays.h (their definitions take that name).
   Not in the header: functions that only their own file uses. Same words as in arm9_game_b.h. */
#include "types.h"

struct Quest;

s32 func_ov00_021FA900(void);
/* Record of a quest (0x44 bytes, table 0220798C in .rodata) or 0; the fields stand in ov00_021fa900. Without const: the ROM
   shows it in 021FAA08 (allowed). i: one call extends to s16, 13 hand over an s32 result = wide */
struct Quest *func_ov00_021FA95C(s32 i);
struct Quest *func_ov00_021FA988(void); /* definition s32: result of 021FA95C or 0 */
void func_ov00_021FA9A8(s32 a, s32 b);
void func_ov00_021FABAC(void);
s32 func_ov00_021FAC14(void);
void func_ov00_021FAC64(s16 x);
s32 func_ov00_021FAC88(void);
s32 func_ov00_021FAC98(void);
s32 func_ov00_021FACDC(void);
void func_ov00_021FAD84(void); /* task */
void func_ov00_021FD018(void); /* task */
void func_ov00_021FDEFC(s16 x);
void func_ov00_021FDF48(void); /* task */
s32 func_ov00_021FE644(void);

void func_ov00_021FE6C8(void);
void func_ov00_021FE6DC(void);
void func_ov00_021FE724(void); /* task */

void func_ov00_021FEC4C(void);
void func_ov00_021FEC98(void);
void func_ov00_021FEDC8(void);
void func_ov00_021FEE14(void);
void func_ov00_021FEE60(void);
void func_ov00_021FEE9C(void);
/* id of the next five: definition s32; ROM narrow 1 each, no other */
void func_ov00_021FEED8(u16 id, s32 b);
void func_ov00_021FEF0C(u16 id);
void func_ov00_021FEF7C(u16 id);
s32 func_ov00_021FEFEC(u16 id, s32 x, s32 y, s32 d);
s32 func_ov00_021FF2B8(u16 id, s32 x, s32 y, s32 d);
void func_ov00_021FF580(void);
void func_ov00_021FF5A0(void);
void *func_ov00_021FFDCC(u32 i); /* a map sprite of 0x58 bytes or 0. K3: 022041A8 (r0 = result of the call before) */
void *func_ov00_021FFDE8(u32 i); /* K3: 022043FC */
void func_ov00_021FFEF0(void); /* task */
void func_ov00_02200138(void); /* task */

void func_ov00_02200724(void);
void func_ov00_0220073C(void);
void func_ov00_02200754(void);
void func_ov00_022007AC(void);
void func_ov00_02200808(u16 id, s16 x, s16 y); /* id: definition s32; ROM narrow 2. x, y: stored in s16 fields uncut */
void func_ov00_022009DC(u16 id, s16 x, s16 y); /* the same; 022036F4 hands over two s16 fields (ldrsh) unextended */
void func_ov00_02200C64(void);
void func_ov00_02202AD0(void); /* task */
void func_ov00_02202F40(void); /* task */
void func_ov00_022033B0(void);
void func_ov00_022034D0(void);
void func_ov00_022035F0(void);
void func_ov00_02203628(void);
void func_ov00_02203660(void);
void func_ov00_02203688(void);
void func_ov00_022036B0(s32 v); /* K3: r0 goes on to 0203E58C, which reads it; both callers set it */
void func_ov00_022036F4(void);
void func_ov00_02203778(void *a); /* goes on to 0203E5C8, which writes through it */
void func_ov00_022037A4(void);
void func_ov00_022037B8(u16 v); /* definition s32; ROM narrow 1 of 1 */
void func_ov00_022037C8(u16 v);
void func_ov00_022037D8(s32 v);
s16 func_ov00_022037E8(void);
void func_ov00_022037F8(s32 v);
u16 func_ov00_02203808(void);
void func_ov00_02203818(s16 x, s16 y, s32 sp);
void func_ov00_022039EC(s16 x, s16 y, s32 sp);
void func_ov00_02203BC0(s16 x, s16 y, s32 sp);
void func_ov00_02203CF0(s16 x, s16 y, s32 sp);
/* No C in src; types read from the ROM: no register is read before it is written, the last two leave 0 or 1 in r0 */
void func_ov00_02203E20(void);
void func_ov00_02203E60(void);
s32 func_ov00_02203EA0(void);
s32 func_ov00_02203EC4(void);

void func_ov00_02203EE8(u16 i, u16 v); /* i: definition s32; ROM narrow 1 of 1 */
void func_ov00_02203F28(s32 i);
void func_ov00_02203FB0(s32 i);
void func_ov00_02204038(void);
void func_ov00_022040F0(void);
/* character: record of a map character of arm9_0206018c (the only callers in the ROM: 02062C6C, 02063268) */
void func_ov00_022041A8(void *character);
void func_ov00_022043FC(void *character);
extern u8 D_02217345; /* owner ov00_02203ee8; arm9 02063AC0 reads it (ldrb) by its own address */
/* b, c: definition u16, stored with strh; the only callers 0203F628 and 0203F6A8 hand over an s16 (02049800) unextended */
void func_ov00_022046CC(u16 idx, s16 a, s16 b, s16 c, s16 d, u16 e);
void func_ov00_02204760(u16 idx, s16 a, s16 b, s16 c, s16 d, u16 e);
void func_ov00_022047F4(u16 idx, s16 *a, s16 *b, s16 *c, s16 *d, u16 *e); /* idx: definition s32; ROM narrow 1 of 1 */
void func_ov00_022048A4(s32 i, s16 *a, s16 *b, s16 *c, s16 *d, u16 *e);
void func_ov00_02204954(void);
void func_ov00_02204968(void);
void func_ov00_0220498C(void);
void func_ov00_022049A0(void);
s32 func_ov00_02204AB8(void); /* definition u16; its caller extends the result to u16 itself = wide */
void func_ov00_02204AC8(void);
void func_ov00_02204AF0(void);
void func_ov00_02204B18(void);
void func_ov00_02204B30(void);

void func_ov00_02204B48(s32 idx);
void func_ov00_02204C34(s32 idx);
void func_ov00_02204D20(s32 *a, s32 *b, void *character); /* a, b go on to 02204E58, which reads through them */
void func_ov00_02204DBC(s32 *a, s32 *b, void *character);
void func_ov00_0220572C(void);
void func_ov00_022057B4(void);
void func_ov00_0220583C(s32 *r);
void func_ov00_0220590C(s32 *r);
void func_ov00_022059D4(s32 *r);
void func_ov00_02205AA0(s32 *r);
void func_ov00_02205B6C(s32 idx);
void func_ov00_02205E94(s32 idx);
void func_ov00_022061BC(s32 idx);
void func_ov00_02206448(s32 idx);

#endif
