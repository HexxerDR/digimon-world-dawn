/* ov03_0224bc00: the keys and the touch screen for the Wi-Fi setup screen (input.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_f.h"
#include "ov03_util.h"
#include "ov03_w5o16.h"

#define PAD_ALL_MASK 0x2fff /* the buttons and keys, X and Y among them */
#define PAD_DETECT_FOLD_MASK 0x8000
#define PAD_DETECT_FOLD_SHIFT 15
#define KEYS 14
#define SAMPLES 5
#define REPEAT_START 40 /* frames until a key or touch that is held counts again */
#define REPEAT_NEXT 47 /* and from then on every 7 */
#define TP_AUTO_ON 2 /* TP_REQUEST_COMMAND_FLAG_AUTO_ON */
#define TP_AUTO_OFF 4 /* TP_REQUEST_COMMAND_FLAG_AUTO_OFF */

/* TPData of the SDK */
typedef struct {
    u16 x;
    u16 y;
    u16 touch;
    u16 validity; /* 0 = valid */
} Ov03TouchSample;

/* TPCalibrateParam of the SDK */
typedef struct {
    s16 x0;
    s16 y0;
    s16 xDotSize;
    s16 yDotSize;
} Ov03TouchCalibration;

typedef struct {
    Ov03TouchSample samples[SAMPLES];
    Ov03Point point; /* 0x28 */
    Ov03Point prevPoint;
    u16 held; /* 0x30 */
    u16 pressed;
    u16 repeated;
    u16 released;
    u8 touching : 1; /* 0x38 */
    u8 trigger : 1;
    u8 repeat : 1;
    u8 release : 1;
} Ov03Input;

u16 sub_0200cb30(void); /* TP_GetLatestIndexInAuto */
void sub_0200cb40(void); /* TP_RequestAutoSamplingStopAsync */
void sub_0200cbe4(u16 vcount, u16 frequency, Ov03TouchSample *samples, u16 count); /* TP_RequestAutoSamplingStartAsync */
u32 sub_0200c764(s32 commands); /* TP_CheckError */
void sub_0200c778(s32 commands); /* TP_WaitBusy */

u8 data_02253BAC; /* the console is closed, the screens are off */
u8 data_02253BB0; /* frames of the current touch, for the repeat */
Ov03Input *data_02253BB4;
u8 data_02253BB8[KEYS]; /* frames of each key, for the repeat */

/* nitro/pad of the SDK */
static inline u16 PAD_Read(void)
{
    return (u16)(((*(volatile u16 *)0x04000130 | *(volatile u16 *)0x027FFFA8) ^ PAD_ALL_MASK) & PAD_ALL_MASK);
}

static inline BOOL PAD_DetectFold(void)
{
    return (*(volatile u16 *)0x027FFFA8 & PAD_DETECT_FOLD_MASK) >> PAD_DETECT_FOLD_SHIFT;
}

void func_ov03_0224BF3C(void);
void func_ov03_0224C0E4(void);

/* 0x0224C238 DWCi_IPTlInit */
void func_ov03_0224C238(void)
{
    Ov03TouchCalibration calibration;

    data_02253BB4 = func_ov03_0224BB24(sizeof(Ov03Input), 4);
    if (!sub_0200cf38(&calibration)) {
        sub_02006fdc();
    }
    sub_0200cdf0(&calibration);
    sub_0200cbe4(0, 4, data_02253BB4->samples, SAMPLES);
    sub_0200c778(TP_AUTO_ON);
    if (sub_0200c764(TP_AUTO_ON)) {
        sub_02006fdc();
    }
    func_ov03_0224C1EC();
}

/* 0x0224C204 DWCi_IPTlEnd */
void func_ov03_0224C204(void)
{
    do {
        sub_0200cb40();
        sub_0200c778(TP_AUTO_OFF);
    } while (sub_0200c764(TP_AUTO_OFF));
    func_ov03_0224BAD4(&data_02253BB4);
}

/* 0x0224C1EC DWCi_IPTlRead */
void func_ov03_0224C1EC(void)
{
    func_ov03_0224C0E4();
    func_ov03_0224BF3C();
}

/* 0x0224C0E4 readKey */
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
    for (i = 0; i < KEYS; i++) {
        u16 bit = 1 << i;

        if (!(pad & bit)) {
            data_02253BB8[i] = 0;
        } else {
            data_02253BB8[i]++;
            if (data_02253BB8[i] == REPEAT_START) {
                data_02253BB4->repeated |= bit;
            } else if (data_02253BB8[i] == REPEAT_NEXT) {
                data_02253BB4->repeated |= bit;
                data_02253BB8[i] = REPEAT_START;
            }
        }
    }
}

