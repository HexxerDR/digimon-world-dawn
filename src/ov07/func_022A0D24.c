#include "types.h"
#include "ov07_i.h"

void func_0204F99C(void);

void func_ov07_022A0D24(u8 *p)
{
    if (p[0x5f] == 0xff) {
        return;
    }
    func_0204F99C();
    p[0x5f] = 0xff;
}
