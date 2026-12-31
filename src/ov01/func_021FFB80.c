#include "types.h"

typedef struct { u8 pad0[0xc]; s32 fc; } T021FFB80;
extern T021FFB80 data_ov001_02227bf4;

void func_ov01_021FFB80(void)
{
    data_ov001_02227bf4.fc = 0;
}

