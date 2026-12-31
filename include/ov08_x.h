#ifndef OV08_X_H
#define OV08_X_H
#include "types.h"

typedef struct {
    u8 pad0[1];
    u8 flags1;
    u8 f2;
    u8 pad3[9];
    s32 f0C;
    u8 pad10[0x18];
    s32 f28;
    u8 pad2C[0x10];
    s32 f3C;
} Ov08Obj96D70;
extern Ov08Obj96D70 g_02296D70;

typedef struct { u8 b[0x164]; } Ov08Ent164;
extern Ov08Ent164 g_02135A50[0x28];

typedef struct {
    s32 id;
    u8 pad4[4];
    s32 f8;
    u8 padC[0x18];
    u8 f24[8];
} Ov08Ent2C;
extern Ov08Ent2C g_0228CBA0[16];
extern u8 g_02296E18[];

typedef struct { u8 b[0x24]; } Ov08Ent24;
extern Ov08Ent24 g_0228CE60[];

typedef struct {
    s16 h0;
    s16 pad2;
    s32 w4;
    s32 w8;
    s8 b0C;
    u8 pad0D[3];
    s32 w10;
    s32 w14;
    s32 w18;
    s32 w1C;
    s16 h20;
    s16 h22;
    s16 h24;
    s16 h26;
    u16 h28;
    s16 pad2A;
    s32 w2C;
} Ov08Spawn30;
u8 func_0204F510(void *);

s32 func_02285748(void *);
Ov08Ent24 *func_022852E8(s32);
s32 func_02283E1C(void *, void *);
void func_021FC63C(s32, s32);
void func_021FD070(s32);
void func_021FD194(void);
void func_02069FC8(s32);
void func_02069DC8(s32);
void func_02067C30(void);
void func_02067828(void);

#endif
