/* ov03_02244e7c: the row of five sprites on the sub screen that shows the step of the Wi-Fi setup (step.c of Nintendo's DWC
 * utility): it slides in from the left and out again, and BG 1 of the sub screen gets the picture of the step. Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/arm9_lib_f.h"
#include "ov03_util.h"
#include "ov03_w5o16.h"

#define STEP_OBJECTS 5

typedef struct {
    Ov03Cell *objects[STEP_OBJECTS];
    Ov03Task *task; /* 0x14: of the slide, 0 when the row has slid in */
    u8 leaving; /* 0x18 */
} Ov03StepRow;

const u8 data_02250108[3][STEP_OBJECTS] = { { 1, 0, 5, 0, 6 }, { 4, 0, 2, 0, 6 }, { 4, 0, 5, 0, 3 } }; /* cells of each step */
const char *data_02251140[] = {
    "char/jtStep1.nsc.l", "char/jtStep2.nsc.l", "char/jtStep3.nsc.l", "char/jtOption.nsc.l", "char/jtTop.nsc.l",
};
const Ov03Point data_02250128[STEP_OBJECTS] = { { 0x20, 0x21 }, { 0x50, 0x30 }, { 0x68, 0x21 }, { 0x98, 0x30 }, { 0xb0, 0x21 } }; /* where each object stops */
const u8 data_02250118[3][STEP_OBJECTS] = { { 2, 1, 3, 1, 3 }, { 5, 1, 4, 1, 5 }, { 7, 1, 7, 1, 6 } }; /* palettes */
Ov03StepRow *data_02253B5C;
void *data_02253B58; /* the screen that the VBlank task loads */

void func_ov03_02244E7C(Ov03Task *task, void *arg);
void func_ov03_02244F44(Ov03Task *task, void *arg);
void func_ov03_02245018(Ov03Task *task, void *arg);
void func_ov03_022450F0(Ov03Task *task, void *arg);
void func_ov03_022451C8(Ov03Task *task, void *arg);
void func_ov03_022452A0(Ov03Task *task, void *arg);
void func_ov03_02245494(Ov03Task *task, void *arg);
void func_ov03_022454C4(Ov03Task *task, void *arg);
void func_ov03_02245574(Ov03Task *task, void *arg);
void func_ov03_02245658(Ov03Task *task, void *arg);
void func_ov03_0224573C(Ov03Task *task, void *arg);
void func_ov03_02245820(Ov03Task *task, void *arg);

/* 0x02245904 DWCi_STEPlBegin (public code, no C of ours) */
void func_ov03_02245904(s32 step)
{
    s32 i;

    data_02253B5C = func_ov03_0224BB24(sizeof(Ov03StepRow), 4);
    for (i = 0; i < STEP_OBJECTS; i++) {
        data_02253B5C->objects[i] = func_ov03_0224A950(1, data_02250108[step][i], 1);
        func_ov03_0224A358(data_02253B5C->objects[i], -1, 0);
        func_ov03_0224A3CC(data_02253B5C->objects[i], -1, -42, data_02250128[i].y);
        func_ov03_0224A4D8(data_02253B5C->objects[i], -1, 0, data_02250118[step][i]);
    }
    data_02253B5C->task = func_ov03_0224CD08(0, func_ov03_02245820, 0, 0x78);
    func_ov03_02244EC8(step);
    func_ov03_02244D90(0xd);
}

/* 0x02245820 taskBegin0: the slide in. The objects from the first that has not stopped on move 8 pixels a frame until it stops */
void func_ov03_02245820(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;
    s32 i;

    func_ov03_0224A320(data_02253B5C->objects[0], 0, &x, &y);
    x = x + 8;
    if (x < data_02250128[0].x || x > 0x100) {
        for (i = 0; i < STEP_OBJECTS; i++) {
            func_ov03_0224A3CC(data_02253B5C->objects[i], -1, x, data_02250128[i].y);
        }
        return;
    }
    x = data_02250128[0].x;
    for (i = 0; i < STEP_OBJECTS; i++) {
        func_ov03_0224A3CC(data_02253B5C->objects[i], -1, x, data_02250128[i].y);
    }
    func_ov03_0224CC74(task, func_ov03_0224573C);
}

