/* Overlay 1, second file, made from src\ov01\func_<ADDR>.c: 41 functions 0x021FC2A8-0x021FEFCC. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/overlays.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/ov01.h"
#include "shared/arm9_args.h"

/* One entry per sprite kind: index into each of the loaded resource tables. */
typedef struct SpriteId021FC7D0 {
    u16 cell;
    u16 palette;
    u16 bank;
    u16 screen;
    u16 anim;
} SpriteId021FC7D0;
typedef struct CharData {
    u8 pad0[8];
    s32 size;               /* 0x08 */
    u8 pad0c[8];
    u8 *data;               /* 0x14 */
} CharData;
typedef struct CellOam {
    u16 attr0;
    u16 attr1;
    u16 attr2;
} CellOam;
typedef struct Cell {
    u16 numOams;
    u16 attr;
    CellOam *oams;
} Cell;
typedef struct CellBank {
    u16 numCells;
    u16 attr;
    Cell *cells;            /* 0x04 */
} CellBank;
typedef struct CellAnm {
    u8 pad0[0x2C];
    Cell *cell;             /* 0x2C */
    u8 pad30[0x24];
} CellAnm;
typedef struct AnmBank {
    u16 numSequences;
    u16 pad2;
    const void *seqs;       /* 0x04 */
} AnmBank;
typedef struct Anim021FC7D0 {
    u16 tileBytes;
    u16 kind;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u8 frames[1];           /* 0x0C */
} Anim021FC7D0;
typedef struct PaletteData {
    u8 pad0[0xc];
    const void *raw;        /* 0x0C: the colours */
} PaletteData;
/* The 0x64 byte sprite object. */
typedef struct Actor {
    u16 unk0;
    s16 x;                  /* 0x02 */
    u16 unk4;
    s16 y;                  /* 0x06 */
    u8 pad8[0x10];
    s16 unk18;
    s16 unk1a;
    s16 unk1c;
    s16 unk1e;
    u16 id;                 /* 0x20: sprite kind */
    u16 slot;               /* 0x22 */
    u16 spawn;              /* 0x24 */
    u16 pad26;
    u32 flags;              /* 0x28 */
    s16 cell;               /* 0x2C */
    s16 shownCell;          /* 0x2E */
    s16 time;               /* 0x30 */
    u16 seq;                /* 0x32 */
    u16 frame;              /* 0x34 */
    u16 charBase;           /* 0x36 */
    u16 palette;            /* 0x38 */
    u16 priority;           /* 0x3A */
    s16 loopMax;            /* 0x3C */
    s16 loopCount;          /* 0x3E */
    s16 charScale;          /* 0x40 */
    u16 shadow;             /* 0x42 */
    CharData *chars;        /* 0x44 */
    CellBank *cellBank;     /* 0x48 */
    CellAnm *anim;          /* 0x4C */
    AnmBank *anmBank;       /* 0x50 */
    Anim021FC7D0 *anm;      /* 0x54 */
    u8 *frames;             /* 0x58 */
    PaletteData *paletteData; /* 0x5C */
    u8 finished;            /* 0x60 */
    u8 pad61[3];
} Actor;
typedef struct Sprite021FC7D0 {
    u8 pad0[0x1c];
    u8 unk1c;
    u8 unk1d;
} Sprite021FC7D0;
typedef struct SpawnPoint021FC7D0 {
    u16 x;
    u16 y;
} SpawnPoint021FC7D0;
typedef union OamAttr {
    struct {
        u16 attr0;
        u16 attr1;
        u16 attr2;
        u16 attr3;
    } h;
    struct {
        u32 attr01;
        u32 attr23;
    } w;
    struct {
        u32 y : 8;
        u32 rsMode : 2;
        u32 objMode : 2;
        u32 mosaic : 1;
        u32 colorMode : 1;
        u32 shape : 2;
        u32 x : 9;
        u32 rsParam : 5;
        u32 size : 2;
        u32 charNo : 10;
        u32 priority : 2;
        u32 cParam : 4;
        u32 pad : 16;
    } f;
} OamAttr;
typedef struct Request {
    u16 flags;
    u16 unk2;
    u8 *src;                /* 0x04 */
    u32 dst;                /* 0x08 */
    s32 unkC;
    s32 unk10;
    u16 size;               /* 0x14 */
    u16 unk16;
} Request;
extern SpawnPoint021FC7D0 *DAT_0218A98C;
extern SpawnPoint021FC7D0 *DAT_0218A90C;

void func_ov01_021FC2A8(void);
void func_ov01_021FC63C(s32 a, s32 b);
void func_ov01_021FCEA0(s32 a);
void func_ov01_021FD050(void);
void func_ov01_021FD060(void);
void func_ov01_021FD070(s32 flag);
void func_ov01_021FD0C0(u32 a, s32 b);
void func_ov01_021FD194(void);
void func_ov01_021FD258(u32 a, s32 b);
void func_ov01_021FD394(s32 a);
void func_ov01_021FD414(s32 i);
void func_ov01_021FD478(s32 a);
void func_ov01_021FD590(s32 a, s32 b, s32 c);
void func_ov01_021FD65C(u32 a);
void func_ov01_021FD8BC(u32 idx, u32 bits, s32 sel);
Actor *func_ov01_021FD930(u32 idx, s32 sel);
void func_ov01_021FD994(u32 idx, u16 a, s16 b, s32 sel);
void func_ov01_021FD9D4(u8 **pp, u32 n);
s32 func_ov01_021FDA1C(Actor *a);
void func_ov01_021FDAA0(u32 a, s32 b, s32 c);
void func_ov01_021FDB20(void);
void func_ov01_021FE0DC(void);
void func_ov01_021FE670(void);
void func_ov01_021FE71C(void);
s32 func_ov01_021FE7C8(s32 add);
void func_ov01_021FE7F0(s32 v);
s32 func_ov01_021FE808(s32 add);
void func_ov01_021FE830(s32 v);
void func_ov01_021FEC18(u32 a, u16 b, s32 c);
s32 func_ov01_021FED14(u32 a, s32 b);
void func_ov01_021FED78(const void *path, s32 n);
void func_ov01_021FEE0C(void);
void *func_ov01_021FEE20(s32 a);
u32 func_ov01_021FEEB8(void **out, const void *path, u32 n);

