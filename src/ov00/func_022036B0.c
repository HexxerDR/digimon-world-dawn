#include "types.h"
#include "ov00_t.h"

extern struct { u8 pad[0x58]; u16 v; } D_0213ABC8;
extern u16 func_0203E58C(void);

void func_ov00_022036B0(void)
{
    D_0213ABC8.v = func_0203E58C();
}
