#ifndef SHARED_STRUCTS_H_H
#define SHARED_STRUCTS_H_H
/* Types that several files of merge wave 3 (queues S14, S15, S16, O8, O9) use. Neutral names, only fields
   that the matched code uses; signs by the loads. The shared prototypes keep `void *` for pointers to them: a definition takes
   `void *` and uses a local pointer of the type below. SaveFarm (0x78 bytes), SaveItem (0x14) and DigimonData (0x164) stand
   in globals.h, WindowDesc (0x30, argument of 0204F510) in structs_e.h, DigimonListState (0x14, by value) in structs.h. */
#include "types.h"
#include "shared/structs.h"
#include "shared/globals.h"

/* ---- What two consoles send each other. unk0: 1 = received; the owner is arm9_020d9a2c (S15) ---- */

/* 0x30 bytes: 020E0E9C fills it (+0x24 of its task) from the save data, 020E101C sends it and keeps the partner's one in
   021F81A0; 020D9B24 returns that */
typedef struct WirelessProfile {
    s32 unk0;
    s16 name[6]; /* 0x04: SaveData.name */
    u16 unk10; /* 0x10 or 0x11: 020CC8C4 == 1; the low four bits say which game */
    u8 unk12[2];
    s32 unk14; /* SaveData.unk234 */
    u32 unk18; /* SaveData.unk24C, play time */
    s32 unk1C; /* SaveData.unk3A2C */
    u16 unk20[8]; /* SaveData.unk5248; 020E101C shows [2], [3], [4] (ldrh) */
} WirelessProfile; /* 0x30 */

/* 0x3D6C bytes on the heap (020D9C34, 020E3FEC): 020D9D14 returns the partner's one. 020E28C0 takes the addresses of the
   three lists */
typedef struct WirelessParty {
    s32 unk0;
    DigimonData digimon[0x28]; /* 0x0004 */
    SaveFarm farms[4]; /* 0x37a4 */
    SaveItem items[50]; /* 0x3984 */
} WirelessParty; /* 0x3d6c */

/* 0x2CC bytes on the heap (020D9B48): 020D9C24 returns it. ov12 022A5998 to 022A5A40 copy both records */
typedef struct WirelessPair {
    s32 unk0;
    DigimonData digimon[2]; /* 0x004, 0x168 */
} WirelessPair; /* 0x2cc */

/* Name of a player as the wireless code keeps it, 0x10 bytes: 020DD0AC builds one, 020DD0F8 copies one, 020DD108 takes two by
   value and compares `length` letters. 020DF8C8 and 020DF874 turn the letters into the game's and back */
typedef struct FriendName {
    u8 kind; /* the low four bits say which game */
    u8 length; /* 0 to 7 */
    u16 text[7];
} FriendName; /* 0x10 */

/* Friend data of the library DWC (DWCFriendData), 0x0c bytes: 02096CE4 writes one, 020DCBB0 takes one by value */
typedef struct FriendData {
    u32 w[3];
} FriendData; /* 0x0c */

/* Friend list in the save data: SaveData.unk20 is one. 020DC86C fills all of it, which proves the extent. user: DWCUserData
   (02096F84, 02096A8C take it). 020DC844 to 020DCF18 (O9) work on it */
typedef struct FriendRoster {
    u8 user[0x40];
    FriendData friends[16]; /* 0x040 */
    FriendName names[16]; /* 0x100 */
    u8 changed; /* 0x200: 1 = not saved yet */
    u8 unk201[0xf];
} FriendRoster; /* 0x210 */

/* ---- The session behind the wireless code (O9). 020DBE38 to 020DC424 keep one session (0x1c bytes on the heap, 021FA820 in
   globals_h.h); its functions come from one of two tables in .data: 0212F914 = local wireless (020DE6F0 ff.), 0212F84C =
   Nintendo Wi-Fi Connection (020DD370 ff.) ---- */

/* What the functions of the tables take as their first argument = the session from +8 on */
typedef struct WirelessState {
    u8 online : 1; /* mode 2 */
    u8 isChild : 1; /* 020DEC94: commands 2 and 3 */
    u8 unk0_2 : 1;
    u8 unk0_3 : 5;
    u8 id; /* 0x01: number that 020DBE38 and 020DBEFC set */
    u8 step; /* 0x02: 0 = off, switched by the update function */
    s32 key; /* 0x04: command 1 sets it; partners must have the same one */
    s32 key2; /* 0x08: commands 9 and 10 set it */
    void *buffer; /* 0x0c: received data, made by 020DD19C */
    s32 bufferSize; /* 0x10 */
} WirelessState; /* 0x14 */

/* The two tables. 0 = this kind has no such function: 020DBE7C to 020DC3AC test that before the call. Some definitions lost
   parameters or the result */
