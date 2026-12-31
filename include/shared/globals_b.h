#ifndef SHARED_GLOBALS_B_H
#define SHARED_GLOBALS_B_H
/* Variables of the arm9 module that ov00, ov01, ov02 (without the battle file) and ov14 use (stage A).
   One name, type and extent per address. Owner = the file that file_map.json gives.

   NOT declared here on purpose: 0218A90C and 0218A98C (0x80 bytes each, owner not known). ov01 uses the first word as a
   pointer to records of two halfwords, ov02 file 02250650 the whole block as eight entries of 0x10 bytes. Both uses are
   proven, the overlays are never loaded together: each file keeps its own extern. */
#include "types.h"
#include "shared/structs_b.h"
#include "shared/structs_c.h"

/* Owner arm9_data_020fc748. One table of 906 rows of four u16, 0x1C50 bytes up to 02100A28 (the third column runs from 0 to
   905, 02174DC0 has 906 entries). The code reaches each column through an address of its own, so there are four names: as fields of
   one name, or as [906][4], 02060560, 02060A74, 02060F88 and 0206143C are up to three instructions longer than the ROM. id is the
   column at that address. */
typedef struct Row8 {
    u16 id;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} Row8;
extern const Row8 D_020FEDD8[906]; /* index into 02172FD8 (image) */
extern const Row8 D_020FEDDA[906]; /* index into 021721F0 (frames) */
extern const Row8 D_020FEDDC[906]; /* index into 02174DC0 */
extern const Row8 D_020FEDDE[906]; /* index into 02171408 (mask) or 0xffff */

/* Owner arm9_data_020fc748, .data: one list per map (the lists are .rodata), ends with id 0xffff */
typedef struct MapSpawn {
    u16 id;
    s16 a;
    s16 b;
    s16 c;
    u16 d;
    u16 e;
    u8 f;
    u8 pad;
} MapSpawn;
extern const MapSpawn *D_0211D54C[265];

/* Owner arm9_020540a4. Ids, -1 = none. An object of its own, not a field of 0216C5A8: ov02
   0224B6D4 loads this address itself (with a struct 0216C5A8 it is 130 words off). The owner reaches it from 0216C5A8 because
   that is the start of its .bss (-ipa file) */
extern s32 data_ov02_0216C5C4[5];

/* Owner arm9_0206018c: loaded map graphics, 890 slots each, and how often each slot is in use (s8, 890) */
typedef struct MapMask {
    s32 w;
    s32 h;
    u8 bits[1];
} MapMask;
extern MapMask *D_02171408[890];
/* Animation file of a map character. Evidence: ov00 021FFE04 steps 0x0e bytes and reads x, y, cell, time; 021FEFEC reads
   shape (0 to 11), width and height of the frame at 0x0a; 02205B6C reads width 0x0e, height 0x10; arm9 02062C6C has the
   same head of 10 bytes and the same first five fields. */
typedef struct MapAnimFrame {
    s16 x;
    s16 y;
    u16 width;
    u16 height;
    u16 flip; /* 0x08 */
    u16 cell; /* 0x0a */
    u16 time; /* 0x0c */
} MapAnimFrame;
typedef struct MapAnimFile {
    u16 shape;
    u16 second; /* 0x02: number of a second picture (character 0x382 + second), 0xffff = none: 02060F88 ldrh */
    u8 unk4[4];
    u16 unk8; /* 0 to 2: ov00 022041A8 ldrh through the record of 0206018C */
    MapAnimFrame frames[1]; /* 0x0a */
} MapAnimFile;
extern MapAnimFile *D_021721F0[890];
/* Pictures of a map character, 4 bits per pixel. Evidence: the tasks of 0206018C copy frameSize bytes from
   pixels + frameSize * frame; ov00 021FF798 and 021FF908 copy frames * frameSize bytes from +8 */
typedef struct MapImage {
    s32 frames;
    s32 frameSize; /* bytes */
    u8 pixels[4]; /* 0x08: the length is in the file */
} MapImage;
extern MapImage *D_02172FD8[890];
typedef struct SizedFile {
    u16 v;
    u16 pad;
    void *p; /* the loaded file: 0207DD30 writes it, arm9 02062174 and ov00 021FFC08 free it */
} SizedFile;
extern SizedFile D_02174DC0[906]; /* 906: 0206018C clears 0x1c50 bytes here and 0x38a at 0217E684 */
extern s8 D_0217DC10[890];
extern u8 D_0217DF8C[890]; /* 0xff = none: ROM stores mov #0xff (02062174, ov00 021FFC08); nothing reads it signed */
extern s8 D_0217E308[890];
extern s8 D_0217E684[906];

typedef struct Unk02180F9C {
    u8 unk0[0x5B];
    u8 unk5B;
} Unk02180F9C;
extern Unk02180F9C *data_02180F9C; /* owner arm9_020745b4 */

extern u8 data_ov02_0218A478; /* owner not known */

/* Owner arm9_0207d54c by the map. Scroll state of the main (0218A4A0) and the sub screen map (0218A504); type in structs_c.h */
extern MapScroll D_0218A4A0;
extern MapScroll D_0218A504;

/* Scroll settings of a map (file in memory): three layers of 0x0c bytes, blending, eight palette animations */
typedef struct MapLayer {
    u16 unk0;
    s16 speedX; /* 0x02: percent */
    s16 speedY; /* 0x04 */
    u16 scroll; /* 0x06 */
    s16 scale; /* 0x08 */
    s16 blend; /* 0x0a */
} MapLayer;
typedef struct MapPalAnim {
    u16 id; /* 0xffff = none */
    s16 a;
    s16 b;
    s16 c;
    u16 type;
    s16 d;
} MapPalAnim;
typedef struct MapConfig {
    MapLayer layers[3];
    s16 evb; /* 0x24 */
    s16 eva; /* 0x26 */
    u16 flags; /* 0x28 */
    MapPalAnim anims[8]; /* 0x2a */
} MapConfig;
extern MapConfig *D_0218A868; /* main screen */
extern MapConfig *D_0218A86C; /* sub screen */

/* Scroll state of the BG picture that ov02 file 02250650 and ov01 use */
typedef struct BgScroll {
    Split32 unk0; /* x, first screen */
    Split32 unk4; /* x, second screen */
    Split32 unk8; /* y, first screen */
    Split32 unkC; /* y, second screen */
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
    s32 unk18; /* task */
} BgScroll;
extern BgScroll data_ov02_0218A870;

extern u8 D_0218A88C[0x20]; /* 0207E194 clears 0x20 bytes here and at 0218A8CC; no other user in the ROM */
extern u8 D_0218A8CC[0x20];
extern s32 D_0218A8AC[8]; /* fade slots, main screen, -1 = none */
extern s32 D_0218A8EC[8]; /* the same, sub screen */

/* Screen data before it is copied to VRAM, two layers of 0x1000 bytes each */
extern u8 D_0218AA0C[2][0x1000];
extern u8 data_0218CA0C[2][0x1000];

#endif
