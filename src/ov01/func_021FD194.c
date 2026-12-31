#include "types.h"
#include "ov01_w.h"

extern s16 DAT_022074C0[];
typedef struct { s16 h0, h2, h4, h6, h8; } S0221A950;
extern S0221A950 DAT_0221A950;

void sub_0208244c(u32 a);
void sub_0204b934(u8 a, u16 b);
void sub_0204b99c(u8 a, u16 b);
void sub_0207ad14(u32 a);
void sub_0207ac54(u32 a);

void func_ov01_021FD194(void)
{
    sub_0208244c(0x122);
    if (DAT_022074C0[0] >= 0) {
        sub_0204b934(4, (u16)DAT_022074C0[0]);
        DAT_022074C0[0] = -1;
    }
    DAT_0221A950.h6 = 0;
    DAT_0221A950.h2 = 0;
    if (DAT_022074C0[1] >= 0) {
        sub_0204b99c(4, (u16)DAT_022074C0[1]);
        DAT_022074C0[1] = -1;
    }
    DAT_0221A950.h8 = 0;
    DAT_0221A950.h4 = 0;
    sub_0207ad14(0x80);
    sub_0207ad14(0x81);
    sub_0207ad14(0x82);
    sub_0207ac54(0x80);
    sub_0207ac54(0x81);
    sub_0207ac54(0x82);
}
