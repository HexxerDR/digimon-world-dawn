#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad[0x30];
    s32 h30;
    s16 h34;
} Obj02292AC0;

extern s16 g_022A4478[];

void sub_02292c68(void);

void func_ov07_02292AC0(Obj02292AC0 *o)
{
    s32 i;
    s32 j;
    o->h30 = func_0202A7C4(0x20, o->h34, sub_02292c68);
    i = 0;
    j = 0;
    do {
        func_0202B93C(g_022A4478[j], g_022A4478[j + 1], g_022A4478[j + 2], g_022A4478[j + 3], 0, o->h30);
        i++;
        j += 4;
    } while (i < 3);
    sub_0207a6a4(0x1fb, 0x20, 0x38, 0, 0, 0);
    sub_0207c034(0, 0, -1);
    sub_0207a6a4(0x1fb, 0x70, 0x20, 0, 0, 1);
    sub_0207c034(1, 2, -1);
    sub_0207a6a4(0x1fb, 0xa0, 0x38, 0, 0, 2);
    sub_0207c034(2, 4, -1);
    switch (o->h34) {
    case 0:
        sub_0207c034(0, 1, -1);
        break;
    case 1:
        sub_0207c034(1, 3, -1);
        break;
    case 2:
        sub_0207c034(2, 5, -1);
        break;
    }
}
