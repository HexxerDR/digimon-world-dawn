#include "types.h"
#include "arm9_cb.h"

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    u8 wc[4];
    u8 w10[4];
    u8 w14[4];
} X_020788B8;

typedef struct {
    u8 pad[0x1c];
    X_020788B8 *x;
} S_020788B8;

extern s32 *sub_0205adf0(s32);
extern s32 sub_02081f10(void *, s32);
extern s32 sub_02081e68(void *, s32);
extern s32 sub_02081fb8(void *, s32);

void func_arm9_020788B8(S_020788B8 *p)
{
    s32 *a = sub_0205adf0(0x59);
    p->x->w0 = sub_02081f10(p->x->wc, a[0]);
    p->x->w4 = sub_02081e68(p->x->w10, a[1]);
    p->x->w8 = sub_02081fb8(p->x->w14, a[2]);
}
