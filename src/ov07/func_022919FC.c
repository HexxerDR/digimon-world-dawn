#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[8];
    s16 s8;
} Sub022919FC;

typedef struct {
    u8 pad0[0x20];
    Sub022919FC *p20;
    u8 pad1[0x34 - 0x24];
    s32 h34;
} Obj022919FC;

extern s16 g_022A444E[];

void func_02291C54(void);
s32 func_0202A7C4(s32, s32, void (*)(void));
void func_0202B93C(s16, s16, s16, s16, s32, s32);
void *func_02082478(s32);
void func_0204C8AC(s32, s16, s16);

void func_ov07_022919FC(Obj022919FC *o)
{
    s32 i;
    s32 k;

    o->p20->s8 = 0;
    o->h34 = func_0202A7C4(0x30, o->p20->s8, func_02291C54);
    i = 0;
    k = 0;
    do {
        func_0202B93C(g_022A444E[k], g_022A444E[k + 1], g_022A444E[k + 2], g_022A444E[k + 3], 0, o->h34);
        i = i + 1;
        k = k + 4;
    } while (i < 5);
    func_02082478(o->h34);
    func_0204C8AC(o->p20->s8 + 0x37, 1, 8);
}
