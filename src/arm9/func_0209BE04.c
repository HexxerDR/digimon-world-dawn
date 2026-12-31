#include "types.h"

/* template: NNS_SndPlayerGetTick-style guard chain (snd_player.c), relative shape 0.76 */
extern s32 g_arm9_021F50BC[];

s32 func_0209BCA4(void);

s32 func_arm9_0209BE04(void)
{
    u8 *p;

    p = (u8 *)g_arm9_021F50BC[0];
    if (p == NULL) {
        return 0;
    }
    if (*(s32 *)p == 0) {
        return 0;
    }
    *(u16 *)(p + 4) = 3;
    func_0209BCA4();
    return 1;
}
