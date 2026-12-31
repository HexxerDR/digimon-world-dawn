#include "types.h"
#include "ov11_y.h"

void sub_0201a154(s32, s32, s32);
s32 *sub_02032e88(void);
s32 sub_02032e94(void);
u8 *sub_022a90a4(s32);
s32 sub_020330f0(s32);
s32 sub_020331d4(s32);

void func_ov11_022A8C50(u16 *out)
{
    s32 cnt;
    s32 *list;
    s32 n;
    s32 k;
    s32 a;
    s32 b;

    sub_0201a154((s32)out, -1, 0x614);
    list = sub_02032e88();
    n = sub_02032e94();
    cnt = 0;
    k = 0;
    if (n > 0) {
        do {
            if (sub_022a90a4(list[k])[0x3b] != 0) {
                a = sub_020330f0(list[k]);
                b = sub_020331d4(list[k]);
                if (a != 0 || b != 0) {
                    out[cnt] = (u16)list[k];
                } else {
                    out[cnt] = 0xfffe;
                }
                cnt++;
            }
            k++;
        } while (k < n);
    }
}
