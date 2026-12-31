#include "types.h"

typedef struct G { s32 grid[3][4]; s32 t[0x2f]; s32 u[4]; s32 v[2]; s32 w[4]; } G;
extern G *data_02253A3C;
extern void sub_0224cc54(s32, s32);
extern void sub_0224b4bc(s32);
extern void sub_0224a62c(s32);
extern void sub_0224c4b8(s32);
extern void func_0224BAD4(void *);

void func_ov03_022302FC(s32 a)
{
    s32 i;
    s32 k;
    s32 o;
    sub_0224cc54(0, a);
    for (i = 0; i < 3; i++) {
        for (k = 0; k < 4; k++) {
            sub_0224b4bc(data_02253A3C->grid[i][k]);
            if (i == 0) {
                sub_0224a62c(data_02253A3C->w[k]);
            }
        }
    }
    for (k = 0; k < 2; k++) {
        sub_0224a62c(data_02253A3C->v[k]);
    }
    for (k = 0; k < 4; k++) {
        sub_0224c4b8(data_02253A3C->u[k]);
    }
    for (k = 0; k < 0x2f; k++) {
        sub_0224c4b8(data_02253A3C->t[k]);
    }
    func_0224BAD4(&data_02253A3C);
}
