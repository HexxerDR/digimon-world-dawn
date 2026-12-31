#include "types.h"
#include "ov16_g.h"

void sub_0204f99c(u8);
void sub_0204f384(u8);

typedef struct {
    u8 pad[0x26];
    u8 f26;
    u8 f27;
    u8 f28;
    u8 f29;
} Ov16G5DE4;

void func_ov16_022A5DE4(Ov16G5DE4 *p)
{
    sub_0204f99c(p->f27);
    sub_0204f99c(p->f28);
    sub_0204f99c(p->f29);
    sub_0204f384(p->f26);
}