/* 0x0224BF3C readTouch: the latest valid sample of the last four */
void func_ov03_0224BF3C(void)
{
    s32 i;
    BOOL wasTouching = data_02253BB4->touching ? TRUE : FALSE;
    u8 touching = FALSE;
    s32 index = sub_0200cb30();
    Ov03TouchSample point;

    data_02253BB4->prevPoint = data_02253BB4->point;
    for (i = 0; i < 4; i++, index = sub_02000d40(index + SAMPLES - 1, SAMPLES)) {
        Ov03TouchSample *sample = &data_02253BB4->samples[index];

        if (sample->touch == 1 && sample->validity == 0) {
            touching = TRUE;
            sub_0200c790(&point, sample);
            func_ov03_0224B704(point.x, point.y, &data_02253BB4->point);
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
    if (data_02253BB0 == REPEAT_START) {
        data_02253BB4->repeat = TRUE;
    } else if (data_02253BB0 == REPEAT_NEXT) {
        data_02253BB4->repeat = TRUE;
        data_02253BB0 = REPEAT_START;
    }
}

/* 0x0224BF18 DWCi_IPTlCheckTrigger */
BOOL func_ov03_0224BF18(u16 keys)
{
    return keys == (data_02253BB4->pressed & keys);
}

/* 0x0224BEF4 DWCi_IPTlCheckRepeat */
BOOL func_ov03_0224BEF4(u16 keys)
{
    return keys == (data_02253BB4->repeated & keys);
}

/* 0x0224BED0 DWCi_IPTlCheckRelease */
BOOL func_ov03_0224BED0(u16 keys)
{
    return keys == (data_02253BB4->released & keys);
}

/* 0x0224BE64 DWCi_TPlCheck */
BOOL func_ov03_0224BE64(const Ov03Rect *rect)
{
    Ov03Input *input = data_02253BB4;

    if (!input->touching) {
        return FALSE;
    }
    if (rect->left > input->point.x) {
        return FALSE;
    }
    if (rect->right < input->point.x) {
        return FALSE;
    }
    if (rect->top > input->point.y) {
        return FALSE;
    }
    if (rect->bottom < input->point.y) {
        return FALSE;
    }
    return TRUE;
}

/* 0x0224BDF8 DWCi_TPlCheckTrigger */
BOOL func_ov03_0224BDF8(const Ov03Rect *rect)
{
    Ov03Input *input = data_02253BB4;

    if (!input->trigger) {
        return FALSE;
    }
    if (rect->left > input->point.x) {
        return FALSE;
    }
    if (rect->right < input->point.x) {
        return FALSE;
    }
    if (rect->top > input->point.y) {
        return FALSE;
    }
    if (rect->bottom < input->point.y) {
        return FALSE;
    }
    return TRUE;
}

/* 0x0224BD8C DWCi_TPlCheckRepeat */
BOOL func_ov03_0224BD8C(const Ov03Rect *rect)
{
    Ov03Input *input = data_02253BB4;

    if (!input->repeat) {
        return FALSE;
    }
    if (rect->left > input->point.x) {
        return FALSE;
    }
    if (rect->right < input->point.x) {
        return FALSE;
    }
    if (rect->top > input->point.y) {
        return FALSE;
    }
    if (rect->bottom < input->point.y) {
        return FALSE;
    }
    return TRUE;
}

/* 0x0224BD20 DWCi_TPlCheckRelease */
BOOL func_ov03_0224BD20(const Ov03Rect *rect)
{
    Ov03Input *input = data_02253BB4;

    if (!input->release) {
        return FALSE;
    }
    if (rect->left > input->point.x) {
        return FALSE;
    }
    if (rect->right < input->point.x) {
        return FALSE;
    }
    if (rect->top > input->point.y) {
        return FALSE;
    }
    if (rect->bottom < input->point.y) {
        return FALSE;
    }
    return TRUE;
}

/* 0x0224BCD8 DWCi_TPlCheckATrigger */
BOOL func_ov03_0224BCD8(const Ov03TextBox *box)
{
    Ov03Rect rect;

    rect.left = box->x;
    rect.top = box->y;
    rect.right = box->x + box->width;
    rect.bottom = box->y + box->height;
    return func_ov03_0224BDF8(&rect);
}

/* 0x0224BC90 DWCi_TPlGet */
BOOL func_ov03_0224BC90(Ov03Point *point)
{
    Ov03Input *input = data_02253BB4;

    if (!input->touching) {
        *point = input->prevPoint;
        return FALSE;
    }
    *point = input->point;
    return TRUE;
}

/* 0x0224BC00 DWCi_IPTlCheckFold */
void func_ov03_0224BC00(void)
{
    if (data_02253BAC) {
        if (!PAD_DetectFold()) {
            if (sub_0200d5a4(TRUE)) {
                data_02253BAC = FALSE;
            }
        }
    } else {
        if (PAD_DetectFold()) {
            if (sub_0200d5a4(FALSE)) {
                data_02253BAC = TRUE;
            }
        }
    }
}
