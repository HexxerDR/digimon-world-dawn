#include "types.h"
#include "ov16_g.h"

extern s32 D_022A5F60[];
extern u8 D_022A4DA4[];

void *sub_02082320(void *, s32);
s32 sub_020824b8(void);
void sub_0202e2e8(u16, u16, s32, s16);

typedef struct {
    u8 pad[0x1c];
    s32 f1c;
    u16 f20;
    u16 f22;
    s16 f24;
    s16 f26;
    u16 f28;
    u16 f2a;
    u16 f2c;
} Ov16G4CA0;

void func_ov16_022A4CA0(u16 a, u16 b, u16 c, u16 d)
{
    Ov16G4CA0 *p;
    s32 v;

    if (D_022A5F60[2] != 0) {
        return;
    }
    p = sub_02082320(D_022A4DA4, 0x12a);
    v = sub_020824b8();
    D_022A5F60[2] = v;
    p->f1c = 0;
    p->f20 = 0;
    p->f22 = 0;
    p->f28 = a;
    p->f2c = b;
    p->f24 = c;
    p->f26 = d;
    sub_0202e2e8(c, d, 0, 100);
}
