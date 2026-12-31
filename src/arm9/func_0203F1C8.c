#include "types.h"
#include "arm9_d.h"

extern u32 sub_02080aac(void);
extern u32 sub_02080abc(void);
extern u32 sub_02080adc(void);
extern u32 sub_02080afc(void);
extern u32 sub_02080acc(void);

void func_arm9_0203F1C8(u8 *self)
{
    u32 hit = 0;
    u32 r = sub_02080aac();
    u16 *p = *(u16 **)(self + 0x18);
    s32 v = p[1];

    if ((v & 0x8000) && r != (v & 0x2fff)) {
        *(u16 **)(self + 0x18) = p + p[0];
        return;
    }
    switch (v & 0x7000) {
    case 0x0000:
        if (v & sub_02080aac()) hit = 1;
        break;
    case 0x1000:
        if (v & sub_02080abc()) hit = 1;
        break;
    case 0x2000:
        if (v & sub_02080adc()) hit = 1;
        break;
    case 0x3000:
        if (v & sub_02080afc()) hit = 1;
        break;
    case 0x4000:
        if (v & sub_02080acc()) hit = 1;
        break;
    }
    if (hit == 1) {
        *(u8 **)(self + 0x18) += 4;
        return;
    }
    *(u16 **)(self + 0x18) += **(u16 **)(self + 0x18);
}
