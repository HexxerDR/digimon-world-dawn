#include "types.h"
#include "arm9_cb.h"

typedef struct CbTimer {
    s16 w0;
    s16 cnt;
    s32 p;
} CbTimer;

extern CbTimer g_0217EA10;

void func_arm9_02067C30(void)
{
    g_0217EA10.cnt--;
    if (g_0217EA10.cnt > 0) {
        return;
    }
    func_arm9_0208244C(0x11e);
    g_0217EA10.p = 0;
    g_0217EA10.cnt = 0;
}