/* .rodata 0x02200ACC */
const SpriteId021FC7D0 data_02200ACC[415] = {
    { 0, 0, 0, 0, 0 },
    { 1, 1, 1, 1, 1 },
    { 2, 2, 2, 2, 2 },
    { 3, 3, 3, 3, 3 },
    { 4, 4, 4, 4, 4 },
    { 5, 5, 5, 5, 5 },
    { 6, 6, 6, 6, 6 },
    { 7, 7, 7, 7, 7 },
    { 8, 8, 8, 8, 8 },
    { 9, 9, 9, 9, 9 },
    { 10, 10, 10, 10, 10 },
    { 11, 11, 11, 11, 11 },
    { 12, 12, 12, 12, 12 },
    { 13, 13, 13, 13, 13 },
    { 14, 14, 14, 14, 14 },
    { 15, 15, 15, 15, 15 },
    { 16, 16, 16, 16, 16 },
    { 17, 17, 17, 17, 17 },
    { 18, 18, 18, 18, 18 },
    { 19, 19, 19, 19, 19 },
    { 20, 20, 20, 20, 20 },
    { 21, 21, 21, 21, 21 },
    { 22, 22, 22, 22, 22 },
    { 23, 23, 23, 23, 23 },
    { 24, 24, 24, 24, 24 },
    { 25, 25, 25, 25, 25 },
    { 26, 26, 26, 26, 26 },
    { 27, 27, 27, 27, 27 },
    { 28, 28, 28, 28, 28 },
    { 29, 29, 29, 29, 29 },
    { 30, 30, 30, 30, 30 },
    { 31, 31, 31, 31, 31 },
    { 32, 32, 32, 32, 32 },
    { 33, 33, 33, 33, 33 },
    { 34, 34, 34, 34, 34 },
    { 35, 35, 35, 35, 35 },
    { 36, 36, 36, 36, 36 },
    { 37, 37, 37, 37, 37 },
    { 38, 38, 38, 38, 38 },
    { 39, 39, 39, 39, 39 },
    { 40, 40, 40, 40, 40 },
    { 41, 41, 41, 41, 41 },
    { 42, 42, 42, 42, 42 },
    { 43, 43, 43, 43, 43 },
    { 44, 44, 44, 44, 44 },
    { 45, 45, 45, 45, 45 },
    { 46, 46, 46, 46, 46 },
    { 47, 47, 47, 47, 47 },
    { 48, 48, 48, 48, 48 },
    { 49, 49, 49, 49, 49 },
    { 50, 50, 50, 50, 50 },
    { 51, 51, 51, 51, 51 },
    { 52, 52, 52, 52, 52 },
    { 53, 53, 53, 53, 53 },
    { 54, 54, 54, 54, 54 },
    { 55, 55, 55, 55, 55 },
    { 56, 56, 56, 56, 56 },
    { 57, 57, 57, 57, 57 },
    { 58, 58, 58, 58, 58 },
    { 59, 59, 59, 59, 59 },
    { 60, 60, 60, 60, 60 },
    { 61, 61, 61, 61, 61 },
    { 62, 62, 62, 62, 62 },
    { 63, 63, 63, 63, 63 },
    { 64, 64, 64, 64, 64 },
    { 65, 65, 65, 65, 65 },
    { 66, 66, 66, 66, 66 },
    { 67, 67, 67, 67, 67 },
    { 68, 68, 68, 68, 68 },
    { 69, 69, 69, 69, 69 },
    { 70, 70, 70, 70, 70 },
    { 71, 71, 71, 71, 71 },
    { 72, 72, 72, 72, 72 },
    { 73, 73, 73, 73, 73 },
    { 74, 74, 74, 74, 74 },
    { 75, 75, 75, 75, 75 },
    { 76, 76, 76, 76, 76 },
    { 77, 77, 77, 77, 77 },
    { 78, 78, 78, 78, 78 },
    { 79, 79, 79, 79, 79 },
    { 80, 80, 80, 80, 80 },
    { 81, 81, 81, 81, 81 },
    { 82, 82, 82, 82, 82 },
    { 83, 83, 83, 83, 83 },
    { 84, 84, 84, 84, 84 },
    { 85, 85, 85, 85, 85 },
    { 86, 86, 86, 86, 86 },
    { 87, 87, 87, 87, 87 },
    { 88, 88, 88, 88, 88 },
    { 89, 89, 89, 89, 89 },
    { 90, 90, 90, 90, 90 },
    { 91, 91, 91, 91, 91 },
    { 92, 92, 92, 92, 92 },
    { 93, 93, 93, 93, 93 },
    { 94, 94, 94, 94, 94 },
    { 95, 95, 95, 95, 95 },
    { 96, 96, 96, 96, 96 },
    { 97, 97, 97, 97, 97 },
    { 98, 98, 98, 98, 98 },
    { 99, 99, 99, 99, 99 },
    { 100, 100, 100, 100, 100 },
    { 101, 101, 101, 101, 101 },
    { 102, 102, 102, 102, 102 },
    { 103, 103, 103, 103, 103 },
    { 104, 104, 104, 104, 104 },
    { 105, 105, 105, 105, 105 },
    { 106, 106, 106, 106, 106 },
    { 107, 107, 107, 107, 107 },
    { 108, 108, 108, 108, 108 },
    { 109, 109, 109, 109, 109 },
    { 110, 110, 110, 110, 110 },
    { 111, 111, 111, 111, 111 },
    { 112, 112, 112, 112, 112 },
    { 113, 113, 113, 113, 113 },
    { 114, 114, 114, 114, 114 },
    { 115, 115, 115, 115, 115 },
    { 116, 116, 116, 116, 116 },
    { 117, 117, 117, 117, 117 },
    { 118, 118, 118, 118, 118 },
    { 119, 119, 119, 119, 119 },
    { 120, 120, 120, 120, 120 },
    { 121, 121, 121, 121, 121 },
    { 122, 122, 122, 122, 122 },
    { 123, 123, 123, 123, 123 },
    { 124, 124, 124, 124, 124 },
    { 125, 125, 125, 125, 125 },
    { 126, 126, 126, 126, 126 },
    { 127, 127, 127, 127, 127 },
    { 128, 128, 128, 128, 128 },
    { 129, 129, 129, 129, 129 },
    { 130, 130, 130, 130, 130 },
    { 131, 131, 131, 131, 131 },
    { 132, 132, 132, 132, 132 },
    { 133, 133, 133, 133, 133 },
    { 134, 134, 134, 134, 134 },
    { 135, 135, 135, 135, 135 },
    { 136, 136, 136, 136, 136 },
    { 137, 137, 137, 137, 137 },
    { 138, 138, 138, 138, 138 },
    { 139, 139, 139, 139, 139 },
    { 140, 140, 140, 140, 140 },
    { 141, 141, 141, 141, 141 },
    { 142, 142, 142, 142, 142 },
    { 143, 143, 143, 143, 143 },
    { 144, 144, 144, 144, 144 },
    { 145, 145, 145, 145, 145 },
    { 146, 146, 146, 146, 146 },
    { 147, 147, 147, 147, 147 },
    { 148, 148, 148, 148, 148 },
    { 149, 149, 149, 149, 149 },
    { 150, 150, 150, 150, 150 },
    { 151, 151, 151, 151, 151 },
    { 152, 152, 152, 152, 152 },
    { 153, 153, 153, 153, 153 },
    { 154, 154, 154, 154, 154 },
    { 155, 155, 155, 155, 155 },
    { 156, 156, 156, 156, 156 },
    { 157, 157, 157, 157, 157 },
    { 158, 158, 158, 158, 158 },
    { 159, 159, 159, 159, 159 },
    { 160, 160, 160, 160, 160 },
    { 161, 161, 161, 161, 161 },
    { 162, 162, 162, 162, 162 },
    { 163, 163, 163, 163, 163 },
    { 164, 164, 164, 164, 164 },
    { 165, 165, 165, 165, 165 },
    { 166, 166, 166, 166, 166 },
    { 167, 167, 167, 167, 167 },
    { 168, 168, 168, 168, 168 },
    { 169, 169, 169, 169, 169 },
    { 170, 170, 170, 170, 170 },
    { 171, 171, 171, 171, 171 },
    { 172, 172, 172, 172, 172 },
    { 173, 173, 173, 173, 173 },
    { 174, 174, 174, 174, 174 },
    { 175, 175, 175, 175, 175 },
    { 176, 176, 176, 176, 176 },
    { 177, 177, 177, 177, 177 },
    { 178, 178, 178, 178, 178 },
    { 179, 179, 179, 179, 179 },
    { 180, 180, 180, 180, 180 },
    { 181, 181, 181, 181, 181 },
    { 182, 182, 182, 182, 182 },
    { 183, 183, 183, 183, 183 },
    { 184, 184, 184, 184, 184 },
    { 185, 185, 185, 185, 185 },
    { 186, 186, 186, 186, 186 },
    { 187, 187, 187, 187, 187 },
    { 188, 188, 188, 188, 188 },
    { 189, 189, 189, 189, 189 },
    { 190, 190, 190, 190, 190 },
    { 191, 191, 191, 191, 191 },
    { 192, 192, 192, 192, 192 },
    { 193, 193, 193, 193, 193 },
    { 194, 194, 194, 194, 194 },
    { 195, 195, 195, 195, 195 },
    { 196, 196, 196, 196, 196 },
    { 197, 197, 197, 197, 197 },
    { 198, 198, 198, 198, 198 },
    { 199, 199, 199, 199, 199 },
    { 200, 200, 200, 200, 200 },
    { 201, 201, 201, 201, 201 },
    { 202, 202, 202, 202, 202 },
    { 203, 203, 203, 203, 203 },
    { 204, 204, 204, 204, 204 },
    { 205, 205, 205, 205, 205 },
    { 206, 206, 206, 206, 206 },
    { 207, 207, 207, 207, 207 },
    { 208, 208, 208, 208, 208 },
    { 209, 209, 209, 209, 209 },
    { 210, 210, 210, 210, 210 },
    { 211, 211, 211, 211, 211 },
    { 212, 212, 212, 212, 212 },
    { 213, 213, 213, 213, 213 },
    { 214, 214, 214, 214, 214 },
    { 215, 215, 215, 215, 215 },
    { 216, 216, 216, 216, 216 },
    { 217, 217, 217, 217, 217 },
    { 218, 218, 218, 218, 218 },
    { 219, 219, 219, 219, 219 },
    { 220, 220, 220, 220, 220 },
    { 221, 221, 221, 221, 221 },
    { 222, 222, 222, 222, 222 },
    { 223, 223, 223, 223, 223 },
    { 224, 224, 224, 224, 224 },
    { 225, 225, 225, 225, 225 },
    { 226, 226, 226, 226, 226 },
    { 227, 227, 227, 227, 227 },
    { 228, 228, 228, 228, 228 },
    { 229, 229, 229, 229, 229 },
    { 230, 230, 230, 230, 230 },
    { 231, 231, 231, 231, 231 },
    { 232, 232, 232, 232, 232 },
    { 233, 233, 233, 233, 233 },
    { 234, 234, 234, 234, 234 },
    { 235, 235, 235, 235, 235 },
    { 236, 236, 236, 236, 236 },
    { 237, 237, 237, 237, 237 },
    { 238, 238, 238, 238, 238 },
    { 239, 239, 239, 239, 239 },
    { 240, 240, 240, 240, 240 },
    { 241, 241, 241, 241, 241 },
    { 242, 242, 242, 242, 242 },
    { 243, 243, 243, 243, 243 },
    { 244, 244, 244, 244, 244 },
    { 245, 245, 245, 245, 245 },
    { 246, 246, 246, 246, 246 },
    { 247, 247, 247, 247, 247 },
    { 248, 248, 248, 248, 248 },
    { 249, 249, 249, 249, 249 },
    { 250, 250, 250, 250, 250 },
    { 251, 251, 251, 251, 251 },
    { 252, 252, 252, 252, 252 },
    { 253, 253, 253, 253, 253 },
    { 254, 254, 254, 254, 254 },
    { 255, 255, 255, 255, 255 },
    { 256, 256, 256, 256, 256 },
    { 257, 257, 257, 257, 257 },
    { 258, 258, 258, 258, 258 },
    { 259, 259, 259, 259, 259 },
    { 260, 260, 260, 260, 260 },
    { 261, 261, 261, 261, 261 },
    { 262, 262, 262, 262, 262 },
    { 263, 263, 263, 263, 263 },
    { 264, 264, 264, 264, 264 },
    { 265, 265, 265, 265, 265 },
    { 266, 266, 266, 266, 266 },
    { 267, 267, 267, 267, 267 },
    { 268, 268, 268, 268, 268 },
    { 269, 269, 269, 269, 269 },
    { 270, 270, 270, 270, 270 },
    { 271, 271, 271, 271, 271 },
    { 272, 272, 272, 272, 272 },
    { 273, 273, 273, 273, 273 },
    { 274, 274, 274, 274, 274 },
    { 275, 275, 275, 275, 275 },
    { 276, 276, 276, 276, 276 },
    { 277, 277, 277, 277, 277 },
    { 278, 278, 278, 278, 278 },
    { 279, 279, 279, 279, 279 },
    { 280, 280, 280, 280, 280 },
    { 281, 281, 281, 281, 281 },
    { 282, 282, 282, 282, 282 },
    { 283, 283, 283, 283, 283 },
    { 284, 284, 284, 284, 284 },
    { 285, 285, 285, 285, 285 },
    { 286, 286, 286, 286, 286 },
    { 287, 287, 287, 287, 287 },
    { 288, 288, 288, 288, 288 },
    { 289, 289, 289, 289, 289 },
    { 290, 290, 290, 290, 290 },
    { 291, 291, 291, 291, 291 },
    { 292, 292, 292, 292, 292 },
    { 293, 293, 293, 293, 293 },
    { 294, 294, 294, 294, 294 },
    { 295, 295, 295, 295, 295 },
    { 296, 296, 296, 296, 296 },
    { 297, 297, 297, 297, 297 },
    { 298, 298, 298, 298, 298 },
    { 299, 299, 299, 299, 299 },
    { 300, 300, 300, 300, 300 },
    { 301, 301, 301, 301, 301 },
    { 302, 302, 302, 302, 302 },
    { 303, 303, 303, 303, 303 },
    { 304, 304, 304, 304, 304 },
    { 305, 305, 305, 305, 305 },
    { 306, 306, 306, 306, 306 },
    { 307, 307, 307, 307, 307 },
    { 308, 308, 308, 308, 308 },
    { 309, 309, 309, 309, 309 },
    { 310, 310, 310, 310, 310 },
    { 311, 311, 311, 311, 311 },
    { 312, 312, 312, 312, 312 },
    { 313, 313, 313, 313, 313 },
    { 314, 314, 314, 314, 314 },
    { 315, 315, 315, 315, 315 },
    { 316, 316, 316, 316, 316 },
    { 317, 317, 317, 317, 317 },
    { 318, 318, 318, 318, 318 },
    { 319, 319, 319, 319, 319 },
    { 320, 320, 320, 320, 320 },
    { 321, 321, 321, 321, 321 },
    { 322, 322, 322, 322, 322 },
    { 323, 323, 323, 323, 323 },
    { 324, 324, 324, 324, 324 },
    { 325, 325, 325, 325, 325 },
    { 326, 326, 326, 326, 326 },
    { 327, 327, 327, 327, 327 },
    { 328, 328, 328, 328, 328 },
    { 329, 329, 329, 329, 329 },
    { 330, 330, 330, 330, 330 },
    { 331, 331, 331, 331, 331 },
    { 332, 332, 332, 332, 332 },
    { 333, 333, 333, 333, 333 },
    { 334, 334, 334, 334, 334 },
    { 335, 335, 335, 335, 335 },
    { 336, 336, 336, 336, 336 },
    { 337, 337, 337, 337, 337 },
    { 338, 338, 338, 338, 338 },
    { 339, 339, 339, 339, 339 },
    { 340, 340, 340, 340, 340 },
    { 341, 341, 341, 341, 341 },
    { 342, 342, 342, 342, 342 },
    { 343, 343, 343, 343, 343 },
    { 344, 344, 344, 344, 344 },
    { 345, 345, 345, 345, 345 },
    { 346, 346, 346, 346, 346 },
    { 347, 347, 347, 347, 347 },
    { 348, 348, 348, 348, 348 },
    { 349, 349, 349, 349, 349 },
    { 350, 350, 350, 350, 350 },
    { 351, 351, 351, 351, 351 },
    { 352, 352, 352, 352, 352 },
    { 353, 353, 353, 353, 353 },
    { 354, 354, 354, 354, 354 },
    { 355, 355, 355, 355, 355 },
    { 356, 356, 356, 356, 356 },
    { 357, 357, 357, 357, 357 },
    { 358, 358, 358, 358, 358 },
    { 359, 359, 359, 359, 359 },
    { 360, 360, 360, 360, 360 },
    { 361, 361, 361, 361, 361 },
    { 362, 362, 362, 362, 362 },
    { 363, 363, 363, 363, 363 },
    { 364, 364, 364, 364, 364 },
    { 365, 365, 365, 365, 365 },
    { 366, 366, 366, 366, 366 },
    { 367, 367, 367, 367, 367 },
    { 368, 368, 368, 368, 368 },
    { 369, 369, 369, 369, 369 },
    { 370, 370, 370, 370, 370 },
    { 371, 371, 371, 371, 371 },
    { 372, 372, 372, 372, 372 },
    { 373, 373, 373, 373, 373 },
    { 374, 374, 374, 374, 374 },
    { 375, 375, 375, 375, 375 },
    { 376, 376, 376, 376, 376 },
    { 377, 377, 377, 377, 377 },
    { 378, 378, 378, 378, 378 },
    { 379, 379, 379, 379, 379 },
    { 380, 380, 380, 380, 380 },
    { 381, 381, 381, 381, 381 },
    { 382, 382, 382, 382, 382 },
    { 383, 383, 383, 383, 383 },
    { 384, 384, 384, 384, 384 },
    { 385, 385, 385, 385, 385 },
    { 386, 386, 386, 386, 386 },
    { 387, 387, 387, 387, 387 },
    { 388, 388, 388, 388, 388 },
    { 389, 389, 389, 389, 389 },
    { 390, 390, 390, 390, 390 },
    { 391, 391, 391, 391, 391 },
    { 392, 392, 392, 392, 392 },
    { 393, 393, 393, 393, 393 },
    { 394, 394, 394, 394, 394 },
    { 395, 395, 395, 395, 395 },
    { 396, 396, 396, 396, 396 },
    { 397, 397, 397, 397, 397 },
    { 398, 398, 398, 398, 398 },
    { 399, 399, 399, 399, 399 },
    { 400, 400, 400, 400, 400 },
    { 401, 401, 401, 401, 401 },
    { 402, 402, 402, 402, 402 },
    { 403, 403, 403, 403, 403 },
    { 404, 404, 404, 404, 404 },
    { 405, 405, 405, 405, 405 },
    { 406, 406, 406, 406, 406 },
    { 407, 407, 407, 407, 407 },
    { 408, 408, 408, 408, 408 },
    { 409, 409, 409, 409, 409 },
    { 410, 410, 410, 410, 410 },
    { 411, 411, 411, 411, 411 },
    { 412, 412, 412, 412, 412 },
    { 413, 413, 413, 413, 413 },
    { 414, 414, 414, 414, 414 },
};

