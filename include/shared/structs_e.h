#ifndef SHARED_STRUCTS_E_H
#define SHARED_STRUCTS_E_H
/* Types of merge wave 2. Neutral names, only fields that the matched code uses. */
#include "types.h"
#include "shared/structs_c.h"

/* Description of a window, 0x30 bytes: 0204F510 reads it (its fields and widths), 020571A0, 02038564 and others build
   it on the stack, 02100A78 holds three of them. Halfwords u16: 0204F510 loads all of them with ldrh
   and compares three with 0xffff; the builders only store constants. */
typedef struct WindowDesc {
    u16 unk0;
    u16 unk2;
    s32 unk4;
    s32 unk8;
    u8 unkC; /* graphic number, the s8 of 0204E8D4; 0204F510 reads it with ldrb */
    u8 unkD[3];
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    u16 unk20;
    u16 unk22;
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    s32 unk2C;
} WindowDesc;

/* Choice table of 02054304: a count and 0x18 bytes per entry; a0 to b1 are an item number of 15 bits and a flag */
typedef struct Choice15 {
    u16 item : 15;
    u16 flag : 1;
} Choice15;

typedef struct Entry0213D5AC {
    s16 id;
    Choice15 a0;
    Choice15 a1;
    Choice15 b0;
    Choice15 b1;
    u8 unkA[8];
    s16 rate;
    s16 unk14;
    s16 unk16;
} Entry0213D5AC;

typedef struct Table0213D5AC {
    s16 count;
    u8 unk2[0xe];
    Entry0213D5AC entries[16]; /* number UNDECIDABLE: the loop of 02054304 ends at count; the files /dat/ec/e*.bin have 14 at most, the buffer holds 34 */
    u8 unk190[0x1C4];          /* rest of the file buffer up to the next variable, 0213D900 */
} Table0213D5AC; /* 0x354 */

#endif
