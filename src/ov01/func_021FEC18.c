#include "types.h"
#include "ov01_w.h"

typedef struct {
    u32 f;
    u8 p0[0xe];
    u16 h12;
    u8 p1[6];
    u16 h1a;
    u8 p2[0x48];
} Ent64;

extern Ent64 DAT_0221AA4C[];
extern Ent64 DAT_0221AC40[];

void sub_0207d260(u32 a, u16 b);
void sub_0207d298(u32 a, u16 b);

void func_ov01_021FEC18(u32 param_1, u16 param_2, s32 param_3)
{
    if (param_1 >= 5) {
        return;
    }
    if (param_3 == 0) {
        if ((DAT_0221AA4C[param_1].f & 1) == 0) {
            return;
        }
        DAT_0221AA4C[param_1].h12 = param_2;
        if (DAT_0221AA4C[param_1].h1a == 0xffff) {
            return;
        }
        sub_0207d260(DAT_0221AA4C[param_1].h1a, param_2);
        return;
    }
    if ((DAT_0221AC40[param_1].f & 1) == 0) {
        return;
    }
    DAT_0221AC40[param_1].h12 = param_2;
    if (DAT_0221AC40[param_1].h1a == 0xffff) {
        return;
    }
    sub_0207d298(DAT_0221AC40[param_1].h1a, param_2);
}
