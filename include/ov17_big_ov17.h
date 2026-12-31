#include "types.h"

typedef struct Ov17Big {
    u8 pad00[0x1c];
    s32 f1c;
    u16 h20;
    u16 h22;
    s16 h24;
    u8 pad26[6];
    s32 f2c;
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3c;
    s32 f40;
    u16 h44;
    u8 pad46[2];
    s32 f48;
    s16 h4c;
    s16 h4e;
    s16 h50;
    u8 pad52[2];
    s32 f54;
    s32 f58;
    u8 pad5c[4];
    s32 f60;
    s32 f64;
    s32 f68;
    s16 h6c;
} Ov17Big;

typedef struct Ov17Q {
    u8 pad0[0xe];
    s16 h0e;
    s16 h10;
    s16 h12;
    s16 h14;
} Ov17Q;

typedef struct Ov17Obj {
    u8 pad0[2];
    s16 h2;
    u8 pad4[2];
    s16 h6;
    u8 pad8[0x7c];
    u16 h84;
    u16 h86;
} Ov17Obj;

typedef struct Ov17Blk {
    s32 w[12];
} Ov17Blk;

extern Ov17Blk D_022A7DC0;
extern u8 D_022A7884[];
extern u8 D_022A7798[];

void *sub_0208245c(void);
s32 sub_0202de1c(void);
void sub_0203d43c(void);
void sub_0204ef08(s32, s32, s16);
s32 sub_0204e95c(s32, s32, s16);
s32 sub_0204f510(void *);
void sub_0205014C(u16, s16, s32, u16, s32, s32, s32, s32, s32, s8);
void sub_02050378(s32, s32, s32, s32);
s32 sub_0204d620(s32, s32, s32, s32, s32, s32, s32);
s32 sub_02060a74(u16, s16, s16, u16);
void *sub_02062370(s32);
void sub_0202e2c8(s32, s32, s32);
void sub_0202b404(s32);
void sub_02050304(s32, s32, s32, s32);
void sub_0204fe74(u8, s32, s32, s32, s32, u16);
void sub_0204fda8(u8, s32, s32, s32, s32, u16);
void sub_0204ff40(s32);
void sub_0204bfa4(s32);
void *sub_0204fbdc(u8);
s32 sub_0203d440(s16);
s32 sub_022a7970(s32, s16, s32);
s32 sub_0202a7c4(s32, s32, void *);
void sub_0202b93c(s16, s32, s16, s16, s32, s32);
void sub_0204c98c(s16, s32, s16);
void sub_0204c214(void);
void sub_022a7ba4(void);
