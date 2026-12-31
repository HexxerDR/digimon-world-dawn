#include "types.h"

/* newer-version name: readTouch */

typedef struct {
    u16 x;
    u16 y;
    u16 touch;
    u16 validity;
} Ov03TpSample;

typedef struct {
    u16 x;
    u16 y;
} Ov03Pt;

typedef struct {
    Ov03TpSample samples[5];
    Ov03Pt point;
    Ov03Pt prevPoint;
    u8 pad30[8];
    u8 touching : 1;
    u8 trigger : 1;
    u8 repeat : 1;
    u8 release : 1;
} Ov03TouchIn;

extern Ov03TouchIn *data_02253BB4;
extern u8 data_02253BB0;

s32 sub_0200cb30(void);
void sub_0200c790(void *, void *);
void sub_0224b704(s32, s32, void *);
s32 sub_02000d40(s32, s32);

void func_ov03_0224BF3C(void)
{
    s32 i;
    BOOL wasTouching = data_02253BB4->touching ? TRUE : FALSE;
    u8 touching = FALSE;
    s32 index = sub_0200cb30();
    Ov03Pt point;

    data_02253BB4->prevPoint = data_02253BB4->point;
    for (i = 0; i < 4; i++, index = sub_02000d40(index + 4, 5)) {
        Ov03TpSample *sample = &data_02253BB4->samples[index];

        if (sample->touch == 1 && sample->validity == 0) {
            touching = TRUE;
            sub_0200c790(&point, sample);
            sub_0224b704(point.x, point.y, &data_02253BB4->point.x);
            break;
        }
    }
    data_02253BB4->trigger = touching & (touching ^ wasTouching);
    data_02253BB4->release = (touching ^ wasTouching) & wasTouching;
    data_02253BB4->touching = touching;
    data_02253BB4->repeat = data_02253BB4->trigger;
    if (!touching) {
        data_02253BB0 = 0;
        return;
    }
    data_02253BB0++;
    if (data_02253BB0 == 0x28) {
        data_02253BB4->repeat = TRUE;
    } else if (data_02253BB0 == 0x2f) {
        data_02253BB4->repeat = TRUE;
        data_02253BB0 = 0x28;
    }
}