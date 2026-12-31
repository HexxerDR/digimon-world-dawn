#include "types.h"
#include "arm9_cb.h"

u16 *func_arm9_0205F528(u16 v)
{
    u16 *base = data_02139EC0;
    s32 i = sub_0205f4f4(v);

    if (i != -1) {
        return base + i;
    }
    i = sub_0205f4bc(i);
    if (i == -1) {
        return 0;
    }
    base[i] = v;
    return base + i;
}
