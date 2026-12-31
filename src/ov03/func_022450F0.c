#include "types.h"
extern void func_ov03_02245018(void);

typedef struct { u16 a; u16 b; } T;
typedef struct { s32 p[5]; } S;
extern u8 *data_02253B5C;
extern T data_02250128[];
extern void sub_0224a320(void *, s32, s32 *, s32 *);
extern void sub_0224a3cc(s32, s32, s32, s32);
extern void sub_0224cc74(s32, void *);

void func_ov03_022450F0(s32 p)
{
    s32 a;
    s32 b;
    s32 i;

    sub_0224a320(*(void **)(data_02253B5C + 8), 0, &a, &b);
    a = a - 8;
    if (a > data_02250128[1].a) {
        for (i = 2; i < 5; i++) {
            sub_0224a3cc(((S *)data_02253B5C)->p[i], -1, a, data_02250128[i].b);
        }
        return;
    }
    a = data_02250128[1].a;
    for (i = 2; i < 5; i++) {
        sub_0224a3cc(((S *)data_02253B5C)->p[i], -1, a, data_02250128[i].b);
    }
    sub_0224cc74(p, (void *)func_ov03_02245018);
}

