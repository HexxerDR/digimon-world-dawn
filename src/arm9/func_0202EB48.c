#include "types.h"
#include "arm9_j.h"

void func_arm9_0202EA98(s32 a);

void func_arm9_0202EB48(void)
{
    s32 i;
    s32 j;
    s32 end;
    i = 0;
    do {
        func_arm9_0202EA98(i);
        i = i + 1;
    } while (i <= 0x45);
    j = 0xc1c;
    end = j + 0x63;
    do {
        func_arm9_0202EA98(j);
        j = j + 1;
    } while (j <= end);
}
