#include "types.h"
#include "ov11_y.h"

void sub_022a8bcc(u16 *);
u8 *sub_022a90a4_u16(u16);

void func_ov11_022A8CEC(u16 *arr)
{
    s16 i;
    s16 j;
    u16 a;
    u16 b;

    sub_022a8bcc(arr);
    for (i = 0; i < 0x30a; i++) {
        for (j = 0x309; i < j; j--) {
            a = arr[j];
            b = arr[j - 1];
            if ((s16)a >= 0) {
                if ((s16)b < 0) {
                    arr[j] = b;
                    arr[j - 1] = a;
                } else {
                    if (sub_022a90a4_u16(a)[3] < sub_022a90a4_u16(b)[3]) {
                        u16 t = arr[j];
                        arr[j] = arr[j - 1];
                        arr[j - 1] = t;
                    }
                }
            }
        }
    }
}
