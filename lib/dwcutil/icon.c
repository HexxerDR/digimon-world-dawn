/* ov03_02230108: the signal strength at the top right of the Wi-Fi setup screen (icon.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib_h.h"
#include "ov03_util.h"

typedef struct {
    Ov03Oam *oam;
    Ov03Task *task;
    s8 set;
} Ov03Icon;

void func_ov03_02230108(Ov03Task *task, void *arg);

const u8 data_0224F828[2][4] = { { 0x18, 0x17, 0x16, 0x15 }, { 0x5f, 0x5e, 0x5d, 0x5c } }; /* the cell of each link level */
const Ov03Point data_0224F824 = { 229, 38 };
Ov03Icon *data_02253A38;

/* 0x02230224 DWCi_ICONlInit */
void func_ov03_02230224(s32 set)
{
    if (data_02253A38 != 0) {
        return;
    }
    data_02253A38 = func_ov03_0224BB48(sizeof(Ov03Icon), 4);
    data_02253A38->set = set;
    data_02253A38->oam = func_ov03_0224A998(0, data_0224F828[set][0]);
    Ov03SetObjPosition(data_02253A38->oam, data_0224F824.x, data_0224F824.y);
    Ov03SetObjPriority(data_02253A38->oam, 2);
    data_02253A38->task = func_ov03_0224CD08(0, func_ov03_02230108, 0, 120);
}

/* 0x022301D8 DWCi_ICONlEnd */
void func_ov03_022301D8(void)
{
    if (data_02253A38 != 0) {
        func_ov03_0224CC48(0, data_02253A38->task);
        func_ov03_0224C4B8(data_02253A38->oam);
        func_ov03_0224BAD4(&data_02253A38);
    }
}

/* 0x02230108 taskRenew: the interrupts are off while the link level is read */
void func_ov03_02230108(Ov03Task *task, void *arg)
{
    s32 level = 0;
    u16 ime = reg_OS_IME;

    reg_OS_IME = 0;
    if (sub_020110c0() != 0x8000) {
        level = sub_02011018();
    }
    (void)reg_OS_IME;
    reg_OS_IME = ime;
    func_ov03_0224A9D0(0, data_0224F828[data_02253A38->set][level], data_02253A38->oam);
    Ov03SetObjPosition(data_02253A38->oam, data_0224F824.x, data_0224F824.y);
    Ov03SetObjPriority(data_02253A38->oam, 2);
}
