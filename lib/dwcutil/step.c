/* step.c (ov03, 0x02244E7C): the row of five sprites on the sub screen that shows the step of the Wi-Fi setup (step.c of Nintendo's DWC
 * utility): it slides in from the left and out again, and BG 1 of the sub screen gets the picture of the step. Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"
#include "ov03_w5o16.h"

#define STEP_OBJECTS 5

typedef struct {
    Ov03Cell *objects[STEP_OBJECTS];
    Ov03Task *task; /* 0x14: of the slide, 0 when the row has slid in */
    u8 leaving; /* 0x18 */
} Ov03StepRow;

/* 0x02250108 */
const u8 step_CELL_IDX[3][STEP_OBJECTS] = { { 1, 0, 5, 0, 6 }, { 4, 0, 2, 0, 6 }, { 4, 0, 5, 0, 3 } }; /* cells of each step */
/* 0x02251140 */
const char *step_FILE_NAME[] = {
    "char/jtStep1.nsc.l", "char/jtStep2.nsc.l", "char/jtStep3.nsc.l", "char/jtOption.nsc.l", "char/jtTop.nsc.l",
};
/* 0x02250128 */
const Ov03Point C_POS[STEP_OBJECTS] = { { 0x20, 0x21 }, { 0x50, 0x30 }, { 0x68, 0x21 }, { 0x98, 0x30 }, { 0xb0, 0x21 } }; /* where each object stops */
/* 0x02250118 */
const u8 PL_CELL[3][STEP_OBJECTS] = { { 2, 1, 3, 1, 3 }, { 5, 1, 4, 1, 5 }, { 7, 1, 7, 1, 6 } }; /* palettes */
/* 0x02253B5C */
Ov03StepRow *MemStep;
/* 0x02253B58 */
void *step_File; /* the screen that the VBlank task loads */

void taskChange(Ov03Task *task, void *arg);
void step_taskEnd4(Ov03Task *task, void *arg);
void step_taskEnd3(Ov03Task *task, void *arg);
void step_taskEnd2(Ov03Task *task, void *arg);
void step_taskEnd1(Ov03Task *task, void *arg);
void step_taskEnd0(Ov03Task *task, void *arg);
void taskBegin5(Ov03Task *task, void *arg);
void taskBegin4(Ov03Task *task, void *arg);
void taskBegin3(Ov03Task *task, void *arg);
void taskBegin2(Ov03Task *task, void *arg);
void taskBegin1(Ov03Task *task, void *arg);
void taskBegin0(Ov03Task *task, void *arg);

/* 0x02245904 DWCi_STEPlBegin (public code, no C of ours) */
void DWCi_STEPlBegin(s32 step)
{
    s32 i;

    MemStep = DWCi_HEAPlAllocEx(sizeof(Ov03StepRow), 4);
    for (i = 0; i < STEP_OBJECTS; i++) {
        MemStep->objects[i] = DWCi_CEINlSetExCell(1, step_CELL_IDX[step][i], 1);
        DWCi_CELLlSetPriority(MemStep->objects[i], -1, 0);
        DWCi_CELLlSetPosition(MemStep->objects[i], -1, -42, C_POS[i].y);
        DWCi_CELLlSetPalette(MemStep->objects[i], -1, 0, PL_CELL[step][i]);
    }
    MemStep->task = DWCi_TSKlForm(0, taskBegin0, 0, 0x78);
    DWCi_STEPlChangeScr(step);
    DWCi_SNDlPlay(0xd);
}

/* 0x02245820 taskBegin0: the slide in. The objects from the first that has not stopped on move 8 pixels a frame until it stops */
void taskBegin0(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;
    s32 i;

    DWCi_CELLlGetPosition(MemStep->objects[0], 0, &x, &y);
    x = x + 8;
    if (x < C_POS[0].x || x > 0x100) {
        for (i = 0; i < STEP_OBJECTS; i++) {
            DWCi_CELLlSetPosition(MemStep->objects[i], -1, x, C_POS[i].y);
        }
        return;
    }
    x = C_POS[0].x;
    for (i = 0; i < STEP_OBJECTS; i++) {
        DWCi_CELLlSetPosition(MemStep->objects[i], -1, x, C_POS[i].y);
    }
    DWCi_TSKlChangeFunc(task, taskBegin1);
}

