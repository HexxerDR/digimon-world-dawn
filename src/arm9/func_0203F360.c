#include "types.h"

extern s32 data_0211810C[];
extern void (*data_0211DA7C[])(void *);
extern s8 data_02118108[];
extern s32 func_arm9_02049800(void);
extern void sub_0202a610(s32);
extern void func_arm9_0203EC50(void *);
extern void sub_0203e534(void);

void func_arm9_0203F360(void *a)
{
    s32 i = func_arm9_02049800();
    if (data_0211810C[i] != 0x12) {
        sub_0202a610(data_0211810C[i]);
    }
    data_0211DA7C[i](a);
    if (data_02118108[i] != 0) {
        sub_0203e534();
        func_arm9_0203EC50(a);
    }
}
