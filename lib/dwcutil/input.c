/* input.c (ov03, 0x0224BC00): the keys and the touch screen for the Wi-Fi setup screen (input.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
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

u16 TP_GetLatestIndexInAuto(void); /* TP_GetLatestIndexInAuto */
void TP_RequestAutoSamplingStopAsync(void); /* TP_RequestAutoSamplingStopAsync */
void TP_RequestAutoSamplingStartAsync(u16 vcount, u16 frequency, Ov03TouchSample *samples, u16 count); /* TP_RequestAutoSamplingStartAsync */
u32 TP_CheckError(s32 commands); /* TP_CheckError */
void TP_WaitBusy(s32 commands); /* TP_WaitBusy */

/* 0x02253BAC */
u8 input_fold; /* the console is closed, the screens are off */
/* 0x02253BB0 */
u8 input_touchCount; /* frames of the current touch, for the repeat */
/* 0x02253BB4 */
Ov03Input *MemInput;
/* 0x02253BB8 */
u8 input_count[KEYS]; /* frames of each key, for the repeat */

/* nitro/pad of the SDK */
static inline u16 PAD_Read(void)
{
    return (u16)(((*(volatile u16 *)0x04000130 | *(volatile u16 *)0x027FFFA8) ^ PAD_ALL_MASK) & PAD_ALL_MASK);
}

static inline BOOL PAD_DetectFold(void)
{
    return (*(volatile u16 *)0x027FFFA8 & PAD_DETECT_FOLD_MASK) >> PAD_DETECT_FOLD_SHIFT;
}

void readTouch(void);
void readKey(void);

/* 0x0224C238 DWCi_IPTlInit */
void DWCi_IPTlInit(void)
{
    Ov03TouchCalibration calibration;

    MemInput = DWCi_HEAPlAllocEx(sizeof(Ov03Input), 4);
    if (!TP_GetUserInfo(&calibration)) {
        OS_Terminate();
    }
    TP_SetCalibrateParam(&calibration);
    TP_RequestAutoSamplingStartAsync(0, 4, MemInput->samples, SAMPLES);
    TP_WaitBusy(TP_AUTO_ON);
    if (TP_CheckError(TP_AUTO_ON)) {
        OS_Terminate();
    }
    DWCi_IPTlRead();
}

/* 0x0224C204 DWCi_IPTlEnd */
void DWCi_IPTlEnd(void)
{
    do {
        TP_RequestAutoSamplingStopAsync();
        TP_WaitBusy(TP_AUTO_OFF);
    } while (TP_CheckError(TP_AUTO_OFF));
    DWCi_HEAPlFree_(&MemInput);
}

/* 0x0224C1EC DWCi_IPTlRead */
void DWCi_IPTlRead(void)
{
    readKey();
    readTouch();
}

/* 0x0224C0E4 readKey */
void readKey(void)
{
    u16 *held;
    s32 i;
    u16 pad;

    held = &MemInput->held;
    pad = PAD_Read();
    MemInput->pressed = (*held ^ pad) & pad;
    MemInput->released = (pad ^ *held) & *held;
    MemInput->held = pad;
    MemInput->repeated = MemInput->pressed;
    for (i = 0; i < KEYS; i++) {
        u16 bit = 1 << i;

        if (!(pad & bit)) {
            input_count[i] = 0;
        } else {
            input_count[i]++;
            if (input_count[i] == REPEAT_START) {
                MemInput->repeated |= bit;
            } else if (input_count[i] == REPEAT_NEXT) {
                MemInput->repeated |= bit;
                input_count[i] = REPEAT_START;
            }
        }
    }
}

/* 0x0224BF3C readTouch: the latest valid sample of the last four */
void readTouch(void)
{
    s32 i;
    BOOL wasTouching = MemInput->touching ? TRUE : FALSE;
    u8 touching = FALSE;
    s32 index = TP_GetLatestIndexInAuto();
    Ov03TouchSample point;

    MemInput->prevPoint = MemInput->point;
    for (i = 0; i < 4; i++, index = FX_ModS32(index + SAMPLES - 1, SAMPLES)) {
        Ov03TouchSample *sample = &MemInput->samples[index];

        if (sample->touch == 1 && sample->validity == 0) {
            touching = TRUE;
            TP_GetCalibratedPoint(&point, sample);
            DWCi_InputCoord(point.x, point.y, &MemInput->point);
            break;
        }
    }
    MemInput->trigger = touching & (touching ^ wasTouching);
    MemInput->release = (touching ^ wasTouching) & wasTouching;
    MemInput->touching = touching;
    MemInput->repeat = MemInput->trigger;
    if (!touching) {
        input_touchCount = 0;
        return;
    }
    input_touchCount++;
    if (input_touchCount == REPEAT_START) {
        MemInput->repeat = TRUE;
    } else if (input_touchCount == REPEAT_NEXT) {
        MemInput->repeat = TRUE;
        input_touchCount = REPEAT_START;
    }
}

/* 0x0224BF18 DWCi_IPTlCheckTrigger */
BOOL DWCi_IPTlCheckTrigger(u16 keys)
{
    return keys == (MemInput->pressed & keys);
}

/* 0x0224BEF4 DWCi_IPTlCheckRepeat */
BOOL DWCi_IPTlCheckRepeat(u16 keys)
{
    return keys == (MemInput->repeated & keys);
}

/* 0x0224BED0 DWCi_IPTlCheckRelease */
BOOL DWCi_IPTlCheckRelease(u16 keys)
{
    return keys == (MemInput->released & keys);
}

/* 0x0224BE64 DWCi_TPlCheck */
BOOL DWCi_TPlCheck(const Ov03Rect *rect)
{
    Ov03Input *input = MemInput;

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
BOOL DWCi_TPlCheckTrigger(const Ov03Rect *rect)
{
    Ov03Input *input = MemInput;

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
BOOL DWCi_TPlCheckRepeat(const Ov03Rect *rect)
{
    Ov03Input *input = MemInput;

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
BOOL DWCi_TPlCheckRelease(const Ov03Rect *rect)
{
    Ov03Input *input = MemInput;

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
BOOL DWCi_TPlCheckATrigger(const Ov03TextBox *box)
{
    Ov03Rect rect;

    rect.left = box->x;
    rect.top = box->y;
    rect.right = box->x + box->width;
    rect.bottom = box->y + box->height;
    return DWCi_TPlCheckTrigger(&rect);
}

/* 0x0224BC90 DWCi_TPlGet */
BOOL DWCi_TPlGet(Ov03Point *point)
{
    Ov03Input *input = MemInput;

    if (!input->touching) {
        *point = input->prevPoint;
        return FALSE;
    }
    *point = input->point;
    return TRUE;
}

/* 0x0224BC00 DWCi_IPTlCheckFold */
void DWCi_IPTlCheckFold(void)
{
    if (input_fold) {
        if (!PAD_DetectFold()) {
            if (PM_SetLCDPower(TRUE)) {
                input_fold = FALSE;
            }
        }
    } else {
        if (PAD_DetectFold()) {
            if (PM_SetLCDPower(FALSE)) {
                input_fold = TRUE;
            }
        }
    }
}