typedef struct WirelessInterface {
    void (*update)(WirelessState *state); /* 0x00 */
    void (*end)(WirelessState *state); /* 0x04 */
    s32 (*setName)(WirelessState *state, void *text, s32 length); /* 0x08: 020DC204 */
    s32 (*getName)(WirelessState *state, void *name); /* 0x0c: copies the own FriendName; no caller */
    s32 (*command)(WirelessState *state, s32 command, s32 value); /* 0x10: 020DC018 */
    s32 (*test)(WirelessState *state, s32 what); /* 0x14: 020DC0D4 */
    s32 (*error)(WirelessState *state); /* 0x18: no caller */
    s32 (*linkLevel)(WirelessState *state); /* 0x1c: 020DC0A0 */
    void (*setInfo)(WirelessState *state, const void *src, s32 size); /* 0x20: 020DC114, up to 0x40 bytes */
    s32 (*count)(WirelessState *state); /* 0x24: 020DC194 */
    u32 (*entry)(WirelessState *state, s32 i, void *out); /* 0x28: 020DC1C8, out: WirelessEntry */
    void (*receive)(WirelessState *state, void *done); /* 0x2c: 020DC300 */
    s32 (*send)(WirelessState *state, const void *data, s32 size, s32 tag); /* 0x30: 020DC334 */
    u32 (*isSending)(WirelessState *state); /* 0x34: 020DC378 */
    s32 (*setRoster)(WirelessState *state, void *roster); /* 0x38: 020DC28C, FriendRoster */
    u32 (*lastError)(WirelessState *state); /* 0x3c: 020DC2CC */
} WirelessInterface; /* 0x40 */

typedef struct WirelessSession {
    s32 mode; /* 0 = none, 1 = local, 2 = Wi-Fi Connection */
    const WirelessInterface *functions; /* 0x04 */
    WirelessState state; /* 0x08 */
} WirelessSession; /* 0x1c */

/* What 020DC1C8 writes: name of a partner and the bytes that the partner gave to 020DC114 */
typedef struct WirelessEntry {
    FriendName name;
    u8 info[0x40]; /* 0x10: 020D7A74 reads a word at its start */
} WirelessEntry; /* 0x50 */

/* One packet, 0x70 bytes: 020DC5D0 fills it, 020DC72C takes it apart. Both kinds send the same one */
typedef struct WirelessPacket {
    u8 id; /* WirelessState.id */
    u8 step; /* WirelessState.step */
    u8 ready; /* 1 = the sender has set a function with 020DC300 */
    u8 unk3;
    s32 tag; /* 0x04: -1 = no data */
    u32 size; /* 0x08: bytes in data */
    u32 offset; /* 0x0c */
    u32 total; /* 0x10 */
    u32 index; /* 0x14: from 1 */
    u8 unk18[8];
    FriendName name; /* 0x20 */
    u8 data[0x40]; /* 0x30 */
} WirelessPacket; /* 0x70 */

/* What the SDK's 02006D84 (OS_GetOwnerInfo) fills: OSOwnerInfo. 020DDD3C and 020DF67C read name and nameLength */
typedef struct OwnerInfo {
    u8 language;
    u8 color;
    u8 month;
    u8 day;
    u16 name[10]; /* 0x04 */
    u16 nameLength; /* 0x18 */
    u16 comment[26];
    u16 commentLength; /* 0x4e */
} OwnerInfo; /* 0x50 */

/* ---- Items ---- */

/* What an item or a food does: part of the records of the tables 0212D54C and 0212DA8C (arm9_020ce934); 020CE9F4 returns one */
typedef struct ItemEffect {
    u16 kind; /* 0x100 to 0x51f: group and number */
    s16 unk2;
    s16 unk4;
    s16 value; /* 0x06 */
    s16 value2; /* 0x08 */
    s16 unkA;
} ItemEffect; /* 0x0c */

/* ---- Sprites ---- */

/* Entry of the tables that 020CF314 takes (count = second argument), 0x10 bytes. Each scene file has its own tables in .data;
   the same layout as `Button` in the installed ov06 files. 020CF314 proves widths and signs */
typedef struct SpriteEntry {
    u16 id; /* 0x00: sprite of 0207A944 / 0207AAA8 */
    s16 x;
    s16 y;
    u8 pal; /* 0x06: added to the third argument of 020CF314 */
    u8 unk7;
    u8 unk8; /* 0207D320 / 0207D358 */
    u8 unk9; /* 0207D260 / 0207D298 */
    s16 unkA; /* < 0 = none; 0207C034 / 0207C078 */
    s16 unkC;
    u16 unkE;
} SpriteEntry; /* 0x10 */

#endif