/* .data, defined at the end */
extern s16 DAT_022074C0[];
extern char DAT_022074C4[];
extern char DAT_022074D4[];
extern char DAT_022074E4[];
extern char DAT_022074F4[];
extern char DAT_02207504[];
extern char DAT_02207514[];

/* .bss 0x0221A950. The variables up to 0x0221A9B4 have a start value: they stand first, sorted by size, and the ROM reaches
 * them through the start of the section (021FED78: 0x0221A9B4 as 0x0221A950 + 0x64). Their order inside one size fits the
 * ROM, it is not proven to be the original's. The arrays behind have no value, last defined = first in memory */
u8 DAT_0221A950 = 0;        /* the sprites' time runs */
s16 DAT_0221A956 = 0;       /* tiles used, first screen */
s16 DAT_0221A958 = 0;       /* tiles used, second screen */
s16 DAT_0221A954 = 0;       /* tiles there are, second screen */
s16 DAT_0221A952 = 0;       /* tiles there are, first screen */
s32 DAT_0221A95C[2] = { 0 }; /* 8 bytes that nothing in the ROM reads: only the place shows them. UNDECIDABLE: their type */
Actor *DAT_0221A978[5] = { 0 };
void *DAT_0221A98C[5] = { 0 };
Actor *DAT_0221A964[5] = { 0 };
void *DAT_0221A9A0[5] = { 0 };
u32 DAT_0221A9B4[10] = { 0 }; /* five pairs: offset in the file, size */
s8 DAT_02227A54[0x1a0];
s8 DAT_022278B4[0x1a0];
s8 DAT_02227714[0x1a0];
s8 DAT_02227574[0x1a0];
u8 DAT_022273D4[0x1a0];
u8 DAT_02227234[0x1a0];
s8 DAT_02227094[0x1a0];
CellAnm DAT_0221E868[0x19f];
CharData *DAT_0221E1EC[0x19f];
CellBank *DAT_0221DB70[0x19f];
void *DAT_0221D4F4[0x19f];
AnmBank *DAT_0221CE78[0x19f];
Anim021FC7D0 *DAT_0221C7FC[0x19f];
void *DAT_0221C180[0x19f];
PaletteData *DAT_0221BB04[0x19f];
void *DAT_0221B488[0x19f];
void *DAT_0221AE0C[0x19f];
Actor DAT_0221AC18[5];
Actor DAT_0221AA24[5];
u32 DAT_0221A9DC[0x12]; /* FSFile */

static inline void Free021FD65C(void *p)
{
    if (p != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_0218EA0C, p);
}

