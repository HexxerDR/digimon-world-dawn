#include "types.h"

extern u8 *data_02253B64;
extern u8 data_0225020A[];
extern u8 data_022466B0[];
extern u8 data_02246728[];
extern void sub_0224a320(void *, s32, s32 *, s32 *);
extern void sub_022464fc(s32);
extern s32 sub_0224cd08(s32, void *, s32, s32);
extern void sub_0224cc54(s32, s32);

void func_ov03_02246880(s32 p)
{
    s32 a;
    s32 b;
    s32 t;
    s32 r;

    sub_0224a320(*(void **)data_02253B64, 0, &a, &b);
    b = b - 0xc;
    t = *(u16 *)(data_0225020A + (data_02253B64[0x1c] << 2));
    if (b > t) {
        sub_022464fc(b);
        return;
    }
    sub_022464fc(t);
    if (data_02253B64[0x1c] == 5) {
        r = sub_0224cd08(0, data_022466B0, 0, 0x78);
        *(s32 *)(data_02253B64 + 0x14) = r;
    } else {
        r = sub_0224cd08(0, data_02246728, 0, 0x78);
        *(s32 *)(data_02253B64 + 0x14) = r;
    }
    sub_0224cc54(1, p);
}
