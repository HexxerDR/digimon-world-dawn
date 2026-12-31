#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x24]; s32 f24; } S02082478;
extern S02082478 *sub_02082478(void);
extern s32 g_02298a58;

void func_ov06_02286C44(void)
{
    if (g_02298a58 == 0) {
        return;
    }
    sub_02082478()->f24 = 1;
}