/* 0x021FC2A8 */
void func_ov01_021FC2A8(void)
{
    s32 k;
    Actor *pa;
    Actor *pc;

    __builtin__clear(DAT_0221AA24, 0x1f4);
    __builtin__clear(DAT_0221AC18, 0x1f4);
    pa = DAT_0221AA24;
    pc = DAT_0221AC18;
    for (k = 0; k < 5; k++) {
        DAT_0221A964[k] = pa;
        DAT_0221A978[k] = pc;
        pa++;
        pc++;
    }
    __builtin__clear(DAT_0221B488, 0x67c);
    __builtin__clear(DAT_0221C180, 0x67c);
    __builtin__clear(DAT_0221AE0C, 0x67c);
    __builtin__clear(DAT_0221D4F4, 0x67c);
    __builtin__clear(DAT_0221E1EC, 0x67c);
    __builtin__clear(DAT_0221BB04, 0x67c);
    __builtin__clear(DAT_0221DB70, 0x67c);
    __builtin__clear(DAT_0221CE78, 0x67c);
    __builtin__clear(DAT_0221E868, 0x882c);
    sub_0201a154(DAT_022273D4, 0, 0x19f);
    sub_0201a154(DAT_02227234, 0, 0x19f);
    sub_0201a154(DAT_02227714, 0, 0x19f);
    sub_0201a154(DAT_02227094, 0, 0x19f);
    sub_0201a154(DAT_022278B4, 0, 0x19f);
    sub_0201a154(DAT_02227574, 0, 0x19f);
    __builtin__clear(DAT_0221C7FC, 0x67c);
    sub_0201a154(DAT_02227A54, 0, 0x19f);
    __builtin__clear(DAT_0221A98C, 0x14);
    __builtin__clear(DAT_0221A9A0, 0x14);
    DAT_0221A950 = 1;
    DAT_0221A956 = 0;
    DAT_0221A958 = 0;
}

/* 0x021FC63C */
void func_ov01_021FC63C(s32 param_1, s32 param_2)
{
    u8 *p;

    func_ov01_021FC2A8();
    if (param_1 != -1) {
        p = sub_02082320(func_ov01_021FDB20, 0x122);
        *(u32 *)(p + 0x10) = 0;
        DAT_0221A952 = param_1;
        if (param_1 == 0) {
            DAT_0221A952 = 0x300;
        }
        DAT_022074C0[0] = sub_0204b8e4(4, DAT_0221A952);
        sub_0207a6a4(0, 0x130, 0xc0, 0xf, 0, 0x80);
        sub_0207a6a4(2, 0x130, 0xc0, 0xf, 0, 0x81);
        sub_0207a6a4(4, 0x130, 0xc0, 0xf, 0, 0x82);
    }
    if (param_2 != -1) {
        p = sub_02082320(func_ov01_021FE0DC, 0x122);
        *(u32 *)(p + 0x10) = 0;
        DAT_0221A954 = param_2;
        if (param_2 == 0) {
            DAT_0221A954 = 0x300;
        }
        DAT_022074C0[1] = sub_0204b90c(4, DAT_0221A954);
        sub_0207a7f0(0, 0x130, 0xc0, 0xf, 0, 0x80);
        sub_0207a7f0(2, 0x130, 0xc0, 0xf, 0, 0x81);
        sub_0207a7f0(4, 0x130, 0xc0, 0xf, 0, 0x82);
    }
}

/* 0x021FC7D0 */
void sub_021fc7d0(u16 id, s32 x, s32 y, u16 variant, u32 slot, s32 spawn, u8 fixed, u8 sprite, s32 sub)
{
    Actor *e;
    Sprite021FC7D0 *spr;

    if (slot >= 5) {
        return;
    }
    if (sub != 0) {
        e = &DAT_0221AC18[slot];
    } else {
        e = &DAT_0221AA24[slot];
    }

    if (!(e->flags & 1) || e->id != id) {
        if (sub == 0) {
            func_ov01_021FD258(slot, 0);
        } else {
            func_ov01_021FD258(slot, 0x40);
        }
        e->id = id;
        e->seq = 0;
        e->flags |= 0x11;
        func_ov01_021FED78(DAT_022074C4, id * 5);
        func_ov01_021FD394(id);
        func_ov01_021FD414(id);
        func_ov01_021FD478(id);
        if (sub == 0) {
            func_ov01_021FD590(id, variant, 0);
            func_ov01_021FEE0C();
            e->charBase = func_ov01_021FE7C8((DAT_0221C7FC[data_02200ACC[e->id].anim]->tileBytes << 15) >> 16);
            if (e->charBase == 0xffff) {
                func_ov01_021FD258(slot, 0);
                return;
            }
        } else {
            func_ov01_021FD590(id, variant, 0x40);
            func_ov01_021FEE0C();
            e->charBase = func_ov01_021FE808((DAT_0221C7FC[data_02200ACC[e->id].anim]->tileBytes << 15) >> 16);
            if (e->charBase == 0xffff) {
                func_ov01_021FD258(slot, 0x40);
                return;
            }
        }
    }

    e->slot = slot;
    e->priority = 2;
    if (x == -1 && y == -1) {
        if (DAT_0218A98C != 0) {
            e->x = DAT_0218A98C[spawn].x;
            e->y = DAT_0218A98C[spawn].y - 0x60;
        } else if (DAT_0218A90C != 0) {
            e->x = DAT_0218A90C[spawn].x;
            e->y = DAT_0218A90C[spawn].y - 0x60;
        } else {
            e->x = 0;
            e->y = 0;
        }
    } else if (y == -1) {
        if (DAT_0218A98C != 0) {
            e->x = x;
            e->y = DAT_0218A98C[spawn].y - 0x60;
        } else if (DAT_0218A90C != 0) {
            e->x = x;
            e->y = DAT_0218A90C[spawn].y - 0x60;
        } else {
            e->x = x;
            e->y = 0;
        }
    } else if (x == -1) {
        if (DAT_0218A98C != 0) {
            e->x = DAT_0218A98C[spawn].x;
            e->y = y;
        } else if (DAT_0218A90C != 0) {
            e->x = DAT_0218A90C[spawn].x;
            e->y = y;
        } else {
            e->x = 0;
            e->y = y;
        }
    } else {
        e->x = x;
        e->y = y - 0x60;
    }

    if (fixed != 0) {
        e->time = 0;
    } else {
        e->time = slot * 3;
    }
    e->loopCount = 0;
    e->loopMax = -1;
    e->finished = 0;
    e->chars = DAT_0221E1EC[data_02200ACC[e->id].cell];
    e->anm = DAT_0221C7FC[data_02200ACC[e->id].anim];
    e->frames = e->anm->frames;
    e->unk18 = e->anm->unk4;
    e->unk1a = e->anm->unk6;
    e->unk1c = e->anm->unk8;
    e->unk1e = e->anm->unkA;
    e->spawn = spawn;
    e->cellBank = DAT_0221DB70[data_02200ACC[e->id].palette];
    e->paletteData = DAT_0221BB04[data_02200ACC[e->id].screen];
    e->anim = &DAT_0221E868[data_02200ACC[e->id].bank];
    e->anmBank = DAT_0221CE78[data_02200ACC[e->id].bank];

    switch (e->chars->size) {
    case 0x10:
        e->charScale = 0x20;
        break;
    case 0x100010:
        e->charScale = 0x40;
        break;
    case 0x200010:
        e->charScale = 0x80;
        break;
    case 0x300010:
        e->charScale = 0x100;
        break;
    }

    e->shadow = 0xffff;
    if (sprite != 0) {
        e->shadow = 0x7f - slot;
        if (sub == 0) {
            sub_0207a6a4(e->anm->kind, 0, 0, 0xf, 0, e->shadow);
            spr = sub_0207c2f4(e->shadow);
        } else {
            sub_0207a7f0(e->anm->kind, 0, 0, 0xf, 0, e->shadow);
            spr = sub_0207c338(e->shadow);
        }
        spr->unk1c = 2;
        spr->unk1d = 9;
    }
    e->cell = func_ov01_021FDA1C(e);
    e->shownCell = -1;
    e->frame = 0;
    e->palette = variant;
}

/* 0x021FCD24 */
void func_021FCD24(u16 param_1, s32 param_2, s32 param_3, s16 param_4, u32 param_5, u16 param_6,
                        u8 param_7, u8 param_8, u32 param_9, u16 param_10, u8 param_11, u8 param_12)
{
    u8 *iVar1;
    Actor *iVar3;

    if (param_5 >= 5) {
        return;
    }
    if (param_12 == 0) {
        if (DAT_0221A98C[param_5] != 0) {
            sub_020823d8(DAT_0221A98C[param_5]);
            DAT_0221A98C[param_5] = 0;
        }
        iVar3 = DAT_0221AA24 + param_5;
        if ((iVar3->flags & 1) == 0 || iVar3->id != param_1) {
            func_ov01_021FD258(param_5, 0);
        }
        iVar1 = sub_02082320(func_ov01_021FD050, param_10);
        *(u32 *)(iVar1 + 0x10) = 0;
        DAT_0221A98C[param_5] = iVar1;
    } else {
        if (DAT_0221A9A0[param_5] != 0) {
            sub_020823d8(DAT_0221A9A0[param_5]);
            DAT_0221A9A0[param_5] = 0;
        }
        iVar3 = DAT_0221AC18 + param_5;
        if ((iVar3->flags & 1) == 0 || iVar3->id != param_1) {
            func_ov01_021FD258(param_5, 0x40);
        }
        iVar1 = sub_02082320(func_ov01_021FD060, param_10);
        *(u32 *)(iVar1 + 0x10) = 0;
        DAT_0221A9A0[param_5] = iVar1;
    }
    *(u16 *)(iVar1 + 0x24) = 0xFFFF;
    *(u16 *)(iVar1 + 0x26) = 0;
    *(u16 *)(iVar1 + 0x28) = param_1;
    *(u16 *)(iVar1 + 0x2a) = param_2;
    *(u16 *)(iVar1 + 0x2c) = param_3;
    *(u16 *)(iVar1 + 0x2e) = param_4;
    *(u32 *)(iVar1 + 0x1c) = param_5;
    *(u16 *)(iVar1 + 0x30) = param_6;
    *(u8 *)(iVar1 + 0x32) = param_7;
    *(u8 *)(iVar1 + 0x33) = param_8;
    *(u32 *)(iVar1 + 0x20) = param_9;
    if (param_12 != 0) {
        *(u8 *)(iVar1 + 0x34) = param_11;
    }
}

