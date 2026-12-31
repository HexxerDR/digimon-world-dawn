#include "types.h"

/* NNS_G2dBindAnimCtrl (newer NitroSystem): stores the sequence, then tail-calls the state reset. */
void sub_020c7c0c(u8 *);

void func_arm9_020C7BFC(u8 *animCtrl, const void *seq)
{
    *(const void **)(animCtrl + 0x18) = seq;
    sub_020c7c0c(animCtrl);
}
