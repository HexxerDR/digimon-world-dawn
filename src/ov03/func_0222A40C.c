#include "types.h"

extern void (*data_022522F0)(s32);

// Thumb; calls the function pointer stored in a global (passing the argument on) if it is set, returns 0.
s32 func_ov03_0222A40C(s32 a)
{
    void (*fn)(s32);
    fn = data_022522F0;
    if (fn != 0) {
        fn(a);
    }
    return 0;
}
