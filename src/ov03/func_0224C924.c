#include "types.h"
#include "ov03_h.h"

s32 sub_0200d46c(s32 *);
void func_0200D4F8(s32);

void func_ov03_0224C924(void)
{
    s32 v;
    if (sub_0200d46c(&v) != 0) {
        return;
    }
    if (v == 0xf) {
        return;
    }
    func_0200D4F8(0xf);
}