/* 0x0224573C taskBegin1 */
void func_ov03_0224573C(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;
    s32 i;

    func_ov03_0224A320(data_02253B5C->objects[1], 0, &x, &y);
    x = x + 8;
    if (x < data_02250128[1].x || x > 0x100) {
        for (i = 1; i < STEP_OBJECTS; i++) {
            func_ov03_0224A3CC(data_02253B5C->objects[i], -1, x, data_02250128[i].y);
        }
        return;
    }
    x = data_02250128[1].x;
    for (i = 1; i < STEP_OBJECTS; i++) {
        func_ov03_0224A3CC(data_02253B5C->objects[i], -1, x, data_02250128[i].y);
    }
    func_ov03_0224CC74(task, func_ov03_02245658);
}

/* 0x02245658 taskBegin2 */
void func_ov03_02245658(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;
    s32 i;

    func_ov03_0224A320(data_02253B5C->objects[2], 0, &x, &y);
    x = x + 8;
    if (x < data_02250128[2].x || x > 0x100) {
        for (i = 2; i < STEP_OBJECTS; i++) {
            func_ov03_0224A3CC(data_02253B5C->objects[i], -1, x, data_02250128[i].y);
        }
        return;
    }
    x = data_02250128[2].x;
    for (i = 2; i < STEP_OBJECTS; i++) {
        func_ov03_0224A3CC(data_02253B5C->objects[i], -1, x, data_02250128[i].y);
    }
    func_ov03_0224CC74(task, func_ov03_02245574);
}

/* 0x02245574 taskBegin3 */
void func_ov03_02245574(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;
    s32 i;

    func_ov03_0224A320(data_02253B5C->objects[3], 0, &x, &y);
    x = x + 8;
    if (x < data_02250128[3].x || x > 0x100) {
        for (i = 3; i < STEP_OBJECTS; i++) {
            func_ov03_0224A3CC(data_02253B5C->objects[i], -1, x, data_02250128[i].y);
        }
        return;
    }
    x = data_02250128[3].x;
    for (i = 3; i < STEP_OBJECTS; i++) {
        func_ov03_0224A3CC(data_02253B5C->objects[i], -1, x, data_02250128[i].y);
    }
    func_ov03_0224CC74(task, func_ov03_022454C4);
}

/* 0x022454C4 taskBegin4 */
void func_ov03_022454C4(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    func_ov03_0224A320(data_02253B5C->objects[4], 0, &x, &y);
    x = x + 8;
    if (x < data_02250128[4].x || x > 0x100) {
        func_ov03_0224A3CC(data_02253B5C->objects[4], -1, x, data_02250128[4].y);
        return;
    }
    x = data_02250128[4].x;
    func_ov03_0224A3CC(data_02253B5C->objects[4], -1, x, data_02250128[4].y);
    func_ov03_0224CC74(task, func_ov03_02245494);
}

/* 0x02245494 taskBegin5 */
void func_ov03_02245494(Ov03Task *task, void *arg)
{
    func_ov03_0224CC54(0, task);
    data_02253B5C->task = 0;
}

/* 0x0224544C DWCi_STEPlEnd */
void func_ov03_0224544C(void)
{
    data_02253B5C->leaving = 1;
    data_02253B5C->task = func_ov03_0224CD08(0, func_ov03_022452A0, 0, 0x78);
}

/* 0x02245364 DWCi_STEPlChange */
void func_ov03_02245364(s32 step)
{
    s32 i;

    for (i = 0; i < STEP_OBJECTS; i += 2) {
        func_ov03_0224A9D0(1, data_02250108[step][i], func_ov03_0224A620(data_02253B5C->objects[i], 0));
        func_ov03_0224A358(data_02253B5C->objects[i], -1, 0);
        func_ov03_0224A3CC(data_02253B5C->objects[i], -1, data_02250128[i].x, data_02250128[i].y);
        func_ov03_0224A4D8(data_02253B5C->objects[i], -1, 0, data_02250118[step][i]);
    }
    func_ov03_02244EC8(step);
}

/* 0x02245344 DWCi_STEPlGet: 1 = the row still slides */
BOOL func_ov03_02245344(void)
{
    return data_02253B5C->task != 0;
}

/* 0x022452A0 taskEnd0: the slide out. The objects from the last that has not stopped on move 8 pixels a frame to the left until it
 * reaches the stop of the one before it, and then all of them off the screen */