/* 0x021FCEA0 */
void func_ov01_021FCEA0(s32 param_1)
{
    u8 *p;

    p = sub_0208245c();
    switch (*(u16 *)(p + 0x24)) {
    case 0xFFFF:
        *(u16 *)(p + 0x24) = 0;
        return;
    case 0:
        *(s16 *)(p + 0x26) = *(s16 *)(p + 0x26) + 1;
        if (*(s32 *)(p + 0x20) > *(s16 *)(p + 0x26)) {
            return;
        }
        *(s16 *)(p + 0x26) = 0;
        *(u16 *)(p + 0x24) = *(u16 *)(p + 0x24) + 1;
        return;
    case 1:
        if (param_1 == 0) {
            sub_021fc7d0(*(u16 *)(p + 0x28), *(s16 *)(p + 0x2a), *(s16 *)(p + 0x2c), *(u16 *)(p + 0x2e),
                         *(u32 *)(p + 0x1c), *(u16 *)(p + 0x30), *(u8 *)(p + 0x32), *(u8 *)(p + 0x33), 0);
            sub_021fd8f4(*(u32 *)(p + 0x1c), 0x10, 0);
        } else {
            sub_021fc7d0(*(u16 *)(p + 0x28), *(s16 *)(p + 0x2a), *(s16 *)(p + 0x2c), *(u16 *)(p + 0x2e),
                         *(u32 *)(p + 0x1c), *(u16 *)(p + 0x30), *(u8 *)(p + 0x32), *(u8 *)(p + 0x33), 0x40);
            if (*(u8 *)(p + 0x34) != 0) {
                sub_021fd8f4(*(u32 *)(p + 0x1c), 0x10, 0x40);
            }
        }
        *(u16 *)(p + 0x24) = *(u16 *)(p + 0x24) + 1;
        return;
    case 2:
        if (param_1 == 0) {
            sub_020823d8(DAT_0221A98C[*(u32 *)(p + 0x1c)]);
            DAT_0221A98C[*(u32 *)(p + 0x1c)] = 0;
        } else {
            sub_020823d8(DAT_0221A9A0[*(u32 *)(p + 0x1c)]);
            DAT_0221A9A0[*(u32 *)(p + 0x1c)] = 0;
        }
        return;
    }
}

/* 0x021FD050 */
void func_ov01_021FD050(void)
{
    func_ov01_021FCEA0(0);
}

/* 0x021FD060 */
void func_ov01_021FD060(void)
{
    func_ov01_021FCEA0(0x40);
}

/* 0x021FD070 */
void func_ov01_021FD070(s32 flag)
{
    s32 i = 0;
    if (flag == 0) {
        do {
            func_ov01_021FD258(i, 0);
            i++;
        } while (i < 5);
        return;
    }
    do {
        func_ov01_021FD258(i, 0x40);
        i++;
    } while (i < 5);
}

/* 0x021FD0C0 */
void func_ov01_021FD0C0(u32 param_1, s32 param_2)
{
    s32 i;
    Actor * p;
    u8 * q;
    Actor * p2;
    u8 * q2;
    u16 uVar1;

    if (param_2 == 0) {
        i = 0;
        p = DAT_0221AA24;
        q = DAT_022273D4;
        do {
            if (((p->flags & 1) != 0) && (p->charBase > param_1)) {
                uVar1 = func_ov01_021FE7C8((s32)((u32)p->anm->tileBytes << 0xf) >> 0x10);
                p->charBase = uVar1;
                *q = 1;
            }
            i = i + 1;
            p = p + 1;
            q = q + 1;
        } while (i < 5);
        return;
    }
    i = 0;
    p2 = DAT_0221AC18;
    q2 = DAT_02227234;
    do {
        if (((p2->flags & 1) != 0) && (p2->charBase > param_1)) {
            uVar1 = func_ov01_021FE808((s32)((u32)p2->anm->tileBytes << 0xf) >> 0x10);
            p2->charBase = uVar1;
            *q2 = 1;
        }
        i = i + 1;
        p2 = p2 + 1;
        q2 = q2 + 1;
    } while (i < 5);
}

/* 0x021FD194 */
void func_ov01_021FD194(void)
{
    sub_0208244c(0x122);
    if (DAT_022074C0[0] >= 0) {
        sub_0204b934(4, (u16)DAT_022074C0[0]);
        DAT_022074C0[0] = -1;
    }
    DAT_0221A956 = 0;
    DAT_0221A952 = 0;
    if (DAT_022074C0[1] >= 0) {
        sub_0204b99c(4, (u16)DAT_022074C0[1]);
        DAT_022074C0[1] = -1;
    }
    DAT_0221A958 = 0;
    DAT_0221A954 = 0;
    sub_0207ad14(0x80);
    sub_0207ad14(0x81);
    sub_0207ad14(0x82);
    sub_0207ac54(0x80);
    sub_0207ac54(0x81);
    sub_0207ac54(0x82);
}

/* 0x021FD258 */
void func_ov01_021FD258(u32 param_1, s32 param_2)
{
    Actor *iVar1;

    if (param_2 == 0) {
        if (param_1 >= 5) {
            return;
        }
        iVar1 = DAT_0221AA24 + param_1;
        if ((iVar1->flags & 1) != 0) {
            if (iVar1->charBase != 0xffff) {
                func_ov01_021FE7F0((s16)iVar1->charBase);
            }
            func_ov01_021FD0C0(iVar1->charBase, 0);
            func_ov01_021FD65C(iVar1->id);
            sub_0207ac54(iVar1->shadow);
            sub_0201a154(iVar1, 0, 100);
        }
        if (DAT_0221A98C[param_1] == 0) {
            return;
        }
        sub_020823d8(DAT_0221A98C[param_1]);
        DAT_0221A98C[param_1] = 0;
        return;
    }
    if (param_1 >= 5) {
        return;
    }
    iVar1 = DAT_0221AC18 + param_1;
    if ((iVar1->flags & 1) != 0) {
        if (iVar1->charBase != 0xffff) {
            func_ov01_021FE830((s16)iVar1->charBase);
        }
        func_ov01_021FD0C0(iVar1->charBase, 0x40);
        func_ov01_021FD65C(iVar1->id);
        sub_0207ad14(iVar1->shadow);
        sub_0201a154(iVar1, 0, 100);
    }
    if (DAT_0221A9A0[param_1] == 0) {
        return;
    }
    sub_020823d8(DAT_0221A9A0[param_1]);
    DAT_0221A9A0[param_1] = 0;
}

/* 0x021FD394 */
void func_ov01_021FD394(s32 param_1)
{
    u32 uVar2;

    uVar2 = data_02200ACC[param_1].cell;
    if (DAT_0221E1EC[uVar2] == 0 && DAT_02227714[uVar2] == 0) {
        func_ov01_021FEEB8(&DAT_0221B488[uVar2], DAT_022074D4, 1);
        sub_020c7a10(DAT_0221B488[uVar2], &DAT_0221E1EC[uVar2]);
    }
    DAT_02227714[uVar2] = DAT_02227714[uVar2] + 1;
}

/* 0x021FD414 */
void func_ov01_021FD414(s32 i)
{
    u32 k = data_02200ACC[i].anim;
    Anim021FC7D0 *v = DAT_0221C7FC[k];
    s32 c;
    if (v == 0) {
        c = *(s8 *)(DAT_02227A54 + k);
        if (c == 0) {
            func_ov01_021FEEB8((void **)&DAT_0221C7FC[k], DAT_022074E4, 0);
        }
    }
    *(s8 *)(DAT_02227A54 + k) = *(s8 *)(DAT_02227A54 + k) + 1;
}

/* 0x021FD478 */
void func_ov01_021FD478(s32 param_1)
{
    u32 uVar2;
    u32 uVar3;
    CellBank *iVar1;
    AnmBank *bank;

    uVar2 = data_02200ACC[param_1].palette;
    uVar3 = data_02200ACC[param_1].bank;
    iVar1 = DAT_0221DB70[uVar2];
    if (iVar1 == 0 && DAT_022278B4[uVar2] == 0) {
        func_ov01_021FEEB8(&DAT_0221AE0C[uVar2], DAT_022074F4, 3);
        sub_020c791c(DAT_0221AE0C[uVar2], &DAT_0221DB70[uVar2]);
    }
    bank = DAT_0221CE78[uVar3];
    DAT_022278B4[uVar2] = DAT_022278B4[uVar2] + 1;
    if (bank == 0 && DAT_02227574[uVar3] == 0) {
        func_ov01_021FEEB8(&DAT_0221D4F4[uVar3], DAT_02207504, 4);
        sub_020c77e8(DAT_0221D4F4[uVar3], &DAT_0221CE78[uVar3]);
        sub_020c80cc(&DAT_0221E868[uVar3], DAT_0221CE78[uVar3]->seqs, DAT_0221DB70[uVar2]);
    }
    DAT_02227574[uVar3] = DAT_02227574[uVar3] + 1;
}

