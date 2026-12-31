#include "types.h"
#include "ov16_g.h"

extern s32 D_022A5F60[];
extern u8 D_022A4FB4[];

void *sub_02082320(void *, s32);
s32 sub_020824b8(void);
void sub_0202e370(s16, s16, s32, s32);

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
} Ov16G4F30;

void func_ov16_022A4F30(s16 a, s16 b, s16 c, s16 d)
{
    Ov16G4F30 *p;
    s32 v;

    if (D_022A5F60[1] != 0) {
        return;
    }
    p = sub_02082320(D_022A4FB4, 0x12a);
    v = sub_020824b8();
    D_022A5F60[1] = v;
    p->f1c = 0;
    p->f20 = 0;
    p->f22 = 1;
    p->f28 = a;
    p->f2c = b;
    p->f24 = c;
    p->f26 = d;
    sub_0202e370(c, d, 100, 0);
}
