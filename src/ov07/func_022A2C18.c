#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad[0x3b];
    u8 flag;
} Ent022A2C18;

void func_0201A154(void *, s32, s32);
s32 *sub_02032e88(void);
s32 sub_0202a560(void);
Ent022A2C18 *func_022A2E4C(s32);
s32 sub_020330f0(s32);
s32 sub_020331d4(s32);

void func_ov07_022A2C18(u16 *out)
{
    s32 n;
    s32 *list;
    s32 cnt;
    s32 i;
    s32 a;
    s32 b;

    func_0201A154(out, -1, 0x3ea);
    list = sub_02032e88();
    cnt = sub_0202a560();
    n = 0;
    i = 0;
    if (cnt > 0) {
        do {
            if (func_022A2E4C(list[i])->flag != 0) {
                a = sub_020330f0(list[i]);
                b = sub_020331d4(list[i]);
                if (a != 0 || b != 0) {
                    out[n] = list[i];
                } else {
                    out[n] = 0xfffe;
                }
                n++;
            }
            i++;
        } while (i < cnt);
    }
}