/* 0x021FD590 */
void func_ov01_021FD590(s32 param_1, s32 param_2, s32 param_3)
{
    u32 uVar2;
    PaletteData *iVar1;

    uVar2 = data_02200ACC[param_1].screen;
    iVar1 = DAT_0221BB04[uVar2];
    if (iVar1 == 0 && DAT_02227094[uVar2] == 0) {
        func_ov01_021FEEB8(&DAT_0221C180[uVar2], DAT_02207514, 2);
        sub_020c7ad0(DAT_0221C180[uVar2], &DAT_0221BB04[uVar2]);
    }
    if (param_3 == 0) {
        sub_0204cba0(param_2 * 0x100 + 0xa00, 0x100,
                     DAT_0221BB04[uVar2]->raw);
    } else {
        sub_0204cbb4(param_2 * 0x100 + 0xa00, 0x100,
                     DAT_0221BB04[uVar2]->raw);
    }
    DAT_02227094[uVar2] = DAT_02227094[uVar2] + 1;
}

/* 0x021FD65C */
void func_ov01_021FD65C(u32 a0)
{
    u32 i1;
    u32 i2;
    u32 i3;
    u32 i4;
    u32 i5;
    void *p;

    i1 = data_02200ACC[a0].cell;
    i2 = data_02200ACC[a0].palette;
    i3 = data_02200ACC[a0].bank;
    i5 = data_02200ACC[a0].anim;
    i4 = data_02200ACC[a0].screen;

    DAT_02227714[i1] = DAT_02227714[i1] - 1;
    if (DAT_02227714[i1] <= 0) {
        DAT_02227714[i1] = 0;
        p = DAT_0221B488[i1];
        if (p != 0) {
            Free021FD65C(p);
            DAT_0221B488[i1] = 0;
            DAT_0221E1EC[i1] = 0;
        }
    }

    DAT_022278B4[i2] = DAT_022278B4[i2] - 1;
    if (DAT_022278B4[i2] <= 0) {
        DAT_022278B4[i2] = 0;
        p = DAT_0221AE0C[i2];
        if (p != 0) {
            Free021FD65C(p);
            DAT_0221AE0C[i2] = 0;
            DAT_0221DB70[i2] = 0;
        }
    }

    DAT_02227574[i3] = DAT_02227574[i3] - 1;
    if (DAT_02227574[i3] <= 0) {
        DAT_02227574[i3] = 0;
        p = DAT_0221D4F4[i3];
        if (p != 0) {
            Free021FD65C(p);
            DAT_0221D4F4[i3] = 0;
            DAT_0221CE78[i3] = 0;
        }
    }

    DAT_02227A54[i5] = DAT_02227A54[i5] - 1;
    if (DAT_02227A54[i5] <= 0) {
        DAT_02227A54[i5] = 0;
        p = DAT_0221C7FC[i5];
        if (p != 0) {
            Free021FD65C(p);
            DAT_0221C7FC[i5] = 0;
        }
    }

    DAT_02227094[i4] = DAT_02227094[i4] - 1;
    if (DAT_02227094[i4] <= 0) {
        DAT_02227094[i4] = 0;
        p = DAT_0221C180[i4];
        if (p != 0) {
            Free021FD65C(p);
            DAT_0221C180[i4] = 0;
            DAT_0221BB04[i4] = 0;
        }
    }
}

/* 0x021FD8BC */
void func_ov01_021FD8BC(u32 idx, u32 bits, s32 sel)
{
    Actor *base;
    Actor *e;
    u32 f;

    if (idx >= 5) {
        return;
    }
    if (sel != 0) {
        base = DAT_0221AC18;
    } else {
        base = DAT_0221AA24;
    }
    e = base + idx;
    f = e->flags;
    if (f & 1) {
        e->flags = f | bits;
    }
}

/* 0x021FD8F4 */
void sub_021fd8f4(u32 param_1, u32 param_2, s32 param_3)
{
    Actor *iVar2;
    u32 uVar1;

    if (param_1 >= 5) {
        return;
    }
    iVar2 = (param_3 != 0) ? DAT_0221AC18 : DAT_0221AA24;
    iVar2 = iVar2 + param_1;
    uVar1 = iVar2->flags;
    if ((uVar1 & 1) != 0) {
        iVar2->flags = uVar1 & ~param_2;
    }
}

/* 0x021FD930 */
Actor *func_ov01_021FD930(u32 idx, s32 sel)
{
    if (idx >= 5) {
        return 0;
    }
    if (sel == 0) {
        if (DAT_0221AA24[idx].flags & 1) {
            return DAT_0221AA24 + idx;
        }
        return 0;
    }
    if (DAT_0221AC18[idx].flags & 1) {
        return DAT_0221AC18 + idx;
    }
    return 0;
}

/* 0x021FD994 */
void func_ov01_021FD994(u32 idx, u16 a, s16 b, s32 sel)
{
    Actor *base;
    Actor *e;

    if (idx >= 5) {
        return;
    }
    if (sel != 0) {
        base = DAT_0221AC18;
    } else {
        base = DAT_0221AA24;
    }
    e = base + idx;
    e->seq = a;
    e->time = 0;
    e->loopMax = b;
    e->loopCount = 0;
    e->finished = 0;
}

/* 0x021FD9D4 */
void func_ov01_021FD9D4(u8 **pp, u32 n)
{
    u32 cnt;
    if (n == 0) {
        return;
    }
    cnt = 0;
    for (;;) {
        if (cnt == n) {
            return;
        }
        if (*(u16 *)(*pp + 2) == 0xFFFF) {
            cnt = (u16)(cnt + 1);
        }
        *pp = *pp + 4;
    }
}

/* 0x021FDA1C */
s32 func_ov01_021FDA1C(Actor *param_1)
{
    u8 *local_10;
    s16 sVar1;
    u32 uVar2;
    u32 uVar3;
    u32 uVar4;

    local_10 = param_1->frames;
    sVar1 = param_1->time;
    func_ov01_021FD9D4(&local_10, param_1->seq);
    uVar3 = 0;
    uVar4 = 0;
    for (;;) {
        uVar2 = *(u16 *)((u8 *)local_10 + uVar3 * 4 + 2);
        if (uVar2 == 0xffff) {
            return -1;
        }
        uVar4 = (uVar4 + uVar2) & 0xffff;
        if (sVar1 <= (s32)uVar4) {
            param_1->frame = uVar3;
            return *(s16 *)((u8 *)local_10 + uVar3 * 4);
        }
        uVar3 = (uVar3 + 1) & 0xffff;
    }
}

/* 0x021FDAA0 */
void func_ov01_021FDAA0(u32 a, s32 b, s32 c)
{
    if (c == 0) {
        if (b != 0) {
            DAT_0221AA24[a].flags |= 0x20;
        } else {
            DAT_0221AA24[a].flags &= ~0x20;
        }
    } else {
        if (b != 0) {
            DAT_0221AC18[a].flags |= 0x20;
        } else {
            DAT_0221AC18[a].flags &= ~0x20;
        }
    }
}

/* 0x021FDB20 */
void func_ov01_021FDB20(void)
{
    Request req = { 0 };
    OamAttr oam;
    OamAttr pos;
    s32 i;
    s32 j;

    func_ov01_021FE670();
    for (i = 0; i < 5; i++) {
        Actor *spr = DAT_0221A964[i];
        Cell *cell;
        const void *seq;
        u8 *data;
        s16 x;
        s16 y;

        if (!(spr->flags & 1)) {
            continue;
        }
        if (DAT_0221A950 != 0) {
            spr->time++;
        }
        spr->finished = 0;
        x = spr->x - data_ov02_0218A870.unk0.h.hi;
        y = spr->y - data_ov02_0218A870.unk8.h.hi;
        if (spr->shadow != 0xffff) {
            sub_0207c37c(spr->shadow, x, y + 0x60);
            if (spr->flags & 0x10) {
                sub_0207c21c(spr->shadow, 0x10);
            } else {
                sub_0207c284(spr->shadow, 0x10);
            }
            if (spr->flags & 0x20) {
                sub_0207d4b0(spr->shadow);
            } else {
                sub_0207d518(spr->shadow);
            }
        }
        if (spr->flags & 0x10) {
            continue;
        }

        data = spr->chars->data;
        spr->cell = func_ov01_021FDA1C(spr);
        if (spr->cell == -1) {
            spr->loopCount++;
            if (spr->loopMax == -1) {
                spr->loopCount = 0;
                spr->time = 0;
                spr->frame = 0;
                spr->cell = func_ov01_021FDA1C(spr);
            } else if (spr->loopCount >= spr->loopMax) {
                spr->time--;
                spr->frame = 0;
                spr->cell = func_ov01_021FDA1C(spr);
                spr->finished = 1;
            } else {
                spr->time = 0;
                spr->frame = 0;
                spr->cell = func_ov01_021FDA1C(spr);
            }
        }

        cell = spr->cellBank->cells;
        if (spr->cell != spr->shownCell || DAT_022273D4[spr->slot] != 0) {
            req.src = data + spr->cell * spr->anm->tileBytes * 64;
            req.dst = (spr->charBase + DAT_022074C0[0]) * 128 + 0x6400000;
            req.size = spr->anm->tileBytes * 64;
            sub_02049f5c(&req);
            DAT_022273D4[spr->slot] = 0;
        }
        seq = sub_020c7658(spr->anmBank, spr->seq);
        if (seq == 0) {
            seq = sub_020c7658(spr->anmBank, 0);
        }
        sub_020c80b0(spr->anim, seq);
        sub_020c8088(spr->anim, spr->frame);

        for (j = cell->numOams - 1; j >= 0; j--) {
            s32 w;
            s32 h;
            s16 dx;
            s16 dy;
            s32 left;
            s32 top;
            CellOam *src;

            pos.h.attr0 = spr->anim->cell->oams[(u16)j].attr0;
            pos.h.attr1 = spr->anim->cell->oams[(u16)j].attr1;
            pos.h.attr2 = spr->anim->cell->oams[(u16)j].attr2;
            src = &cell->oams[(u16)j];
            oam.h.attr0 = src->attr0;
            oam.h.attr1 = src->attr1;
            oam.h.attr2 = src->attr2;

            dx = oam.f.x - (oam.f.x >= 0x100 ? 0x200 : 0);
            dy = oam.f.y - (oam.f.y >= 0x80 ? 0x100 : 0);
            switch (oam.w.attr01 & 0xC000C000) {
            case 0x00000000:
                w = 8;
                h = 8;
                break;
            case 0x40000000:
                w = 0x10;
                h = 0x10;
                break;
            case 0x80000000:
                w = 0x20;
                h = 0x20;
                break;
            case 0xC0000000:
                w = 0x40;
                h = 0x40;
                break;
            case 0x00004000:
                w = 0x10;
                h = 8;
                break;
            case 0x40004000:
                w = 0x20;
                h = 8;
                break;
            case 0x80004000:
                w = 0x20;
                h = 0x10;
                break;
            case 0xC0004000:
                w = 0x40;
                h = 0x20;
                break;
            case 0x00008000:
                w = 8;
                h = 0x10;
                break;
            case 0x40008000:
                w = 8;
                h = 0x20;
                break;
            case 0x80008000:
                w = 0x10;
                h = 0x20;
                break;
            case 0xC0008000:
                w = 0x20;
                h = 0x40;
                break;
            }

            left = x + dx;
            if (left >= 0x100 || w + left <= 0) {
                continue;
            }
            top = y + dy;
            if (top >= 0xC0 || h + top <= 0) {
                continue;
            }

            oam.f.x = x + pos.f.x;
            oam.f.y = y + pos.f.y;
            oam.f.charNo = (oam.f.charNo * spr->charScale) >> 7;
            oam.f.charNo = spr->charBase + DAT_022074C0[0] + oam.f.charNo;
            oam.f.cParam = spr->palette;
            oam.f.priority = spr->priority;
            if (spr->flags & 0x20) {
                oam.f.objMode = 1;
            } else {
                oam.f.objMode = 0;
            }
            sub_020752f8(&oam, 8);
        }
        spr->shownCell = spr->cell;
    }
}

