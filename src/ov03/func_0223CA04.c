#include "types.h"

typedef struct { u8 b[14]; } S14;
typedef struct { u16 a; u16 b; u16 c; u16 d; } E8;

extern u8 data_02253AE4;
extern u8 data_02253AEC;
extern S14 data_0224FE58;
extern E8 data_0224FEEC[];
extern void sub_0222fe8c(s32, u16, u16, u16);

void func_ov03_0223CA04(void)
{
    E8 q;
    S14 buf;
    s32 v;

    buf = data_0224FE58;
    v = buf.b[data_02253AE4];
    if (v >= 3) {
        sub_0222fe8c(3, data_0224FEEC[v].a, data_0224FEEC[v].c, data_0224FEEC[v].b);
        return;
    }
    q = data_0224FEEC[v];
    q.b = data_02253AEC * 0x1d + q.b;
    sub_0222fe8c(1, q.a, q.c, q.b);
}
