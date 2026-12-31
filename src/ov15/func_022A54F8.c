#include "types.h"
#include "ov15_l.h"

s32 sub_0208245c(void);
void sub_0204f99c(u8);
void sub_0204f25c(s32);
void sub_0204f384(u8);
void sub_0203ebc4(u8);

extern u32 data_022A57A0;

void func_ov15_022A54F8(void) {
    u8 *p = (u8 *)sub_0208245c();
    sub_0204f99c(p[0x35]);
    sub_0204f25c(2);
    sub_0204f384(p[0x34]);
    if (p[0x32] != 0xff) {
        sub_0203ebc4(p[0x32]);
    }
    data_022A57A0 = 0;
}
