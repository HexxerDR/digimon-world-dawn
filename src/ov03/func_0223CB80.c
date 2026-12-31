#include "types.h"

extern u16 data_02253AF0;
extern u8 *data_02253AF4;
extern void sub_02243a58(void);
extern void sub_0222fd60(void);
extern s32 sub_02000d40(s32, s32);
extern void sub_0223d00c(void);
extern void sub_0223d8d0(void);
extern void sub_02243a88(s32);
extern void sub_02243a70(void);
extern void sub_0223c938(void);
extern void sub_0224cc54(s32, s32);

void func_ov03_0223CB80(s32 a)
{
    s32 r;
    s32 t;
    sub_02243a58();
    sub_0222fd60();
    data_02253AF0 = data_02253AF0 + 6;
    r = sub_02000d40(data_02253AF0, 0x1d);
    if (r >= 6) {
        sub_0223d00c();
        return;
    }
    data_02253AF0 = data_02253AF0 - r;
    sub_0223d8d0();
    t = data_02253AF0 * 0x37;
    sub_02243a88(t / 0x91);
    sub_02243a70();
    sub_0223c938();
    *(s32 *)(data_02253AF4 + 0x38) = 0;
    sub_0224cc54(0, a);
}
