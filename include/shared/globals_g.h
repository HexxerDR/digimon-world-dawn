#ifndef SHARED_GLOBALS_G_H
#define SHARED_GLOBALS_G_H
/* Data of merge wave 2, stage C (queues O3 to O7), that no other shared header declares.
   Owner = the file whose section holds the object. Widths are proven by the loads in the ROM. */
#include "types.h"

/* Owner arm9_0203bfa8, .rodata, 0x20 bytes: OAM values. 0203C984 and 0203CC88 index it in steps of 8 and 2 bytes, 02052648,
   020527D8 and 02053068 read row 3. Declared without the number of rows: 02052648 and 020527D8 have the ROM's order of loads
   only so (7 words off with [4][4]) */
extern const u16 D_02101ECC[][4];

/* Owner arm9_0203bfa8, two objects (0204E458 loads both addresses). 0203D390 and 0203D40C reach the second from the first:
   that is how the compiler addresses variables that the same file defines, not a struct */
extern u16 D_0213E2A0; /* number of the loaded text table, 0xffff = none */
extern void *D_0213E2A4; /* text table: distances, then texts */

extern s16 D_0214B048[0x40]; /* owner arm9_0203e12c; 020497B0 and 02049800 index it with number + 0x7ff7 */
extern s32 D_021699E4; /* owner arm9_0204d87c: task id, 0 = none */
/* Owner arm9_02080b0c: sound heap. A variable of its own: five functions of arm9_020497b0 load this address itself. Its owner
   reaches it from 0218EA78, the start of its .bss (-ipa file) */
extern s32 D_0218EA7C;

/* Overlay 6. 02032AE4 (arm9) returns this word when overlay 6 is in memory */
extern void *D_ov06_02298A54;

#endif
