#include "types.h"
#include "nitro_hwreg.h"

// DWCi_WINlInitEx (DWC utility UI dialog window; pokebw2 dwcutilui/window.c template)

typedef struct {
    void *frame;
    void *textObjects;
    void *buttons[2];
    void *text;
    void *task;
    u16 count;
    u8 pad1a;
    s8 choice;
    u8 layout;
    u8 pad1d;
    u8 fade;
} DWCUtilDialog;

extern DWCUtilDialog *data_02253B64;
extern void *data_02253A7C;
extern u8 data_022501A8[];
extern u8 data_02250198[];
extern u8 data_022501A0[];
extern u8 data_022501D0[][2];
extern u16 data_022501F0[][2];
extern u8 data_022501B0[];
extern void func_ov03_02246964(void *);
extern void func_ov03_02246880(void *);

u16 *sub_02234070(void *, s32, s32, s32);
void *sub_0224bb24(s32, s32);
void sub_0200283c(void *, s32, s32);
void *sub_0224a950(s32, s32, s32);
void sub_0224a3cc(void *, s32, s32, s32);
void sub_0224a358(void *, s32, s32);
void *sub_0224b4e8(s32, s32, s32, s32, s32 *, s32);
void *sub_0224a6b8(s32, s32, s32);
s32 sub_0222facc(void);
void sub_0224b034(void *, s32, s32, s32, s32, s32, s32, u16 *);
void sub_0224af84(void *, s32, s32, void *, s32);
void sub_0224b710(s32, s32, s32, s32);
void sub_0224b87c(s32, s32, void *);
void func_ov03_022464FC(s32);
void *sub_0224cd08(s32, void *, s32, s32);

void func_ov03_02246A40(s32 msgIndex, s32 layout, s32 fade, s32 slot, s32 value)
{
    u8 textEffects[6] = { 1, 1, 0, 0, 1, 1 };
    s32 textObjCount;
    u16 *str;
    s32 i;

    str = sub_02234070(data_02253A7C, msgIndex, slot, value);
    data_02253B64 = sub_0224bb24(sizeof(DWCUtilDialog), 4);
    data_02253B64->layout = layout;
    data_02253B64->choice = -2;
    data_02253B64->fade = fade;
    sub_0200283c((void *)REG_BLDCNT_ADDR, 0x1f, 0);
    data_02253B64->frame = sub_0224a950(0, data_02250198[layout], 0);
    sub_0224a3cc(data_02253B64->frame, -1, 0x100, 0);
    sub_0224a358(data_02253B64->frame, -1, 0);
    for (i = 0; i < data_022501A0[layout]; i++) {
        data_02253B64->buttons[i] = sub_0224a950(0, data_022501D0[layout][i], 0);
        sub_0224a3cc(data_02253B64->buttons[i], -1, 0x100, 0);
        sub_0224a358(data_02253B64->buttons[i], -1, 0);
    }
    data_02253B64->text = sub_0224b4e8(0, 0x20, 0xc, 1, &textObjCount, 0);
    data_02253B64->textObjects = sub_0224a6b8(0, textObjCount, 0);
    sub_0224b034(data_02253B64->text, 0, 0, data_022501F0[layout][0], data_022501F0[layout][1], 2,
                 sub_0222facc(), str);
    sub_0224af84(data_02253B64->text, 0x100, 0, data_02253B64->textObjects, 0);
    sub_0224b710(0, 0, 0x1f, 0);
    sub_0224b710(0, 1, 0x1f, textEffects[data_02253B64->layout]);
    sub_0224b710(0, 3, 0x1f, 1);
    sub_0224b87c(0, 1, data_022501B0);
    func_ov03_022464FC(0xc0);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0xe000) | (3 << 13);
    if (fade) {
        data_02253B64->task = sub_0224cd08(1, func_ov03_02246964, 0, 0x78);
    } else {
        data_02253B64->task = sub_0224cd08(1, func_ov03_02246880, 0, 0x78);
    }
}
