#ifndef SHARED_STRUCTS_C_H
#define SHARED_STRUCTS_C_H
/* Types of stage B: ov06 and ov07. Neutral names, only fields that the matched code uses. */
#include "types.h"
#include "shared/structs.h"
#include "shared/structs_b.h"

/* Bag slot of 021393xx: table 02139854, 99 entries (0205F190, 0205F234, 0205F0FC, 0205F5E8, ov07 02299984) */
typedef struct ItemSlot {
    s32 id; /* 0 or -1 = empty */
    u16 kind; /* 0x04 */
    u16 unk6;
    s32 owner; /* 0x08: id of the owner that 0205F190 compares; 0205F204 clears it */
} ItemSlot;

/* ---- Parts of the save data (SaveData, globals.h) that several files use by pointer ---- */

/* Entry of the list at +0x3FFC, 0x10 bytes. unk4 0 = free. unkC: 02034470 stores its s8 parameter, sign by that */
typedef struct Entry021397C4 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s8 unkC;
} Entry021397C4;

/* Second bag list, 57 entries: 0205F2CC, 0205F300, 0205F5A0 and ov02 0222F540 count to 0x39 */
typedef struct BagStack {
    s32 unk0; /* 0x00: 0 = empty; 0205F300 stores the result of 0202E9D0 */
    u16 id; /* 0x04: 0xffff = empty */
    s16 count; /* 0x06 */
} BagStack;

/* One word per species number. 02033A08, 02033A94 and 02033B88 add to a, b and c up to 999 each */
typedef struct SpeciesCount {
    u32 a : 10;
    u32 b : 10;
    u32 c : 10;
    u32 unk30 : 2;
} SpeciesCount;

/* State of an entry of the list 02101344. known: bit n = monster n of the entry is shown; rank up to 99; time: best value */
typedef struct State0213AA20 {
    u8 known; /* 02034D00: ldrb, orr, strb */
    s8 rank; /* 02035970: ldrsb, strb */
    s16 w2;
    s16 w4;
    s16 time; /* 02035970: ldrsh, strh */
} State0213AA20;

/* The map characters as 020664AC saves them; 0206659C and 020667A8 read them back */
typedef struct Saved0213AC24Tail {
    s32 unk0; /* kind, 0 to 6 */
    void *unk4; /* owner */
    void *unk8;
    s32 unkC[14];
} Saved0213AC24Tail;

typedef struct Saved0213AC24Entry {
    s16 x;
    s16 y;
    u16 id; /* 0xffff = none */
    u8 unk6[2];
    s32 unk8;
    u32 flags;
    s16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
    u8 unk18;
    u8 unk19[3];
    Saved0213AC24Tail unk1C; /* 0xec of the 0x130-byte record */
} Saved0213AC24Entry; /* 0x60 bytes */

typedef struct Saved0213AC24 {
    Saved0213AC24Entry entries[0x30];
    u8 unk1200[0x32c]; /* copy of 021710DC */
    u8 unk152C[0x1000]; /* copy of 02173DC0 */
} Saved0213AC24; /* 0x252c bytes */

/* Scroll state of a map, 0x64 bytes: 0218A4A0 (main screen) and 0218A504 (sub screen), cleared and copied with that size;
   the save data holds a copy of the second. All fields below are used by ov00. */
typedef struct MapScroll {
    u16 map; /* 0x00 */
    u16 unk2;
    Split32 x; /* 0x04 */
    Split32 y; /* 0x08 */
    u16 w; /* 0x0c: tiles */
    u16 h; /* 0x0e */
    Split32 baseX; /* 0x10 */
    Split32 baseY; /* 0x14 */
    Split32 layerX[3]; /* 0x18 */
    Split32 layerY[3]; /* 0x24 */
    u16 layerW[3]; /* 0x30 */
    u16 layerH[3]; /* 0x36 */
    Split32 shakeX; /* 0x3c */
    Split32 shakeY; /* 0x40 */
    s32 stepX; /* 0x44 */
    s32 stepY; /* 0x48 */
    s16 dirX; /* 0x4c */
    s16 dirY; /* 0x4e */
    u16 id; /* 0x50: 0xffff = none */
    u16 unk52; /* 0x52 */
    u32 acc; /* 0x54 */
    u16 cnt; /* 0x58 */
    u16 step; /* 0x5a */
    u16 unk5C; /* 0x5c: color; 02041708 and 02041760 store it with strh, 0204CBA0 and 0204CBB4 take its address */
    s16 unk5E; /* 0x5e */
    s32 task; /* 0x60: -1 = none */
} MapScroll;

/* Last part of the save data, from +0x5458 (0213AC20) to its end: the place on the map. One struct: ov00 022036C8, 02204AC8
   and 02204AF0 load its start 0213AC20 and add 0x2530 or 0x2594 with two instructions; an address of the save data that is
   written directly is one literal (0213D150 in 022036F4) */
typedef struct SaveMap {
    u16 unk0; /* 0203E58C returns it (022036B0), 0203E5B4 and 0203441C take it */
    u16 unk2;
    Saved0213AC24 unk4; /* 0x04 */
    MapScroll scroll; /* 0x2530: copy of 0218A504 */
    u8 unk2594[0x140]; /* 0x2594: copy of ov00 02217394 (32 areas of 10 bytes) */
} SaveMap; /* 0x26d4 bytes */

#endif
