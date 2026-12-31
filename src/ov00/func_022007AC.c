#include "types.h"
#include "ov00_t.h"

extern void sub_022006a8(void);
extern void sub_02200c28(void);
extern void sub_0202eb88(s32);
extern void sub_0204b64c(s32, s16, s16);
extern void sub_021fe6dc(void);

void func_ov00_022007AC(void)
{
    sub_022006a8();
    sub_02200c28();
    sub_0202eb88(2);
    sub_0204b64c(0, 0, 0);
    sub_0204b64c(1, 0, 0);
    sub_0204b64c(2, 0, 0);
    sub_0204b64c(3, 0, 0);
    sub_021fe6dc();
}