void func_ov03_022452A0(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    func_ov03_0224A320(data_02253B5C->objects[4], 0, &x, &y);
    x = x - 8;
    if (x > data_02250128[3].x) {
        func_ov03_0224A3CC(data_02253B5C->objects[4], -1, x, data_02250128[4].y);
        return;
    }
    x = data_02250128[3].x;
    func_ov03_0224A3CC(data_02253B5C->objects[4], -1, x, data_02250128[4].y);
    func_ov03_0224CC74(task, func_ov03_022451C8);
}

/* 0x022451C8 taskEnd1 */
void func_ov03_022451C8(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;
    s32 i;

    func_ov03_0224A320(data_02253B5C->objects[3], 0, &x, &y);
    x = x - 8;
    if (x > data_02250128[2].x) {
        for (i = 3; i < STEP_OBJECTS; i++) {
            func_ov03_0224A3CC(data_02253B5C->objects[i], -1, x, data_02250128[i].y);
        }
        return;
    }
    x = data_02250128[2].x;
    for (i = 3; i < STEP_OBJECTS; i++) {
        func_ov03_0224A3CC(data_02253B5C->objects[i], -1, x, data_02250128[i].y);
    }
    func_ov03_0224CC74(task, func_ov03_022450F0);
}

/* 0x022450F0 taskEnd2 */
void func_ov03_022450F0(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;
    s32 i;

    func_ov03_0224A320(data_02253B5C->objects[2], 0, &x, &y);
    x = x - 8;
    if (x > data_02250128[1].x) {
        for (i = 2; i < STEP_OBJECTS; i++) {
            func_ov03_0224A3CC(data_02253B5C->objects[i], -1, x, data_02250128[i].y);
        }
        return;
    }
    x = data_02250128[1].x;
    for (i = 2; i < STEP_OBJECTS; i++) {
        func_ov03_0224A3CC(data_02253B5C->objects[i], -1, x, data_02250128[i].y);
    }
    func_ov03_0224CC74(task, func_ov03_02245018);
}

/* 0x02245018 taskEnd3 */
void func_ov03_02245018(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;
    s32 i;

    func_ov03_0224A320(data_02253B5C->objects[1], 0, &x, &y);
    x = x - 8;
    if (x > data_02250128[0].x) {
        for (i = 1; i < STEP_OBJECTS; i++) {
            func_ov03_0224A3CC(data_02253B5C->objects[i], -1, x, data_02250128[i].y);
        }
        return;
    }
    x = data_02250128[0].x;
    for (i = 1; i < STEP_OBJECTS; i++) {
        func_ov03_0224A3CC(data_02253B5C->objects[i], -1, x, data_02250128[i].y);
    }
    func_ov03_0224CC74(task, func_ov03_02244F44);
}

/* 0x02244F44 taskEnd4: when the row is off the left of the screen (its x is then 0x100 and more), frees it */
void func_ov03_02244F44(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;
    s32 i;

    func_ov03_0224A320(data_02253B5C->objects[0], 0, &x, &y);
    x = x - 8;
    for (i = 0; i < STEP_OBJECTS; i++) {
        func_ov03_0224A3CC(data_02253B5C->objects[i], -1, x, data_02250128[i].y);
    }
    if (x > 0x1d6) {
        return;
    }
    if (x < 0x100) {
        return;
    }
    func_ov03_0224CC54(0, task);
    for (i = 0; i < STEP_OBJECTS; i++) {
        func_ov03_0224A62C(data_02253B5C->objects[i]);
    }
    func_ov03_0224BAD4(&data_02253B5C);
}

/* 0x02244F18 DWCi_STEPlIsEnd */
BOOL func_ov03_02244F18(void)
{
    if (data_02253B5C == 0) {
        return 1;
    }
    return data_02253B5C->leaving == 0;
}

/* 0x02244EC8 DWCi_STEPlChangeScr */
void func_ov03_02244EC8(s32 step)
{
    data_02253B58 = func_ov03_02249F1C(func_ov03_0222FD00(data_02251140[step]), 0, 4);
    func_ov03_0224CD08(1, func_ov03_02244E7C, 0, 0x78);
}

/* 0x02244E7C taskChange */
void func_ov03_02244E7C(Ov03Task *task, void *arg)
{
    sub_02005ce4(data_02253B58, 0x600);
    sub_020032fc(data_02253B58, 0, 0x600);
    func_ov03_02249EE0(data_02253B58);
    func_ov03_0224CC54(1, task);
}