/* 0x0224573C taskBegin1 */
void taskBegin1(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;
    s32 i;

    DWCi_CELLlGetPosition(MemStep->objects[1], 0, &x, &y);
    x = x + 8;
    if (x < C_POS[1].x || x > 0x100) {
        for (i = 1; i < STEP_OBJECTS; i++) {
            DWCi_CELLlSetPosition(MemStep->objects[i], -1, x, C_POS[i].y);
        }
        return;
    }
    x = C_POS[1].x;
    for (i = 1; i < STEP_OBJECTS; i++) {
        DWCi_CELLlSetPosition(MemStep->objects[i], -1, x, C_POS[i].y);
    }
    DWCi_TSKlChangeFunc(task, taskBegin2);
}

/* 0x02245658 taskBegin2 */
void taskBegin2(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;
    s32 i;

    DWCi_CELLlGetPosition(MemStep->objects[2], 0, &x, &y);
    x = x + 8;
    if (x < C_POS[2].x || x > 0x100) {
        for (i = 2; i < STEP_OBJECTS; i++) {
            DWCi_CELLlSetPosition(MemStep->objects[i], -1, x, C_POS[i].y);
        }
        return;
    }
    x = C_POS[2].x;
    for (i = 2; i < STEP_OBJECTS; i++) {
        DWCi_CELLlSetPosition(MemStep->objects[i], -1, x, C_POS[i].y);
    }
    DWCi_TSKlChangeFunc(task, taskBegin3);
}

/* 0x02245574 taskBegin3 */
void taskBegin3(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;
    s32 i;

    DWCi_CELLlGetPosition(MemStep->objects[3], 0, &x, &y);
    x = x + 8;
    if (x < C_POS[3].x || x > 0x100) {
        for (i = 3; i < STEP_OBJECTS; i++) {
            DWCi_CELLlSetPosition(MemStep->objects[i], -1, x, C_POS[i].y);
        }
        return;
    }
    x = C_POS[3].x;
    for (i = 3; i < STEP_OBJECTS; i++) {
        DWCi_CELLlSetPosition(MemStep->objects[i], -1, x, C_POS[i].y);
    }
    DWCi_TSKlChangeFunc(task, taskBegin4);
}

/* 0x022454C4 taskBegin4 */
void taskBegin4(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    DWCi_CELLlGetPosition(MemStep->objects[4], 0, &x, &y);
    x = x + 8;
    if (x < C_POS[4].x || x > 0x100) {
        DWCi_CELLlSetPosition(MemStep->objects[4], -1, x, C_POS[4].y);
        return;
    }
    x = C_POS[4].x;
    DWCi_CELLlSetPosition(MemStep->objects[4], -1, x, C_POS[4].y);
    DWCi_TSKlChangeFunc(task, taskBegin5);
}

/* 0x02245494 taskBegin5 */
void taskBegin5(Ov03Task *task, void *arg)
{
    DWCi_TSKlDelete(0, task);
    MemStep->task = 0;
}

/* 0x0224544C DWCi_STEPlEnd */
void DWCi_STEPlEnd(void)
{
    MemStep->leaving = 1;
    MemStep->task = DWCi_TSKlForm(0, step_taskEnd0, 0, 0x78);
}

/* 0x02245364 DWCi_STEPlChange */
void DWCi_STEPlChange(s32 step)
{
    s32 i;

    for (i = 0; i < STEP_OBJECTS; i += 2) {
        DWCi_CEINlSet(1, step_CELL_IDX[step][i], DWCi_CELLlGetObj(MemStep->objects[i], 0));
        DWCi_CELLlSetPriority(MemStep->objects[i], -1, 0);
        DWCi_CELLlSetPosition(MemStep->objects[i], -1, C_POS[i].x, C_POS[i].y);
        DWCi_CELLlSetPalette(MemStep->objects[i], -1, 0, PL_CELL[step][i]);
    }
    DWCi_STEPlChangeScr(step);
}

/* 0x02245344 DWCi_STEPlGet: 1 = the row still slides */
BOOL DWCi_STEPlGet(void)
{
    return MemStep->task != 0;
}

/* 0x022452A0 taskEnd0: the slide out. The objects from the last that has not stopped on move 8 pixels a frame to the left until it
 * reaches the stop of the one before it, and then all of them off the screen */
