#include "types.h"

/* Thumb. State check on the word at 0x02252478: in state 3 runs func_02084544, otherwise func_0222AE8C.
   A passing check sets the state to 2 and returns 1. */
extern s32 data_02252478;
extern s32 func_02006B84(void);
extern void func_02006B98(s32 v);
extern s32 func_02084544(void);
extern s32 func_0222AE8C(void);

s32 func_ov03_0222AC40(void) {
    s32 r4 = func_02006B84();
    if (data_02252478 == 3) {
        if (func_02084544() != 3) {
            func_02006B98(r4);
            return 0;
        }
        data_02252478 = 2;
        func_02006B98(r4);
        return 1;
    }
    if (func_0222AE8C() == 1) {
        data_02252478 = 2;
        func_02006B98(r4);
        return 1;
    }
    func_02006B98(r4);
    return 0;
}
