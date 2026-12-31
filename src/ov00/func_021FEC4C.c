#include "types.h"
#include "ov00_t.h"

extern s32 D_022141EC;
extern s32 *sub_0208245c(void);
extern void sub_0207ad14(s32);
extern void func_020823E8(s32);

void func_ov00_021FEC4C(void)
{
    s32 h;
    if (D_022141EC == 0) return;
    h = sub_0208245c()[9];
    if (h != -1) {
        sub_0207ad14(h);
    }
    func_020823E8(D_022141EC);
    D_022141EC = 0;
}
