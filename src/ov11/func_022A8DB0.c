#include "types.h"
#include "ov11_y.h"

void sub_022a8bcc(u16 *);
typedef struct { u32 lo : 20; u32 key : 10; u32 hi : 2; } KeyWord;
KeyWord *sub_02033c34_u16(u16);

void func_ov11_022A8DB0(u16 *arr)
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
                    if (sub_02033c34_u16(a)->key > sub_02033c34_u16(b)->key) {
                        u16 t = arr[j];
                        arr[j] = arr[j - 1];
                        arr[j - 1] = t;
                    }
                }
            }
        }
    }
}
