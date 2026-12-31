#include "types.h"
extern void func_ov03_02245574(void);

extern s32 *data_02253B5C;
typedef struct { u16 a; u16 b; } E4;
extern E4 data_02250128[];
extern void sub_0224a320(void *, s32, s32 *, s32 *);
extern void sub_0224a3cc(s32, s32, s32, s32);
extern void sub_0224cc74(s32, void *);

void func_ov03_02245658(s32 a)
{
    s32 v[2];
    s32 i;
    s32 t;

    sub_0224a320((void *)data_02253B5C[2], 0, &v[0], &v[1]);
    v[0] = v[0] + 8;
    t = data_02250128[2].a;
    if (v[0] < t || v[0] > 0x100) {
        for (i = 2; i < 5; i++) {
            sub_0224a3cc(data_02253B5C[i], -1, v[0], data_02250128[i].b);
        }
        return;
    }
    v[0] = t;
    for (i = 2; i < 5; i++) {
        sub_0224a3cc(data_02253B5C[i], -1, v[0], data_02250128[i].b);
    }
    sub_0224cc74(a, (void *)func_ov03_02245574);
}
