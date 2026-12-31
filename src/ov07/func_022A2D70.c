#include "types.h"
#include "ov07_u.h"

typedef struct {
    u32 lo : 20;
    u32 key : 10;
    u32 hi : 2;
} Ent022A2D70;

void func_ov07_022A2B94(u16 *);
Ent022A2D70 *sub_02033c34(s32);

void func_ov07_022A2D70(u16 *a)
{
    s16 i;
    s16 j;

    func_ov07_022A2B94(a);
    i = 0;
    do {
        j = 500;
        if (i < 500) {
            do {
                u16 x = a[j];
                u16 y = a[j - 1];
                if ((s16)x >= 0) {
                    if ((s16)y < 0) {
                        a[j] = y;
                        a[j - 1] = x;
                    } else {
                        Ent022A2D70 *e = sub_02033c34(x);
                        Ent022A2D70 *f = sub_02033c34(y);
                        if (e->key > f->key) {
                            u16 t = a[j];
                            a[j] = a[j - 1];
                            a[j - 1] = t;
                        }
                    }
                }
                j--;
            } while (i < j);
        }
        i = i + 1;
    } while (i < 0x1f5);
}
