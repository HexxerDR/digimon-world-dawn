#ifndef SHARED_ARM9_GAME_F_H
#define SHARED_ARM9_GAME_F_H
/* Game functions that cross a file border inside merge wave 2, stage B (queues S11, S12, S13), and that no other shared
   header declares, in address order. Same rules and same words as arm9_game_e.h. */
#include "types.h"

void sub_02000df0(void); /* empty */
void sub_020297d0(void *rec, const void *name); /* text of up to 7 bytes to +0x10 */

/* Saving (state 02134984) */
s32 sub_0202981c(s32 a, void *param);
void sub_02029994(void);
s32 sub_020299e4(void);
s32 sub_02029a08(void *buf, s32 size); /* buf: the ROM tests its low two bits and stores it as the address of the buffer */
s32 sub_02029afc(void);
s32 sub_02029b0c(void);
s32 sub_02029b80(void);
s32 sub_02029b9c(void *buffer, s32 b); /* definition s32; its only caller hands over an address, kept in the state */
s32 sub_02029bec(void *buffer, s32 b);
s32 sub_02029c54(void);
s32 sub_02029ca0(void);
void sub_02029ccc(void);
s32 sub_0202a370(void);

/* Bit field in halfwords: set, clear, test */
/* bits: definition u16 *, read as halfwords; void * since the ROM clears the bit arrays 0218A47C (0207D87C) and
   ScriptThread.bits (0203E5E0, 0203E6CC) byte by byte (strb), so the callers hand over u16[] and u8[] */
void sub_0202bd2c(s32 bit, void *bits);
void sub_0202bd68(s32 bit, void *bits);
s32 sub_0202bdac(s32 bit, void *bits);

void sub_02032220(void *mon, s32 level);
u16 sub_02034060(void *mon); /* 0205B2B8 hands on its r0 */
u16 *sub_0203dd40(u16 i); /* text or 0, as 0203DC60. i: definition u32; ROM narrow 2 of 2 */
void sub_02049ae4(void);
void sub_02049afc(void); /* K3: 0205A7A4 hands over a value, no register is read */
void sub_02049c0c(u8 v); /* ROM narrow 1 */
void sub_0204b6bc(s16 a, s16 b, s16 c, s16 d, s16 e); /* only constants in the ROM */
void sub_0204b738(s16 a, s16 b, s16 c, s16 d, s16 e);
void sub_0205a710(void);
void sub_0205a74c(void);
void sub_0205a784(void);
s32 sub_0205a7a4(void);
s32 sub_0205a928(void);
void sub_0205ad1c(void);
void sub_0205ec4c(void); /* empty */
void sub_02067810(void);
void sub_02068f00(s16 i, u16 a, u16 b, u16 c, u16 d, u16 e); /* only constants in the ROM */
/* a: definition s32; ROM narrow 4 of 4. b, c: two calls load them with ldrh, else constants. d: -1 as a 32-bit value */
void sub_020747b4(s16 a, u16 b, u16 c, s32 d);
void sub_020748c8(void);
/* c of these two: -1 arrives with mvn (0xffff would be loaded), and 02074E6C reads the fields it is stored in (+0x40, +0x46) with ldrsh */
void sub_02074cd4(u16 a, u16 b, s16 c);
void sub_02074d34(u16 a, u16 b, s16 c);
s32 sub_02075108(void);
void sub_02075124(void);
s32 sub_02075acc(void *p);
s32 sub_02075b30(void *p);
s32 sub_02075b94(void *p);
s32 sub_02075be0(void *p);
void sub_02077480(void);
void sub_0207a51c(void);
void sub_0207d91c(s32 bg, void *pal); /* pal: unpacked palette (size at 0x08, data at 0x0c) */
void sub_0207e33c(void);
void sub_0207ee84(s16 a, s16 b, s16 c, s16 d); /* only constants in the ROM (02076D98) */
/* i, p UNDECIDABLE: one call (02076550), only constants, and the body reads both in full; s32 as in 0207F324, 0207F5D4 and 0207F84C. h: ROM
   narrow 1 */
void sub_0207f478(void *o, s32 k, s32 i, s32 p, s16 a, s16 b, s16 c, s16 d, s16 e, s16 f, s16 g, s16 g2, s16 h);
s32 sub_0208031c(void *out, const char *path, s32 idx); /* out: address of the pointer that receives the block; path: 0200AAE0 */
void sub_02080b0c(void);
s32 sub_02080b9c(void); /* word of 021EDB14; 02081BDC divides it with sign */
void sub_02080bac(void);
void sub_020811ac(void); /* K3: 02080548 hands over a value, no register is read */
s32 sub_02082060(s32 a, s32 b); /* sum of two angles in degrees, 0 to 359 */
void sub_020820f0(void);
void sub_020d3bd0(void);
s32 sub_020d3c18(void);
void sub_020d43f4(void);
s32 sub_020d443c(void);
void sub_020d5760(void);
s32 sub_020d57ac(void);
void sub_020d8ddc(s32 a, s32 b, s32 c);
void sub_020d8ecc(void);
s32 sub_020dbf34(s32 a, s32 n);
s32 sub_020dc018(s32 a, s32 b);
void sub_020ee53c(void); /* interrupt function, 02080548 hands it to 02003B94 */

/* Overlay 11 */
void func_ov11_022A4EF4(void);

#endif
