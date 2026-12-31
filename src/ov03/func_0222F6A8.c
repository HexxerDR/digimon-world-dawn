#include "types.h"
#include "ov03_hb.h"

typedef struct {
    u8 pad[8];
    void *p;
} S_0222F6A8;

typedef struct {
    u16 a;
    u16 b;
} S_0224F794;

extern S_0222F6A8 *data_022539E8;
extern S_0224F794 data_0224F794;
extern u8 data_0222F64C[];
extern void sub_0224a320(void *, s32, s32 *, s32 *);
extern void sub_0222f71c(void);
extern void sub_0224cc74(s32, void *);

void func_ov03_0222F6A8(s32 a)
{
    s32 x;
    s32 y;
    sub_0224a320(data_022539E8->p, 0, &x, &y);
    y = y - 4;
    sub_0222f71c();
    if (y > data_0224F794.b) {
        return;
    }
    sub_0222f71c();
    sub_0224cc74(a, data_0222F64C);
}
