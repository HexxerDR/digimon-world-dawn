#include "types.h"
#include "ov00_t.h"

extern void sub_0220062c(void);
extern void sub_02200bec(void);
extern void sub_0202eb88(s32);
extern void sub_0204b62c(s32, s16, s16);

void func_ov00_02200754(void)
{
    sub_0220062c();
    sub_02200bec();
    sub_0202eb88(1);
    sub_0204b62c(0, 0, 0);
    sub_0204b62c(1, 0, 0);
    sub_0204b62c(2, 0, 0);
    sub_0204b62c(3, 0, 0);
}
