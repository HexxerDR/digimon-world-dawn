#include "types.h"
#include "arm9_cb.h"

typedef struct {
    s32 w0;
    u8 pad[0x3c];
    s16 h40;
    s16 h42;
    s16 h44;
    s16 h46;
    s16 h48;
    s16 h4a;
} Q02066194;

typedef struct {
    u8 pad[0x34];
    u8 f34[0x68];
    s32 *w9c;
} O02066194;

extern void sub_020663e4(void);
void func_arm9_020662A4(s32);
extern void sub_0207d5a4_i(s32, void (*)(void), s32 *, Q02066194 **, s32, s32);
extern void sub_0207d5a4(void *, void (*)(void), s32 *, Q02066194 **, s32, s32);

void func_arm9_02066194(s32 a, s16 b)
{
    s32 t;
    Q02066194 *q;
    O02066194 *o;
    func_arm9_020662A4(a);
    o = (O02066194 *)func_arm9_02062370(a);
    sub_0207d5a4(o->f34, sub_020663e4, &t, &q, 0x4c, 0);
    q->w0 = (s32)o;
    func_arm9_0201A0E8((s32)q + 4, o->w9c[1], 0x20);
    q->h44 = b;
    q->h46 = b;
    q->h48 = 0;
    q->h4a = 1;
}

