#include "types.h"
#include "ov03_h.h"

extern u8 *data_02253AD4;
void sub_02243320(s32, s32, s32);

/* scenesetaplist.c of the DWC utility (pokebw2 lib/dwcutilui): dispPushButton,
   lights up the button: its row of the palette */
void func_ov03_02238AC4(void)
{
    u8 rows[] = { 2 };

    sub_02243320(*(s32 *)(data_02253AD4 + 8), rows[0], rows[0]);
}
