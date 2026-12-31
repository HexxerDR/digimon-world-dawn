#include "types.h"
#include "ov14_z.h"

typedef struct R_Q4 { u16 h0, h1, h2, h3; } R_Q4;
typedef struct R_Tab {
    u8 pad[0x14];
    R_Q4 q;
} R_Tab;
extern R_Tab g_022A7384_R;
void func_0204FF5C_r(u8, s8, R_Q4, s32, s32);

void func_ov14_022A647C(u8 *p)
{
    s32 r4;
    func_0204FF5C_r(p[0x3a], *(s8 *)(p + 0x38), g_022A7384_R.q, 0, 0);
    switch (*(u16 *)(p + 0x52)) {
    case 0:
        r4 = sub_0203deb4(0x192);
        break;
    case 1:
        r4 = sub_020cd308((s32)&g_021391FC);
        break;
    case 2:
        r4 = sub_020cd308((s32)&g_02139274);
        break;
    case 3:
        r4 = sub_020cd308((s32)&g_021392EC);
        break;
    case 4:
        r4 = sub_020cd308((s32)&g_02139364);
        break;
    }
    sub_02051a04(p[0x3a], 0x12, 1, 9, 2, r4, 0, p[0x20], 3, 2, 4);
    sub_0204ff40(p[0x3a]);
}
