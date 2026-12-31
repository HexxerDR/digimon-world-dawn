#include "types.h"
#include "ov03_hb.h"

typedef struct { u16 a; u16 b; } P2;
extern u8 *data_02253B5C;
extern P2 data_02250128[];
extern u8 data_02244F44[];
extern void sub_0224a320(void *, s32, s32 *, s32 *);
extern void sub_0224a3cc(s32, s32, s32, s32);
extern void sub_0224cc74(s32, void *);

void func_ov03_02245018(s32 a)
{
    s32 l[2];
    s32 i;

    sub_0224a320(*(void **)(data_02253B5C + 4), 0, &l[0], &l[1]);
    l[0] = l[0] - 8;
    if (l[0] > data_02250128[0].a) {
        for (i = 1; i < 5; i++) {
            sub_0224a3cc(((s32 *)data_02253B5C)[i], -1, l[0], data_02250128[i].b);
        }
        return;
    }
    l[0] = data_02250128[0].a;
    for (i = 1; i < 5; i++) {
        sub_0224a3cc(((s32 *)data_02253B5C)[i], -1, l[0], data_02250128[i].b);
    }
    sub_0224cc74(a, data_02244F44);
}
