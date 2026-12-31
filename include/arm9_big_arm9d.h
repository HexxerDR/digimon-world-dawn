#ifndef ARM9_BIG_ARM9D_H
#define ARM9_BIG_ARM9D_H
#include "types.h"

/* big_arm9d worker: object and callee declarations for func_020E99D4 */

typedef struct {
    u8 b[4];
} Pack020E99D4;

typedef struct {
    u8 pad0[0x28];
    u8 b28;
    u8 pad29;
    u16 h2a;
    u8 pad2c[4];
    u32 w30;
    u8 pad34[8];
    s32 w3c;
    s32 w40;
    u8 pad44[0xc];
    s32 w50;
    s32 w54;
    s32 w58;
    u8 pad5c[4];
    s16 h60;
    s16 h62;
    s16 h64;
    u16 h66;
} Obj020E99D4;

extern u8 data_0211CD34[];
extern u32 data_0211CD54[];

void *sub_0208245c(void);
void sub_020e98fc(void *);
void sub_020cfd94(s32, s32);
void sub_020cfd04(s32, s32);
s32 sub_0208113c(void);
s32 sub_0208118c(void);
s32 sub_0208119c(void);
s32 sub_020ccd2c(Pack020E99D4, s32, s32, s32);
s32 sub_0208114c(void);
s32 sub_020cfb40(s32, s32, s32, s32);
s32 sub_02028540(s32);
s32 sub_02028090(s32, s32);
s32 sub_020284cc(void);
u32 sub_02080abc(void);
u32 sub_02080aec(void);
s32 sub_020ccbdc(s32, s32);
void sub_020cfc44(s32, s32, s32, s32);
void sub_020cfec4(s32, s32, s32, s32);
void sub_020ea6dc(s32, s32, s32);
void sub_020ea920(void *);
s32 sub_020ea4f8(void *, s32);
s32 sub_020e99cc(void *);
void sub_0204bfa4(s32);
s32 sub_020e8f74(s32, s32);
s32 sub_020e8fb0(s32, s32);
s32 sub_020285d0(s32, s32);
s32 sub_02028d40(s32, s32);

/* func_0205DBC4 (0x0205DBC4) */
typedef struct {
    u8 pad0[0x50];
    s16 h50;
    s16 h52;
    s16 h54;
    s16 h56;
    s16 h58;
    u8 b5a;
    u8 b5b;
    s16 h5c;
} Obj0205DBC4;

typedef struct {
    u8 pad0[0x1c];
    u16 h1c;
    u8 pad1e[0x4c - 0x1e];
    s32 w4c;
    s16 h50;
    u8 pad52[0x58 - 0x52];
    s32 w58;
    u8 pad5c[0x6a - 0x5c];
    s16 h6a;
} R6_0205DBC4;

typedef struct {
    u8 pad0[2];
    s16 h2;
    u8 pad4[2];
    s16 h6;
} PosR;

extern const s16 g_arm9_02100B08[];
extern const s16 g_arm9_02100D08[];
extern s32 g_arm9_02170ED8[];

u32 func_arm9_02082478(s32);
s32 sub_020824b8(u8 *);
PosR *sub_0207c2f4(s32);
void sub_0207c284(s32, s32);
void sub_0207c034(s32, s16, s32);
void sub_0207d320(u16, u16);
void sub_020673dc(u16, s32, s32, s32, s32, s32);
void sub_0202b7fc(s32, s32);
void sub_0205db58(u8 *);
s32 sub_020801a8(s32, s32, s32, s32);
s32 sub_0202b828(s32);

#endif
