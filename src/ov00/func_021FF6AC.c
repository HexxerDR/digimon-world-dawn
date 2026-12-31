#include "types.h"
#include "ov00_t.h"

typedef struct { u16 id; u8 pad[6]; } Row8;
extern u8 D_02215174[];
extern Row8 D_020FEDD8[];
extern s8 D_0217E308[];
extern u16 D_0221438C[];
extern void sub_021ffc08(u16);
extern void sub_02200560(s16);
extern void sub_0201a154(void *, s32, s32);

void func_ov00_021FF6AC(u32 i)
{
    u8 *p;
    u32 k;
    if (i >= 0x30) {
        return;
    }
    p = D_02215174 + i * 0x58;
    if ((*(u32 *)(p + 0x20) & 1) == 0) {
        return;
    }
    sub_021ffc08(*(u16 *)(p + 0x1e));
    k = D_020FEDD8[*(u16 *)(p + 0x1e)].id;
    if (D_0217E308[k] == 0) {
        if (D_0221438C[k] != 0xFFFF) {
            sub_02200560(D_0221438C[k]);
            D_0221438C[D_020FEDD8[*(u16 *)(p + 0x1e)].id] = 0xFFFF;
        }
    }
    sub_0201a154(p, 0, 0x58);
}
