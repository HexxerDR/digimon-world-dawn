#include "types.h"
#include "arm9_j.h"

extern u32 sub_0208118c(void);
extern u32 sub_0208119c(void);

s32 func_arm9_02056B50(u32 a, u32 b, u32 c, u32 d)
{
    u32 u;
    u32 w;
    u = sub_0208118c();
    w = sub_0208119c();
    return a <= u && u <= c && b <= w && w <= d;
}
