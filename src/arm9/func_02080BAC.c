#include "types.h"
#include "arm9_lib9.h"

extern void sub_0200cfe4(void);
extern s32 sub_0200cf38(void *);
extern void sub_02006fdc(void);
extern void sub_0200cdf0(void *);
extern void sub_02081110(void);

void func_arm9_02080BAC(void)
{
    u32 buf[2];
    sub_0200cfe4();
    if (sub_0200cf38(buf) == 0) {
        sub_02006fdc();
    }
    sub_0200cdf0(buf);
    sub_02081110();
}
