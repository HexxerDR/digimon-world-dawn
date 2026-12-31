#include "types.h"
#include "ov11_y.h"

typedef struct { u16 a; u16 b; u16 c; u16 d; } R8;
void sub_0204ff5c(u8, s32, R8, s32, s32);
void sub_0204ff40(u8);

void func_ov11_022A75D8(u8 *obj, s32 flag)
{
    R8 r;
    if (flag == 0) {
        r.a = 0x11;
        r.b = 0x20;
        r.c = 0x1a;
        r.d = 4;
        sub_0204ff5c(obj[0x97], 0, r, 0, 0);
    } else {
        r.a = 0x11;
        r.b = 0x1c;
        r.c = 0x1a;
        r.d = 4;
        sub_0204ff5c(obj[0x97], 0, r, 0, 0);
    }
    sub_0204ff40(obj[0x97]);
}