void step_taskEnd0(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    DWCi_CELLlGetPosition(MemStep->objects[4], 0, &x, &y);
    x = x - 8;
    if (x > C_POS[3].x) {
        DWCi_CELLlSetPosition(MemStep->objects[4], -1, x, C_POS[4].y);
        return;
    }
    x = C_POS[3].x;
    DWCi_CELLlSetPosition(MemStep->objects[4], -1, x, C_POS[4].y);
    DWCi_TSKlChangeFunc(task, step_taskEnd1);
}

/* 0x022451C8 taskEnd1 */
void step_taskEnd1(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;
    s32 i;

    DWCi_CELLlGetPosition(MemStep->objects[3], 0, &x, &y);
    x = x - 8;
    if (x > C_POS[2].x) {
        for (i = 3; i < STEP_OBJECTS; i++) {
            DWCi_CELLlSetPosition(MemStep->objects[i], -1, x, C_POS[i].y);
        }
        return;
    }
    x = C_POS[2].x;
    for (i = 3; i < STEP_OBJECTS; i++) {
        DWCi_CELLlSetPosition(MemStep->objects[i], -1, x, C_POS[i].y);
    }
    DWCi_TSKlChangeFunc(task, step_taskEnd2);
}

/* 0x022450F0 taskEnd2 */
void step_taskEnd2(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;
    s32 i;

    DWCi_CELLlGetPosition(MemStep->objects[2], 0, &x, &y);
    x = x - 8;
    if (x > C_POS[1].x) {
        for (i = 2; i < STEP_OBJECTS; i++) {
            DWCi_CELLlSetPosition(MemStep->objects[i], -1, x, C_POS[i].y);
        }
        return;
    }
    x = C_POS[1].x;
    for (i = 2; i < STEP_OBJECTS; i++) {
        DWCi_CELLlSetPosition(MemStep->objects[i], -1, x, C_POS[i].y);
    }
    DWCi_TSKlChangeFunc(task, step_taskEnd3);
}

/* 0x02245018 taskEnd3 */
void step_taskEnd3(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;
    s32 i;

    DWCi_CELLlGetPosition(MemStep->objects[1], 0, &x, &y);
    x = x - 8;
    if (x > C_POS[0].x) {
        for (i = 1; i < STEP_OBJECTS; i++) {
            DWCi_CELLlSetPosition(MemStep->objects[i], -1, x, C_POS[i].y);
        }
        return;
    }
    x = C_POS[0].x;
    for (i = 1; i < STEP_OBJECTS; i++) {
        DWCi_CELLlSetPosition(MemStep->objects[i], -1, x, C_POS[i].y);
    }
    DWCi_TSKlChangeFunc(task, step_taskEnd4);
}

/* 0x02244F44 taskEnd4: when the row is off the left of the screen (its x is then 0x100 and more), frees it */
void step_taskEnd4(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;
    s32 i;

    DWCi_CELLlGetPosition(MemStep->objects[0], 0, &x, &y);
    x = x - 8;
    for (i = 0; i < STEP_OBJECTS; i++) {
        DWCi_CELLlSetPosition(MemStep->objects[i], -1, x, C_POS[i].y);
    }
    if (x > 0x1d6) {
        return;
    }
    if (x < 0x100) {
        return;
    }
    DWCi_TSKlDelete(0, task);
    for (i = 0; i < STEP_OBJECTS; i++) {
        DWCi_CELLlDelete(MemStep->objects[i]);
    }
    DWCi_HEAPlFree_(&MemStep);
}

/* 0x02244F18 DWCi_STEPlIsEnd */
BOOL DWCi_STEPlIsEnd(void)
{
    if (MemStep == 0) {
        return 1;
    }
    return MemStep->leaving == 0;
}

/* 0x02244EC8 DWCi_STEPlChangeScr */
void DWCi_STEPlChangeScr(s32 step)
{
    step_File = DWCi_ARClReadEx(DWCi_Char(step_FILE_NAME[step]), 0, 4);
    DWCi_TSKlForm(1, taskChange, 0, 0x78);
}

/* 0x02244E7C taskChange */
void taskChange(Ov03Task *task, void *arg)
{
    DC_FlushRange(step_File, 0x600);
    GXS_LoadBG1Scr(step_File, 0, 0x600);
    DWCi_ARClRelease(step_File);
    DWCi_TSKlDelete(1, task);
}
