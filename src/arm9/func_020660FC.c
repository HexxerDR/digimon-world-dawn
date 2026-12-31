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
} Q020660FC;

typedef struct {
    u8 pad[0x34];
    u8 f34[0x68];
    s32 *w9c;
} O020660FC;

extern void sub_0206631c(void);
void func_arm9_0206622C(s32);
u8 *func_arm9_02062338(s32);
s8 *func_arm9_0201A0E8(s8 *, s8 *, u32);
extern s32 sub_0207d5a4(void *, void (*)(void), s32 *, Q020660FC **, s32, s32);

void func_arm9_020660FC(s32 a, s16 b)
{
    s32 t;
    Q020660FC *q;
    O020660FC *o;
    func_arm9_0206622C(a);
    o = (O020660FC *)func_arm9_02062338(a);
    sub_0207d5a4(o->f34, sub_0206631c, &t, &q, 0x4c, 0);
    q->w0 = (s32)o;
    func_arm9_0201A0E8((s8 *)q + 4, (s8 *)o->w9c[1], 0x20);
    q->h44 = b;
    q->h46 = b;
    q->h48 = 0;
    q->h4a = 1;
}


