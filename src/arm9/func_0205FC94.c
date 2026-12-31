#include "types.h"
#include "arm9_j.h"

u8 *sub_0208245c(void);
void sub_0205fcd4(u8 *);
void sub_0205fd44(u8 *);

void func_arm9_0205FC94(void)
{
    u8 *p;
    u16 v;
    p = sub_0208245c();
    v = *(u16 *)(p + 0x1c);
    if (v != 0) {
        if (v == 1) {
            return;
        }
        return;
    }
    if (*(s16 *)(p + 0x3c) != *(s16 *)(p + 0x3e)) {
        sub_0205fcd4(p);
    }
    sub_0205fd44(p);
}
