#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x20];
    s32 w20;
    u8 pad24[0xc];
    s32 w30;
    u8 pad34[0x18];
    s32 w4c;
    u8 pad50[2];
    s16 h52;
} O0205E968;

extern s16 data_02119158[];
extern void sub_0205ea80(void);
extern s32 sub_0202a7c4(s32, s32, void (*)(void));
extern s32 sub_0202b93c(s16, s16, s16, s16, s32, s32);
extern s32 func_arm9_02082478_r(s32);
extern void sub_0204c8ac_r(s32, s32, s16);
extern void sub_0207c034(s32, s16, s16);
extern u16 sub_0207a944(u16, s16, s32, u16, u16);

void func_arm9_0205E968(O0205E968 *o)
{
    s32 i;
    s32 k;

    o->h52 = 0;
    o->w4c = sub_0202a7c4(0x30, 0, sub_0205ea80);
    i = 0;
    k = i;
    do {
        sub_0202b93c(data_02119158[k], data_02119158[k + 1], data_02119158[k + 2], data_02119158[k + 3], 0, o->w4c);
        i++;
        k += 4;
    } while (i < 5);
    func_arm9_02082478_r(o->w4c);
    sub_0204c8ac_r(o->h52 + 0x37, 1, 8);
    sub_0207c034(o->w20, 2, -1);
    o->w30 = sub_0207a944(0x1f6, 0xc8, 0x70, 2, 0);
    sub_0207c034(o->w30, 2, -1);
}