/* 0x021FE0DC */
void func_ov01_021FE0DC(void)
{
    Request req = { 0 };
    OamAttr oam;
    OamAttr pos;
    s32 i;
    s32 j;

    func_ov01_021FE71C();
    for (i = 0; i < 5; i++) {
        Actor *spr = DAT_0221A978[i];
        Cell *cell;
        const void *seq;
        u8 *data;
        s16 x;
        s16 y;

        if (!(spr->flags & 1)) {
            continue;
        }
        if (DAT_0221A950 != 0) {
            spr->time++;
        }
        spr->finished = 0;
        x = spr->x;
        y = spr->y;
        if (spr->shadow != 0xffff) {
            sub_0207c3c8(spr->shadow, x, y + 0x60);
            if (spr->flags & 0x10) {
                sub_0207c250(spr->shadow, 0x10);
            } else {
                sub_0207c2bc(spr->shadow, 0x10);
            }
            if (spr->flags & 0x20) {
                sub_0207d4b0(spr->shadow);
            } else {
                sub_0207d518(spr->shadow);
            }
        }
        if (spr->flags & 0x10) {
            continue;
        }

        data = spr->chars->data;
        spr->cell = func_ov01_021FDA1C(spr);
        if (spr->cell == -1) {
            spr->loopCount++;
            if (spr->loopMax == -1) {
                spr->loopCount = 0;
                spr->time = 0;
                spr->frame = 0;
                spr->cell = func_ov01_021FDA1C(spr);
            } else if (spr->loopCount >= spr->loopMax) {
                spr->time--;
                spr->frame = 0;
                spr->cell = func_ov01_021FDA1C(spr);
                spr->finished = 1;
            } else {
                spr->time = 0;
                spr->frame = 0;
                spr->cell = func_ov01_021FDA1C(spr);
            }
        }

        cell = spr->cellBank->cells;
        if (spr->cell != spr->shownCell || DAT_02227234[spr->slot] != 0) {
            req.src = data + spr->cell * spr->anm->tileBytes * 64;
            req.dst = (spr->charBase + DAT_022074C0[1]) * 128 + 0x6600000;
            req.size = spr->anm->tileBytes * 64;
            sub_02049f5c(&req);
            DAT_02227234[spr->slot] = 0;
        }
        seq = sub_020c7658(spr->anmBank, spr->seq);
        if (seq == 0) {
            seq = sub_020c7658(spr->anmBank, 0);
        }
        sub_020c80b0(spr->anim, seq);
        sub_020c8088(spr->anim, spr->frame);

        for (j = cell->numOams - 1; j >= 0; j--) {
            s32 w;
            s32 h;
            s16 dx;
            s16 dy;
            s32 left;
            s32 top;
            CellOam *src;

            pos.h.attr0 = spr->anim->cell->oams[(u16)j].attr0;
            pos.h.attr1 = spr->anim->cell->oams[(u16)j].attr1;
            pos.h.attr2 = spr->anim->cell->oams[(u16)j].attr2;
            src = &cell->oams[(u16)j];
            oam.h.attr0 = src->attr0;
            oam.h.attr1 = src->attr1;
            oam.h.attr2 = src->attr2;

            dx = oam.f.x - (oam.f.x >= 0x100 ? 0x200 : 0);
            dy = oam.f.y - (oam.f.y >= 0x80 ? 0x100 : 0);
            switch (oam.w.attr01 & 0xC000C000) {
            case 0x00000000:
                w = 8;
                h = 8;
                break;
            case 0x40000000:
                w = 0x10;
                h = 0x10;
                break;
            case 0x80000000:
                w = 0x20;
                h = 0x20;
                break;
            case 0xC0000000:
                w = 0x40;
                h = 0x40;
                break;
            case 0x00004000:
                w = 0x10;
                h = 8;
                break;
            case 0x40004000:
                w = 0x20;
                h = 8;
                break;
            case 0x80004000:
                w = 0x20;
                h = 0x10;
                break;
            case 0xC0004000:
                w = 0x40;
                h = 0x20;
                break;
            case 0x00008000:
                w = 8;
                h = 0x10;
                break;
            case 0x40008000:
                w = 8;
                h = 0x20;
                break;
            case 0x80008000:
                w = 0x10;
                h = 0x20;
                break;
            case 0xC0008000:
                w = 0x20;
                h = 0x40;
                break;
            }

            left = x + dx;
            if (left >= 0x100 || w + left <= 0) {
                continue;
            }
            top = y + dy;
            if (top >= 0xC0 || h + top <= 0) {
                continue;
            }

            oam.f.x = x + pos.f.x;
            oam.f.y = y + pos.f.y;
            oam.f.charNo = (oam.f.charNo * spr->charScale) >> 7;
            oam.f.charNo = spr->charBase + DAT_022074C0[1] + oam.f.charNo;
            oam.f.cParam = spr->palette;
            oam.f.priority = spr->priority;
            if (spr->flags & 0x20) {
                oam.f.objMode = 1;
            } else {
                oam.f.objMode = 0;
            }
            sub_020754a4(&oam, 8);
        }
        spr->shownCell = spr->cell;
    }
}

/* 0x021FE670 */
void func_ov01_021FE670(void)
{
    s16 i;
    s16 j;
    for (i = 0; i < 4; i = i + 1) {
        for (j = 4; i < j; j = j - 1) {
            s32 swap = 0;
            Actor *a = DAT_0221A964[j - 1];
            if ((a->flags & 1) == 0) {
                swap = 1;
            } else {
                Actor *b = DAT_0221A964[j];
                if ((b->flags & 1) != 0 && b->y < a->y) swap = 1;
            }
            if (swap) {
                Actor *t = DAT_0221A964[j];
                DAT_0221A964[j] = a;
                DAT_0221A964[j - 1] = t;
            }
        }
    }
}

/* 0x021FE71C */
void func_ov01_021FE71C(void)
{
    s16 i;
    s16 j;
    for (i = 0; i < 4; i = i + 1) {
        for (j = 4; i < j; j = j - 1) {
            s32 swap = 0;
            Actor *a = DAT_0221A978[j - 1];
            if ((a->flags & 1) == 0) {
                swap = 1;
            } else {
                Actor *b = DAT_0221A978[j];
                if ((b->flags & 1) != 0 && b->y < a->y) swap = 1;
            }
            if (swap) {
                Actor *t = DAT_0221A978[j];
                DAT_0221A978[j] = a;
                DAT_0221A978[j - 1] = t;
            }
        }
    }
}

/* 0x021FE7C8 */
s32 func_ov01_021FE7C8(s32 add)
{
    s32 cur = DAT_0221A956;
    if (cur + add > DAT_0221A952) {
        return -1;
    }
    DAT_0221A956 = cur + add;
    return cur;
}

/* 0x021FE7F0 */
void func_ov01_021FE7F0(s32 v)
{
    if (DAT_0221A956 > v) {
        DAT_0221A956 = v;
    }
}

/* 0x021FE808 */
s32 func_ov01_021FE808(s32 add)
{
    s32 cur = DAT_0221A958;
    if (cur + add > DAT_0221A954) {
        return -1;
    }
    DAT_0221A958 = cur + add;
    return cur;
}

/* 0x021FE830 */
void func_ov01_021FE830(s32 v)
{
    if (DAT_0221A958 > v) {
        DAT_0221A958 = v;
    }
}

