#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x30];
    s32 h30;
    u8 pad1[0x48 - 0x34];
    s32 h48;
    u8 pad2[0x4e - 0x4c];
    s16 s4e;
    u8 pad3[0x54 - 0x50];
    u8 *p54;
} Obj0229DA04;

extern s16 g_022A4638[];

void func_0229DAE4(void);
void sub_02030d44(s32, u8 *);
s32 func_0202A7C4(s32, s32, void (*)(void));
void func_0202B93C(s16, s16, s16, s16, s32, s32);
void *func_02082478(s32);
void func_0204C8AC(s32, s16, s16);

void func_ov07_0229DA04(Obj0229DA04 *o)
{
    s32 i;
    s32 k;

    sub_02030d44(o->h30, o->p54 + 0x50);
    o->s4e = 0;
    o->h48 = func_0202A7C4(0x32, 0, func_0229DAE4);
    i = 0;
    k = 0;
    do {
        func_0202B93C(g_022A4638[k], g_022A4638[k + 1], g_022A4638[k + 2], g_022A4638[k + 3], 0, o->h48);
        i = i + 1;
        k = k + 4;
    } while (i < 6);
    func_02082478(o->h48);
    func_0204C8AC(o->s4e + 0x31, 1, 8);
}
