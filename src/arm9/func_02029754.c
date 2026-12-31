#include "types.h"
#include "arm9_lib9.h"

typedef void (*Fn)(void);
extern Fn data_0211CD9C[];

void func_arm9_02029754(void)
{
    Fn *p;
    for (p = data_0211CD9C; p != 0 && *p != 0; p++) {
        (*p)();
    }
}
