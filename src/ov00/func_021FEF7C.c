#include "types.h"
#include "ov00_t.h"

typedef struct { u16 id; u8 pad[6]; } Row8;
extern Row8 D_020FEDD8[];
extern s8 D_0217E308[];
extern u16 D_0221438C[];
extern void sub_021ffc08(void);
extern void sub_02200560(s16);

void func_ov00_021FEF7C(s32 i)
{
    u32 k;
    sub_021ffc08();
    k = D_020FEDD8[i].id;
    if (D_0217E308[k] != 0) return;
    if (D_0221438C[k] == 0xFFFF) return;
    sub_02200560(D_0221438C[k]);
    D_0221438C[k] = 0xFFFF;
}
