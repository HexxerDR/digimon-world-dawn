#include "types.h"
#include "arm9_j.h"

void sub_02032EAC(s32 a);
void sub_02033CDC(void);
void sub_02032EFC(s32 a);

void func_arm9_02033CAC(void) {
    s32 i = 0;
    do {
        sub_02032EAC(i);
        sub_02033CDC();
        sub_02032EFC(i);
        sub_02033CDC();
        i++;
    } while (i < 3);
}
