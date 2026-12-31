#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad[0x3b];
    u8 flag;
} Ent022A2B94;

void func_0201A154(void *, s32, s32);
Ent022A2B94 *func_022A2E4C(s32);
s32 sub_020330f0(s32);
s32 sub_020331d4(s32);

void func_ov07_022A2B94(u16 *out)
{
    s32 i;
    s32 n;
    s32 a;
    s32 b;

    func_0201A154(out, -1, 0x3ea);
    n = 0;
    i = 0;
    do {
        if (func_022A2E4C(i)->flag != 0) {
            a = sub_020330f0(i);
            b = sub_020331d4(i);
            if (a != 0 || b != 0) {
                out[n] = i;
            } else {
                out[n] = 0xfffe;
            }
            n++;
        }
        i++;
    } while (i < 0x1f5);
}
