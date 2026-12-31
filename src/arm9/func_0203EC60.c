#include "types.h"
#include "arm9_ca.h"

typedef struct {
    u8 pad[0x18];
    u16 *p;
} S0203EC50;

void func_arm9_0203EC60(S0203EC50 *a)
{
    u16 *p = a->p;
    a->p = p - *p;
    func_arm9_0203EC50(a);
}
