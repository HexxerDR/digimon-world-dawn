#include "types.h"
#include "arm9_aa.h"

typedef struct {
    u8 pad0[0x60];
    s32 w60;
    u8 pad64[0];
} Sub77138;

typedef struct {
    u8 pad0[0x20];
    u8 *p20;
    u8 pad24[0x1c];
    s16 h40;
} Obj77138;

typedef struct { u16 h[6]; } Tab6U;
typedef struct { s16 h[6]; } Tab6S;

extern u8 g_arm9_021192A8[];
extern void sub_020770e4();
extern s32 sub_0203df2c(s32);
extern s32 sub_020743d4();
extern void sub_02051bc4(u8 *);
extern void sub_0201a154(u8 *, s32, s32);
extern void sub_02051330(u8 *);
extern s32 sub_02052a0c(u8 *, s32, u16, s32);
extern void sub_02052474(s32, s32, u8 *);

void func_arm9_02077138(Obj77138 *o, s32 idx)
{
    Tab6U a;
    Tab6S b;
    s32 id;
    s32 x;
    u8 *q;
    s32 v;

    a = *(Tab6U *)(g_arm9_021192A8 + 0xc);
    b = *(Tab6S *)(g_arm9_021192A8 + 0x18);
    sub_020770e4();
    id = a.h[idx];
    v = sub_0203df2c(id);
    sub_020743d4();
    id = a.h[idx];
    if (*(s16 *)(o->p20 + 0x72) != 0 && *(s16 *)(o->p20 + 0x74) != 0) {
        sub_02051bc4(o->p20 + 0x60);
        sub_0201a154(o->p20 + 0x60, 0, 0x28);
    }
    q = o->p20 + 0x60;
    *(s16 *)(q + 4) = 2;
    *(s16 *)(q + 0xa) = o->h40;
    *(s16 *)(q + 0xc) = 0;
    *(s16 *)(q + 0x12) = 0x1e;
    x = 2;
    switch (id) {
    case 0x2a:
    case 0x2b:
        x = 4;
        break;
    }
    *(s16 *)(q + 0x14) = x;
    *(s32 *)(q + 0x1c) = -1;
    *(s32 *)(q + 0x20) = -1;
    *(s32 *)q = 4;
    sub_02051330(q);
    sub_02052a0c(q, v, 0, 0x270f);
    sub_02052474(1, b.h[idx], q);
}


