#include "types.h"
#include "ov00_t.h"

typedef struct { u16 id; u8 pad[6]; } Row8;
extern Row8 D_020FEDD8[];
extern s8 D_0217E308[];
extern u16 D_02214A80[];
extern void sub_021ffc08(void);
extern void sub_02200510(s16);

void func_ov00_021FEF0C(s32 i)
{
    u32 k;
    sub_021ffc08();
    k = D_020FEDD8[i].id;
    if (D_0217E308[k] != 0) return;
    if (D_02214A80[k] == 0xFFFF) return;
    sub_02200510(D_02214A80[k]);
    D_02214A80[k] = 0xFFFF;
}
