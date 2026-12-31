#include "types.h"
#include "ov16_g.h"

extern s32 D_022A5F60[];
extern u8 D_022A5120[];

void *sub_02082320(void *, s32);
s32 sub_020824b8(void);

typedef struct {
    u8 pad[0x1c];
    s32 f1c;
    u16 f20;
} Ov16G5E4;

void func_ov16_022A50E4(void)
{
    Ov16G5E4 *p = sub_02082320(D_022A5120, 0x129);
    s32 v = sub_020824b8();
    D_022A5F60[0] = v;
    p->f1c = 0;
    p->f20 = 0;
}
