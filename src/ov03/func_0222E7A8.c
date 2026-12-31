#include "types.h"

s32 func_02006B84(void);
void func_02006B98(s32 e);
extern s32 data_0225251C[];
extern s32 data_02252518[];
extern s32 data_0225254C[];

s32 func_ov03_0222E7A8(void)
{
    s32 r;
    s32 idx;
    s32 e;

    e = func_02006B84();
    idx = data_0225251C[0];
    if (data_02252518[0] == idx) {
        r = 0;
    } else {
        r = data_0225254C[idx];
        idx++;
        data_0225251C[0] = idx;
        if (idx >= 4) {
            data_0225251C[0] = 0;
        }
    }
    func_02006B98(e);
    return r;
}

