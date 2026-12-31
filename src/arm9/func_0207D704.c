#include "types.h"
#include "arm9_cb.h"

typedef void (*Fn_0207D704)(s32 *, s32);

s32 func_arm9_0207D704(s32 *p, s32 unused, Fn_0207D704 f)
{
    if (p != 0 && (f = (Fn_0207D704)p[0]) != 0) {
        do {
            if (f != (Fn_0207D704)-1 && (p[3] & 1) == 0) {
                f(p, p[2]);
            }
            p += 4;
            f = (Fn_0207D704)p[0];
        } while (f != 0);
    }
    return 1;
}