/* 0x021FE848 */
void func_ov01_021FE848(u16 param_1, s16 *param_2, s16 *param_3)
{
    Actor *r3;
    s32 i;
    Actor *ip;

    i = 0;
    ip = DAT_0221AA24;
    do {
        r3 = ip;
        if ((ip->flags & 1) != 0) {
            if (ip->spawn == param_1) {
                break;
            }
        }
        i = i + 1;
        ip = ip + 1;
    } while (i < 5);
    if (i != 5) {
        if (DAT_0218A98C != 0) {
            *param_2 = r3->unk1c + DAT_0218A98C[param_1].x;
            *param_3 = r3->unk1e + DAT_0218A98C[param_1].y;
            return;
        }
        if (DAT_0218A90C != 0) {
            *param_2 = r3->unk1c + DAT_0218A90C[param_1].x;
            *param_3 = r3->unk1e + DAT_0218A90C[param_1].y;
            return;
        }
        *param_2 = 0;
        *param_3 = 0;
        return;
    }
    if (DAT_0218A98C != 0) {
        *param_2 = DAT_0218A98C[param_1].x;
        *param_3 = DAT_0218A98C[param_1].y;
        return;
    }
    if (DAT_0218A90C != 0) {
        *param_2 = DAT_0218A90C[param_1].x;
        *param_3 = DAT_0218A90C[param_1].y;
    } else {
        *param_2 = 0;
        *param_3 = 0;
    }
}

/* 0x021FE990 */
void func_ov01_021FE990(u16 param_1, s16 *param_2, s16 *param_3)
{
    Actor *r3;
    s32 i;
    Actor *ip;

    i = 0;
    ip = DAT_0221AA24;
    do {
        r3 = ip;
        if ((ip->flags & 1) != 0) {
            if (ip->spawn == param_1) {
                break;
            }
        }
        i = i + 1;
        ip = ip + 1;
    } while (i < 5);
    if (i != 5) {
        if (DAT_0218A98C != 0) {
            *param_2 = r3->unk18 + DAT_0218A98C[param_1].x;
            *param_3 = r3->unk1a + DAT_0218A98C[param_1].y;
            return;
        }
        if (DAT_0218A90C != 0) {
            *param_2 = r3->unk18 + DAT_0218A90C[param_1].x;
            *param_3 = r3->unk1a + DAT_0218A90C[param_1].y;
            return;
        }
        *param_2 = 0;
        *param_3 = 0;
        return;
    }
    if (DAT_0218A98C != 0) {
        *param_2 = DAT_0218A98C[param_1].x;
        *param_3 = DAT_0218A98C[param_1].y;
        return;
    }
    if (DAT_0218A90C != 0) {
        *param_2 = DAT_0218A90C[param_1].x;
        *param_3 = DAT_0218A90C[param_1].y;
    } else {
        *param_2 = 0;
        *param_3 = 0;
    }
}

/* 0x021FEAD8 */
s32 func_ov01_021FEAD8(u16 param_1, s16 *param_2, s16 *param_3)
{
    Actor *r3;
    s32 i;
    Actor *ip;

    i = 0;
    ip = DAT_0221AA24;
    do {
        r3 = ip;
        if ((ip->flags & 1) != 0) {
            if ((ip->flags & 0x10) == 0 && ip->spawn == param_1) {
                break;
            }
        }
        i = i + 1;
        ip = ip + 1;
    } while (i < 5);
    if (i != 5) {
        if (DAT_0218A98C != 0) {
            *param_2 = DAT_0218A98C[param_1].x;
            *param_3 = r3->unk1a + DAT_0218A98C[param_1].y;
        } else if (DAT_0218A90C != 0) {
            *param_2 = DAT_0218A90C[param_1].x;
            *param_3 = r3->unk1a + DAT_0218A90C[param_1].y;
        } else {
            *param_2 = 0;
            *param_3 = 0;
        }
        return 1;
    }
    if (DAT_0218A98C != 0) {
        *param_2 = DAT_0218A98C[param_1].x;
        *param_3 = DAT_0218A98C[param_1].y;
    } else if (DAT_0218A90C != 0) {
        *param_2 = DAT_0218A90C[param_1].x;
        *param_3 = DAT_0218A90C[param_1].y;
    } else {
        *param_2 = 0;
        *param_3 = 0;
    }
    return 0;
}

/* 0x021FEC18 */
void func_ov01_021FEC18(u32 param_1, u16 param_2, s32 param_3)
{
    if (param_1 >= 5) {
        return;
    }
    if (param_3 == 0) {
        if ((DAT_0221AA24[param_1].flags & 1) == 0) {
            return;
        }
        DAT_0221AA24[param_1].priority = param_2;
        if (DAT_0221AA24[param_1].shadow == 0xffff) {
            return;
        }
        sub_0207d260(DAT_0221AA24[param_1].shadow, param_2);
        return;
    }
    if ((DAT_0221AC18[param_1].flags & 1) == 0) {
        return;
    }
    DAT_0221AC18[param_1].priority = param_2;
    if (DAT_0221AC18[param_1].shadow == 0xffff) {
        return;
    }
    sub_0207d298(DAT_0221AC18[param_1].shadow, param_2);
}

/* 0x021FECB8 */
void func_ov01_021FECB8(u16 param_1, s32 param_2)
{
    s32 iVar1;

    iVar1 = 0;
    if (param_2 == 0) {
        do {
            func_ov01_021FEC18(iVar1, param_1, 0);
            iVar1 = iVar1 + 1;
        } while (iVar1 < 5);
        return;
    }
    do {
        func_ov01_021FEC18(iVar1, param_1, 0x40);
        iVar1 = iVar1 + 1;
    } while (iVar1 < 5);
}

/* 0x021FED14 */
s32 func_ov01_021FED14(u32 a, s32 b)
{
    if (a >= 5) {
        return 1;
    }
    if (b == 0) {
        if (DAT_0221AA24[a].flags & 1) {
            return DAT_0221AA24[a].finished;
        }
        return 1;
    }
    if (DAT_0221AC18[a].flags & 1) {
        return DAT_0221AC18[a].finished;
    }
    return 1;
}

/* 0x021FED78 */
void func_ov01_021FED78(const void *path, s32 n)
{
    sub_0200ae30(DAT_0221A9DC);
    sub_0200aae0(DAT_0221A9DC, path);
    sub_0200a8f0(DAT_0221A9DC, n * 8 + 4, 0);
    sub_0200a95c(DAT_0221A9DC, DAT_0221A9B4, 0x28);
    DAT_0221A9B4[1] &= 0x3fffffff;
    DAT_0221A9B4[3] &= 0x3fffffff;
    DAT_0221A9B4[5] &= 0x3fffffff;
    DAT_0221A9B4[7] &= 0x3fffffff;
    DAT_0221A9B4[9] &= 0x3fffffff;
}

/* 0x021FEE0C */
void func_ov01_021FEE0C(void)
{
    sub_0200aa98(DAT_0221A9DC);
}

/* 0x021FEE20 */
void *func_ov01_021FEE20(s32 param_1)
{
    void *iVar1;
    s32 iVar2;
    u32 uVar3;
    s32 iVar4;

    sub_0200a8f0(DAT_0221A9DC, DAT_0221A9B4[param_1 * 2], 0);
    iVar4 = param_1 * 2 + 1;
    iVar1 = sub_020c6d68(g_0218EA0C, DAT_0221A9B4[iVar4], -8);
    if (iVar1 != 0) {
        sub_020807b4();
    }
    iVar2 = sub_0202a5f4();
    if (iVar2 != 0) {
        uVar3 = sub_020807f4();
        if (uVar3 <= g_0218EA10) {
            uVar3 = g_0218EA10;
        }
        g_0218EA10 = uVar3;
    }
    sub_0200a95c(DAT_0221A9DC, iVar1, DAT_0221A9B4[iVar4]);
    return iVar1;
}

/* 0x021FEEB8 */
u32 func_ov01_021FEEB8(void **param_1, const void *param_2, u32 param_3)
{
    u32 *puVar1;
    void *iVar2;
    s32 iVar3;
    u32 uVar4;
    u32 uVar5;

    puVar1 = func_ov01_021FEE20(param_3);
    if (puVar1 == (u32 *)0) {
        return 0;
    }
    uVar5 = ((*puVar1 >> 8) + 0xf) & 0xfffffff0;
    iVar2 = sub_020c6d68(g_0218EA0C, uVar5, 0x10);
    if (iVar2 != 0) {
        sub_020807b4();
    }
    iVar3 = sub_0202a5f4();
    if (iVar3 != 0) {
        uVar4 = sub_020807f4();
        if (uVar4 <= g_0218EA10) {
            uVar4 = g_0218EA10;
        }
        g_0218EA10 = uVar4;
    }
    *param_1 = iVar2;
    if (*param_1 == 0) {
        if (puVar1 != (u32 *)0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, puVar1);
        return 0;
    }
    switch (*puVar1 & 0xf0) {
    case 0x10:
        sub_02007788(puVar1, *param_1);
        break;
    case 0x20:
        sub_02007860(puVar1, *param_1);
        break;
    case 0x30:
        sub_02007938(puVar1, *param_1);
        break;
    }
    if (puVar1 != (u32 *)0) {
        sub_020807cc();
    }
    sub_020c6d28(g_0218EA0C, puVar1);
    return uVar5;
}

/* .data 0x022074C0 */
s16 DAT_022074C0[2] = { -1, -1 };
char DAT_022074C4[0x10] = "/dat/BTCHR.PAK";
char DAT_022074D4[0x10] = "/dat/BTCHR.PAK";
char DAT_022074E4[0x10] = "/dat/BTCHR.PAK";
char DAT_022074F4[0x10] = "/dat/BTCHR.PAK";
char DAT_02207504[0x10] = "/dat/BTCHR.PAK";
char DAT_02207514[0x10] = "/dat/BTCHR.PAK";

