#ifndef SHARED_GLOBALS_H
#define SHARED_GLOBALS_H
/* Variables of OTHER source files that ov11, ov12, ov15, ov16 and ov17 use.
   One name, type and extent per object. Own data of an overlay does not belong here. */
#include "types.h"
#include "shared/structs_c.h"

/* Owner: arm9 file arm9_02080718. One word: handle of the heap that 020C6D68 / 020C6D28 take. */
extern s32 g_0218EA0C;
/* Owner: the same file (its functions reach this word from 0218EA0C). One word: highest value of 020807F4 so far. */
extern u32 g_0218EA10;

/* Owner: arm9_0202e748, which defines it. The save data, ONE object of 0x7B2C bytes (ov12 022A5A40 copies that many; 0202E8D8
   clears them). The addresses inside it that stand in the ROM (02135A50, 021391FC, 02139CF8, 0213AA10, 0213AC20 ...) are its
   fields: a far offset goes into the literal. No second names for them. */
/* Farm: the fields as 020CD184 to 020CE7EC (arm9_020ccee8) use them, signs by their loads */
typedef struct SaveFarm {
    s32 id; /* 0 = none */
    s32 unk4; /* 020CD184: copy of SaveData.unk234 */
    u16 name[10]; /* 0x08: 0xffff = end; 020CD26C fills 0x14 bytes */
    s8 unk1C; /* 0 to 16: 020CD560, 020CD588 */
    s8 unk1D; /* 0 to 8: 020CD4E4, 020CD50C */
    u8 unk1E[5];
    s8 unk23; /* number of members that fit: 020CD5DC */
    s8 unk24; /* space for items: 020CDA6C */
    u8 unk25[3];
    u32 unk28; /* bits 0 to 16: 020CD480, 020CD4CC */
    u32 unk2C; /* bits 0 to 8: 020CD41C, 020CD468 */
    s32 items[8]; /* 0x30: ids of SaveItem, 0 = end */
    s32 members[8]; /* 0x50: ids of Digimon, 0 = end */
    s32 unk70; /* id of a member or 0: 020CD630, 020CD744 */
    s32 unk74; /* id of an item or 0: 020CD894 */
} SaveFarm; /* 0x78 */
typedef struct SaveItem {
    s32 id;
    u16 kind;
    u8 unk6[0xe];
} SaveItem; /* 0x14 */

/* The Digimon a record has been: one species per stage and one bit per species */
typedef struct EvoLine {
    s32 stages; /* 0x00: bits of the stages that are still open */
    s32 species[5]; /* 0x04: -1 = none */
    u16 seen[0x1f]; /* 0x18: one bit per species; 496 to 500 lie in unk56 */
    u8 unk56;
    u8 stage; /* 0x57 */
} EvoLine; /* 0x58 */

/* Parent or partner as other records keep it: a species and the owner's name in bytes */
typedef struct LinkName {
    s16 species; /* -1 = none */
    u8 name[6]; /* 0xff = end */
} LinkName;

/* Last part of the Digimon record: object of 020342DC and 02034348 */
typedef struct Lineage {
    LinkName links[6];
    u8 owner[8]; /* 0x30: name of the player */
} Lineage; /* 0x38 */

/* Digimon of the player, 0x164 bytes: SaveData.digimon, its copies and the records of 02032AE4 (overlay 6: 02032B4C). One
   type since c3: fields, names and signs from arm9_0202e748, which owns the save data, 0x11c from arm9_020cd0f8
   (020CD630 clears bits of a word there), 0x118 and 0x122 from arm9_020540a4 and ov08. 020EA36C and 020EA3D0 take one by value */
typedef struct DigimonData {
    s32 id; /* 0x00: 0 = free */
    s32 species; /* 0x04 */
    s16 name[9]; /* 0x08: -1 = end */
    u8 unk1A; /* +3 of the species: 0 to 7, icon 020CCE24 */
    u8 unk1B; /* +0x3c of the species */
    u8 growth; /* 0x1c: growth type */
    u8 unk1D;
    u8 stage; /* 0x1e: icon 020CCE50 */
    u8 unk1F[3];
    s16 skill[4]; /* 0x22: -1 = none */
    u8 unk2A[2];
    s32 unk2C[4]; /* 0x2c: the first is the species it started as */
    s32 hp; /* 0x3c */
    s32 hpMax; /* 0x40 */
    s16 mp; /* 0x44 */
    s16 mpMax; /* 0x46 */
    s16 stat[4]; /* 0x48: the battle (UnitCore of ov02.h) calls them atk, def, spi, spd */
    s16 unk50; /* the battle: eva */
    s16 unk52; /* 1 to 99 */
    u16 equip[7]; /* 0x54: 0xffff = none */
    u16 unk62[7]; /* 0x62: 0xffff = none */
    s16 unk70;
    s16 unk72; /* signed: ov06 02283F78 loads it with ldrsh (six other functions store 0 in it) */
    u8 unk74[2];
    s16 level; /* 0x76 */
    s32 unk78[9]; /* 0x78 */
    s32 unk9C; /* 0x9c: result of 02055810 for the level */
    u16 unkA0[8]; /* 0xa0: 020CF284, 020CE5BC */
    EvoLine line; /* 0xb0 */
    s16 resist[8]; /* 0x108: 020CF160 */
    u16 unk118; /* 0xffff = none; the battle: ailment */
    u8 unk11A[2];
    u32 unk11C; /* bits; 0x400 stays when a farm takes the Digimon in */
    u16 flags; /* 0x120: bits, 02030B7C, 02030BB0, 02030C20 */
    u8 unk122;
    u8 unk123;
    s32 unk124;
    u8 unk128[4];
    Lineage lineage; /* 0x12c */
} DigimonData; /* 0x164 */

