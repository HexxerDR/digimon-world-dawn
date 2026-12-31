#include "types.h"
#include "ov03_hb.h"

typedef struct {
    u8 pad[2];
    u16 f;
} S_02247440;

extern S_02247440 *data_02253B68;
extern s32 sub_0201490c(s32);

s32 func_ov03_02247440(void)
{
    u16 i;
    if (data_02253B68->f == 0) {
        return 0;
    }
    for (i = 1; i < 16; i++) {
        if (data_02253B68->f & (1 << i)) {
            if (sub_0201490c(i) == 0) {
                return 0;
            }
        }
    }
    return 1;
}
