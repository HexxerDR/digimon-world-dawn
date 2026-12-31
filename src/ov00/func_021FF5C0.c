#include "types.h"
#include "ov00_t.h"

typedef struct { u16 id; u8 pad[6]; } Row8;
extern u8 D_022161F4[];
extern Row8 D_020FEDD8[];
extern s8 D_0217E308[];
extern u16 D_02214A80[];
extern void sub_021ffc08(u16);
extern void sub_02200510(s16);
extern void sub_0201a154(void *, s32, s32);

void func_ov00_021FF5C0(u32 i)
{
    u8 *p;
    u32 k;
    if (i >= 0x30) {
        return;
    }
    p = D_022161F4 + i * 0x58;
    if ((*(u32 *)(p + 0x20) & 1) == 0) {
        return;
    }
    sub_021ffc08(*(u16 *)(p + 0x1e));
    k = D_020FEDD8[*(u16 *)(p + 0x1e)].id;
    if (D_0217E308[k] == 0) {
        if (D_02214A80[k] != 0xFFFF) {
            sub_02200510(D_02214A80[k]);
            D_02214A80[D_020FEDD8[*(u16 *)(p + 0x1e)].id] = 0xFFFF;
        }
    }
    sub_0201a154(p, 0, 0x58);
}
