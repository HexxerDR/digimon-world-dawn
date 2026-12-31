#include "types.h"
#include "ov16_g.h"

void sub_0204b934(u8, u16);
void sub_0204b99c(u8, u16);
void sub_0204d030(u8);
void sub_0204d044(u8);

typedef struct {
    u8 pad[0x22];
    u8 f22;
    u8 f23;
    u8 f24;
    u8 f25;
} Ov16G5A68;

void func_ov16_022A5A68(Ov16G5A68 *p)
{
    sub_0204b934(3, p->f22);
    sub_0204b99c(3, p->f23);
    sub_0204d030(p->f24);
    sub_0204d044(p->f25);
}
