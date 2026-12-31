#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 pad0[0x20];
    u8 *p20;
    u8 pad24[0x1c];
    s16 h40;
    s16 h42;
    u8 pad44[0xc];
    s32 w50;
    s32 w54;
} Obj02076550;

typedef struct {
    u8 pad[4];
    u16 h4;
} Buf02076550;

extern Buf02076550 g_arm9_02134BF0;
extern void sub_0207f194(u8 *, s32, s32, s32);
extern void sub_0207f5d4(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 sub_0204d1b0(s16, s16, s16, s32, s32);
extern s32 sub_0204d180(s16, s16, s16, s32, s32);
extern void sub_0207f1d0(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void sub_0207f478(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void sub_0207f158(u8 *, s32, s32, s32);
extern void sub_02077138(Obj02076550 *, s32);
extern void sub_0204b62c(s32, s32, s32);
extern void sub_0204b64c(s32, s32, s32);

void func_arm9_02076550(Obj02076550 *o)
{
    sub_0207f194(o->p20, 0x59, 0, 0);
    sub_0207f5d4(o->p20, 0, 0xe, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20);
    o->w50 = sub_0204d1b0(2, 0xe, 6, 1, 0x2710);
    o->w54 = sub_0204d180(0xe2, 0xe, 6, 1, 0x2710);
    sub_0207f1d0(o->p20 + 0x30, 0x79, 1, 6, 0, 0, 0x20, 0, 0x20, 0x18, 0x40, 0x40);
    sub_0207f478(o->p20 + 0x48, 0xa8, 2, 3, 3, 0x10, 1, 0xb, 0x1a, 4, 0x40, 0x20, (s16)(o->h42 + 1));
    sub_0207f158(o->p20 + 0x18, 0x60, 2, 2);
    if (g_arm9_02134BF0.h4 == 0xffff) {
        sub_02077138(o, 0);
    } else {
        sub_02077138(o, 4);
    }
    sub_0204b62c(0, 0, 0);
    sub_0204b62c(1, 0, 0);
    sub_0204b62c(2, 0, 0);
    sub_0204b62c(3, 0, 0);
    sub_0204b64c(0, 0, 0);
    sub_0204b64c(1, 0, 0);
    sub_0204b64c(2, 0, 0);
    sub_0204b64c(3, 0, 0);
}
