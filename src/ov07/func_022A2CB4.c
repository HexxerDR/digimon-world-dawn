#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad[3];
    u8 b3;
} Ent022A2CB4;

void func_ov07_022A2B94(u16 *);
Ent022A2CB4 *func_022A2E4C(s32);

void func_ov07_022A2CB4(u16 *a)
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
                        Ent022A2CB4 *e = func_022A2E4C(x);
                        Ent022A2CB4 *f = func_022A2E4C(y);
                        if (e->b3 < f->b3) {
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
