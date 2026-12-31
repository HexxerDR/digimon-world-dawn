#include "types.h"
#include "ov01_w.h"

extern u8 DAT_02227BF4[];

u8 *sub_0208245c(void);
void sub_0204c8ac(s16 a, s16 b, s16 c);
void sub_0204c1fc(void);
void sub_020823d8(u32 p);

void func_ov01_021FFAF8(void)
{
    u8 *p;
    s16 v;
    s16 lim;

    p = sub_0208245c();
    *(s16 *)(DAT_02227BF4 + 6) = *(s16 *)(DAT_02227BF4 + 6) + *(s16 *)(p + 0x1e);
    lim = *(s16 *)(p + 0x1c);
    v = *(s16 *)(DAT_02227BF4 + 6);
    if ((v < lim && *(s16 *)(p + 0x1e) < 0) || (v > lim && *(s16 *)(p + 0x1e) > 0)) {
        *(s16 *)(DAT_02227BF4 + 6) = lim;
        sub_0204c8ac(*(s16 *)(p + 0x20), *(s16 *)(p + 0x22), lim);
        sub_0204c1fc();
        sub_020823d8((u32)p);
        return;
    }
    sub_0204c8ac(*(s16 *)(p + 0x20), *(s16 *)(p + 0x22), v);
    sub_0204c1fc();
}
