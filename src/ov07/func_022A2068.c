#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x3c];
    s32 w3c;
    u8 pad1[0x6c - 0x40];
    s16 h6c;
    s16 h6e;
} Obj022A2068;

typedef struct {
    u8 pad0[0x5e];
    s16 h5e;
} Res022A2068;

extern s16 g_022A46EC[];
extern s32 g_022A469C[];

void func_022A2140(void);
s32 func_0202A7C4(s32, s32, void (*)(void));
void func_0202B93C(s16, s16, s16, s16, s32, s32);
Res022A2068 *func_02082478(s32);
void sub_0207c034(s32, s32, s32);

void func_ov07_022A2068(Obj022A2068 *o)
{
    s32 i;
    s32 k;

    o->w3c = func_0202A7C4(0x32, 0, func_022A2140);
    i = 0;
    k = 0;
    do {
        func_0202B93C(g_022A46EC[k], g_022A46EC[k + 1], g_022A46EC[k + 2], g_022A46EC[k + 3], 0, o->w3c);
        i = i + 1;
        k = k + 4;
    } while (i < 4);
    o->h6c = 0;
    o->h6e = 0;
    func_02082478(o->w3c)->h5e = 0;
    sub_0207c034(g_022A469C[o->h6c], 1, -1);
}
