#include "types.h"

// readKey-like (dwcutilui input.c)
typedef volatile u16 vu16;

typedef struct {
    u8 unk_00[0x30];
    u16 held;
    u16 pressed;
    u16 repeated;
    u16 released;
} Ov03KeyState;

extern Ov03KeyState *data_02253BB4;
extern u8 data_02253BB8[];

static inline u16 PAD_Read(void)
{
    return (u16)(((*(vu16 *)0x04000130 | *(vu16 *)0x027FFFA8) ^ 0x2FFF) & 0x2FFF);
}

void func_ov03_0224C0E4(void)
{
    u16 *held;
    s32 i;
    u16 pad;

    held = &data_02253BB4->held;
    pad = PAD_Read();
    data_02253BB4->pressed = (*held ^ pad) & pad;
    data_02253BB4->released = (pad ^ *held) & *held;
    data_02253BB4->held = pad;
    data_02253BB4->repeated = data_02253BB4->pressed;
    for (i = 0; i < 14; i++) {
        u16 bit = 1 << i;

        if (!(pad & bit)) {
            data_02253BB8[i] = 0;
        } else {
            data_02253BB8[i]++;
            if (data_02253BB8[i] == 0x28) {
                data_02253BB4->repeated |= bit;
            } else if (data_02253BB8[i] == 0x2F) {
                data_02253BB4->repeated |= bit;
                data_02253BB8[i] = 0x28;
            }
        }
    }
}
