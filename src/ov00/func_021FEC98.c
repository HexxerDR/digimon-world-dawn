#include "types.h"
#include "ov00_t.h"

typedef struct { u8 b[0x58]; } Slot;
extern s32 D_022161F4[0x420];
extern Slot *D_022142CC[];
extern u8 D_02217274[];
extern s32 D_02215174[0x420];
extern Slot *D_0221420C[];
extern u8 D_022172A4[];
extern u16 D_02214A80[];
extern u16 D_0221438C[];
typedef struct { s16 h0; s16 h2; s16 h4; s16 h6; s16 h8; s16 ha; s32 pad; s32 f10; s32 pad2; s32 f18; } Cur;
extern Cur D_022141F0;
extern void sub_0201a154(void *, s32, s32);

void func_ov00_021FEC98(void)
{
    s32 i;
    Slot *p;
    __clear(D_022161F4, sizeof(D_022161F4));
    p = (Slot *)D_022161F4;
    for (i = 0; i < 0x30; i++) {
        D_022142CC[i] = p;
        p++;
    }
    sub_0201a154(D_02217274, 0, 0x30);
    __clear(D_02215174, sizeof(D_02215174));
    p = (Slot *)D_02215174;
    for (i = 0; i < 0x30; i++) {
        D_0221420C[i] = p;
        p++;
    }
    sub_0201a154(D_022172A4, 0, 0x30);
    sub_0201a154(D_02214A80, 0xff, 0x6f4);
    sub_0201a154(D_0221438C, 0xff, 0x6f4);
    D_022141F0.f10 = -1;
    D_022141F0.f18 = -1;
    D_022141F0.h6 = 0;
    D_022141F0.h4 = 0;
    D_022141F0.h0 = -1;
    D_022141F0.h8 = -1;
    D_022141F0.ha = 0x80;
    D_022141F0.h2 = 0x80;
}