typedef struct SaveData {
    u8 unk0[0x20]; /* 020297D0 writes a text of up to 7 bytes to +0x10 */
    u8 unk20[0x210]; /* the FriendRoster of structs_h.h: 020DC86C fills 0x210 bytes, 020DC844 to 020DCF18 work on it */
    s32 unk230; /* 0203F480 */
    s32 unk234; /* 020CD184 */
    s16 name[6]; /* 0x238: text, -1 = end. Signed: of the ROM's 8 loads of a letter 7 are ldrsh (0203C60C+11c, 020D63E4+4d4 and
                    +500, 020D7A74+3e4 and +410, 020D915C+bc and +e0), one is ldrh (0203C60C+138, compare with 0xffff); 0202E8D8
                    writes -1 as 0 - 1. The text functions take a text as u16 *. Six letters fill the 12
                    bytes up to the next field */
    u32 money; /* 0x244: ov09 02283FD4 compares it unsigned with a price */
    s32 unk248; /* sign UNDECIDABLE: 0202E8D8 clears the word, nothing reads it */
    u32 unk24C; /* play time: 02033E30 counts it up and compares it unsigned (strhi) */
    u32 unk250; /* ov06 02287498 compares it unsigned */
    u8 unk254[4];
    s16 unk258; /* 02033958: 0 to 999 */
    u8 unk25A[2];
    u32 unk25C; /* number of the last record: 0202E9D0 counts it up and compares it unsigned (bhs) */
    s32 unk260[10]; /* 02030B2C: ids, 0 = none */
    DigimonData digimon[0x28]; /* 0x288: 02032AE4; 020E6B50 steps through it in records */
    u8 unk3A28; /* 02033258 */
    u8 unk3A29[3];
    s32 unk3A2C; /* 020338C4 */
    u8 unk3A30[4];
    SaveFarm farms[4]; /* 0x3a34: 0202E58C */
    SaveItem items[50]; /* 0x3c14: 020CDE3C */
    Entry021397C4 unk3FFC[8]; /* 02034438, 02034470, 020344B0: eight entries */
    u8 unk407C[4];
    s32 unk4080; /* id of a record for 02032AE4 or 0: 02033DB8, 02033DDC, 0203C60C */
    s16 unk4084; /* ov00 021FAC64 writes, 021FAC88 reads it signed */
    s16 unk4086; /* ov00 021FBE2C, 021FBF40: signed compare with a number of the quest record */
    s16 unk4088; /* 02033D74: signed, highest number of records */
    s16 unk408A; /* 02033C64: signed, 0 to 9999 */
    ItemSlot bag[99]; /* 0x408c */
    BagStack stacks[57]; /* 0x4530 */
    u16 unk46F8[0x84]; /* 0xffff = free; 0205F638 counts 0x83 entries */
    u16 flags[0x13A]; /* 0x4800: bits 0 to 0x1387, 0202EA00, 0202EA98, 0202EAFC */
    SpeciesCount species[501]; /* 0x4a74: 02033C34 allows numbers below 0x1f5 */
    u16 unk5248[8]; /* [2] 02034134, [3] 02034164, [4] 020E38A8, 02035818 */
    State0213AA20 unk5258[64]; /* 02037560 */
    SaveMap map; /* 0x5458 */
} SaveData;
extern SaveData g_021357C8;

/* Owner not known; they stand between the .rodata of arm9_0202a56c and of arm9_0202e748. 256 steps of the circle, 1.0 = 256 */
extern const s16 data_02100B08[]; /* cosine */
extern const s16 data_02100D08[]; /* sine */

/* Owner arm9_02034438 (.rodata, 0x234 bytes): a text table for 0203D714, which adds the offset it reads to the address. ov06 and
   ov17 hand over the address alone */
extern u8 g_ov17_02101110[];

#endif
