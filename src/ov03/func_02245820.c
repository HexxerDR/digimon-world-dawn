#include "types.h"
#include "ov03_hb.h"

extern u8 *data_02253B5C;
typedef struct { u16 a; u16 b; } P2;
extern P2 data_02250128[];
extern u8 data_0224573C[];
extern void sub_0224a320(void *, s32, s32 *, s32 *);
extern void sub_0224a3cc(s32, s32, s32, s32);
extern void sub_0224cc74(s32, void *);

void func_ov03_02245820(s32 a)
{
    s32 l[2];
    s32 i;

    sub_0224a320(*(void **)(data_02253B5C + 0), 0, &l[0], &l[1]);
    l[0] = l[0] + 8;
    if (l[0] < data_02250128[0].a || l[0] > 0x100) {
        for (i = 0; i < 5; i++) {
            sub_0224a3cc(((s32 *)data_02253B5C)[i], -1, l[0], data_02250128[i].b);
        }
        return;
    }
    l[0] = data_02250128[0].a;
    for (i = 0; i < 5; i++) {
        sub_0224a3cc(((s32 *)data_02253B5C)[i], -1, l[0], data_02250128[i].b);
    }
    sub_0224cc74(a, data_0224573C);
}

