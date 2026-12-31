#include "types.h"
#include "nitro_oam.h"

typedef struct {
    u32 pad0;
    GXOamAttr *cursor;
    u8 digits[12];
    u8 group;
} S_0223B19C;

extern S_0223B19C *data_02253ADC;
extern const u8 data_0224FDB0[12];

/* sceneseteditaddress.c of the DWC utility (pokebw2 lib/dwcutilui): dispCaret,
   moves the cursor under the last digit of its number */
void func_ov03_0223B19C(void)
{
    s32 group = data_02253ADC->group;

    if (group > 3) {
        group = 3;
    }
    DWCUtilOam_SetPosition(data_02253ADC->cursor, data_0224FDB0[group * 3 + 2], 0x28);
}
