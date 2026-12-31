#include "types.h"

typedef struct {
    u16 ids[8];
    s32 vals[8];
    u16 h30[8];
    u16 h40[8];
    u16 h50[5];
    u16 h5a[5];
    s32 w64[5];
} Sub02074040;

typedef struct {
    u8 pad0[0x24c];
    Sub02074040 sub;
    u16 h2c4;
    u16 h2c6;
    s32 w2c8;
} Work02074040;

extern Work02074040 g_arm9_0217EA10;
extern void sub_0207ac54(s32);
extern void sub_02073fd4(s32);
extern void sub_02032ea0(void);

static inline void clearAll(void)
{
    Sub02074040 *t = &g_arm9_0217EA10.sub;
    s32 i;

    for (i = 0; i < 8; i++) {
        t->ids[i] = 0xffff;
        t->vals[i] = 0;
        t->h30[i] = 0;
        t->h40[i] = 0;
    }
}

void func_arm9_02074040(void)
{
    s32 i;
    Sub02074040 *t = &g_arm9_0217EA10.sub;

    sub_0207ac54(g_arm9_0217EA10.w2c8);
    g_arm9_0217EA10.w2c8 = -1;
    g_arm9_0217EA10.h2c4 = 0;
    g_arm9_0217EA10.h2c6 = 0;
    for (i = 0; i < 5; i++) {
        sub_0207ac54(t->w64[i]);
        t->w64[i] = -1;
        t->h50[i] = 0;
        t->h5a[i] = 0;
    }
    sub_02073fd4(0);
    sub_02073fd4(1);
    sub_02073fd4(2);
    sub_02073fd4(3);
    sub_02073fd4(4);
    sub_02073fd4(5);
    sub_02032ea0();
    clearAll();
}

