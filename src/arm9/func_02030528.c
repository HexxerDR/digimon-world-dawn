#include "types.h"
#include "arm9_ca.h"
extern s32 sub_020cd7fc(s32);
s32 func_arm9_02030528(s32 a)
{
 s32 r1; s32 r2;
 if (func_arm9_02032AE4() == 0) return 99;
 r1 = sub_02030b2c(a); r2 = sub_020cd7fc(a);
if (r1 != -1) return 1; if (r2 != 0) return 0; return 2;
}
