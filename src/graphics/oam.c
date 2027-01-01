/* arm9 0x02075124-0x02075C2C, 16 functions: the sprite lists and affine sets of both screens. No compiler flag.
 * Each frame: Oam_ClearTask empties the lists, then everybody who draws calls Oam_AddMain or Oam_AddSub, last the two copy tasks
 * send the lists to the OAM, the hardware's sprite memory. Both lists and the affine sets are filled from the end to the front. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/nitro_sdk.h"
#include "shared/runtime.h"

enum {
    OAM_ENTRIES = 128,          /* per screen */
    AFFINE_SETS = 32,           /* per screen; one set fills the free fourth half word of four entries */
    OAM_OFF_SCREEN = 0xc0,      /* first word of an unused entry: it lies below the screen */
    OAM_ORDER_NONE = 0xff       /* sort number of an unused entry */
};

/* one hardware sprite entry */
typedef struct {
    u32 y : 8;
    u32 modes : 8;              /* the rest of attribute 0 */
    u32 x : 9;
    u32 rest : 7;               /* the rest of attribute 1 */
    u16 attr2;
    s16 affine;                 /* belongs to an affine set, not to this sprite */
} Oam;

/* one affine set: the hardware's 2 x 2 matrix, 0x100 = 1 */
typedef struct {
    s16 pa;
    s16 pb;
    s16 pc;
    s16 pd;
} Affine;

/* request of Video_QueueCopy */
typedef struct {
    s32 flags;
    void *src;
    s32 dst;
    s32 dstTile;                /* this and rows: only 0 here */
    s32 rows;
    s16 size;
    s16 pad;
} VramRequest;

/* rotation and scale, as the animation files have them (NNSG2dAnimDataSRT) */
typedef struct {
    u8 pad0[2];
    u16 rotation;               /* 0x10000 = a whole turn */
    s32 scaleX;                 /* 0x1000 = 1 */
    s32 scaleY;
} AnimDataSrt;

typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);
} TaskHead;

void Oam_ClearTask(void);
void Oam_CopyTaskMain(void);
void Oam_CopyTaskSub(void);
void Oam_SortMain(void);
void Oam_SortSub(void);
void Oam_SetRotationMain(u8 index, u8 angle);
void Oam_SetRotationSub(u8 index, u8 angle);
void Oam_SetAffineMain(u8 index, s16 scaleX, s16 scaleY, u8 angle);
void Oam_SetAffineSub(u8 index, s16 scaleX, s16 scaleY, u8 angle);

/* 0x02181808 main screen, sprites */
static Oam sOamMain[OAM_ENTRIES];
/* 0x02181408 sub screen, sprites */
static Oam sOamSub[OAM_ENTRIES];
/* 0x02181308 sub screen: per entry the number the list is sorted by, small = in front */
static u16 sOamOrderSub[OAM_ENTRIES];
/* 0x02181208 sub screen, affine sets */
static Affine sAffineSub[AFFINE_SETS];
/* 0x02181108 main screen, affine sets */
static Affine sAffineMain[AFFINE_SETS];
/* 0x02181008 main screen, as sOamOrderSub */
static u16 sOamOrderMain[OAM_ENTRIES];
/* the next free entries: four variables, as in Digimon World DS, not one array. The ROM reaches all four from 0x02181004, which the
 * compiler does for variables with a start value */
/* 0x02181006 */
static s8 sNextAffineSub = 0;
/* 0x02181005 */
static s8 sNextOamSub = 0;      /* -1 = the list is full */
/* 0x02181004 */
static s8 sNextAffineMain = 0;
/* 0x02181007 */
static s8 sNextOamMain = 0;     /* -1 = the list is full */

/* 0x02075124 starts the three tasks and empties the lists of both screens */
void Oam_Init(void)
{
    ((TaskHead *)Task_Create(Oam_CopyTaskMain, 0xf001))->onEnd = 0;
    ((TaskHead *)Task_Create(Oam_CopyTaskSub, 0xf001))->onEnd = 0;
    ((TaskHead *)Task_Create(Oam_ClearTask, 0x101))->onEnd = 0;
    sNextOamMain = OAM_ENTRIES - 1;
    sNextAffineMain = AFFINE_SETS - 1;
    __clear(sOamMain, sizeof(sOamMain));
    memset(sAffineMain, 0, sizeof(sAffineMain));
    MIi_CpuClear16(OAM_ORDER_NONE, sOamOrderMain, sizeof(sOamOrderMain));
    sNextOamSub = OAM_ENTRIES - 1;
    sNextAffineSub = AFFINE_SETS - 1;
    __clear(sOamSub, sizeof(sOamSub));
    memset(sAffineSub, 0, sizeof(sAffineSub));
    MIi_CpuClear16(OAM_ORDER_NONE, sOamOrderSub, sizeof(sOamOrderSub));
}

/* 0x0207524C task, runs before all drawing: empties the lists of both screens */
void Oam_ClearTask(void)
{
    MIi_CpuClear32(OAM_OFF_SCREEN, sOamMain, sizeof(sOamMain));
    MIi_CpuClear16(OAM_ORDER_NONE, sOamOrderMain, sizeof(sOamOrderMain));
    memset(sAffineMain, 0, sizeof(sAffineMain));
    sNextOamMain = OAM_ENTRIES - 1;
    sNextAffineMain = AFFINE_SETS - 1;
    MIi_CpuClear32(OAM_OFF_SCREEN, sOamSub, sizeof(sOamSub));
    MIi_CpuClear16(OAM_ORDER_NONE, sOamOrderSub, sizeof(sOamOrderSub));
    memset(sAffineSub, 0, sizeof(sAffineSub));
    sNextOamSub = OAM_ENTRIES - 1;
    sNextAffineSub = AFFINE_SETS - 1;
}

/* 0x020752F8 puts one sprite entry into the list of the main screen, unless the list is full or the sprite lies outside of the
 * screen. order: its place among the sprites, small = in front. */
void Oam_AddMain(void *entry, u16 order)
{
    Oam *oam = entry;
    s32 width;
    s32 height;
    s32 index;

    index = sNextOamMain;
    if (index < 0) {
        return;
    }
    switch (*(u32 *)oam & OAM_SIZE_MASK) {
    case OAM_SIZE_64X32:
        width = 64;
        height = 32;
        break;
    case OAM_SIZE_8X16:
        width = 8;
        height = 16;
        break;
    case OAM_SIZE_8X32:
        width = 8;
        height = 32;
        break;
    case OAM_SIZE_16X32:
        width = 16;
        height = 32;
        break;
    case OAM_SIZE_8X8:
        width = 8;
        height = 8;
        break;
    case OAM_SIZE_16X8:
        width = 16;
        height = 8;
        break;
    case OAM_SIZE_16X16:
        width = 16;
        height = 16;
        break;
    case OAM_SIZE_32X8:
        width = 32;
        height = 8;
        break;
    case OAM_SIZE_32X32:
        width = 32;
        height = 32;
        break;
    case OAM_SIZE_32X16:
        width = 32;
        height = 16;
        break;
    case OAM_SIZE_64X64:
        width = 64;
        height = 64;
        break;
    case OAM_SIZE_32X64:
        width = 32;
        height = 64;
        break;
    }
    /* the hardware counts x to 512 and y to 256: what ends there does not reach the left or upper edge */
    if (oam->x >= SCREEN_WIDTH && oam->x + width <= 512) {
        return;
    }
    if (oam->y >= SCREEN_HEIGHT && oam->y + height <= 256) {
        return;
    }
    sOamOrderMain[index] = order;
    sOamMain[index] = *oam;
    sNextOamMain--;
    Oam_SortMain();
}

/* 0x020754A4 the same for the sub screen */
void Oam_AddSub(void *entry, u16 order)
{
    Oam *oam = entry;
    s32 width;
    s32 height;
    s32 index;

    index = sNextOamSub;
    if (index < 0) {
        return;
    }
    switch (*(u32 *)oam & OAM_SIZE_MASK) {
    case OAM_SIZE_64X32:
        width = 64;
        height = 32;
        break;
    case OAM_SIZE_8X16:
        width = 8;
        height = 16;
        break;
    case OAM_SIZE_8X32:
        width = 8;
        height = 32;
        break;
    case OAM_SIZE_16X32:
        width = 16;
        height = 32;
        break;
    case OAM_SIZE_8X8:
        width = 8;
        height = 8;
        break;
    case OAM_SIZE_16X8:
        width = 16;
        height = 8;
        break;
    case OAM_SIZE_16X16:
        width = 16;
        height = 16;
        break;
    case OAM_SIZE_32X8:
        width = 32;
        height = 8;
        break;
    case OAM_SIZE_32X32:
        width = 32;
        height = 32;
        break;
    case OAM_SIZE_32X16:
        width = 32;
        height = 16;
        break;
    case OAM_SIZE_64X64:
        width = 64;
        height = 64;
        break;
    case OAM_SIZE_32X64:
        width = 32;
        height = 64;
        break;
    }
    if (oam->x >= SCREEN_WIDTH && oam->x + width <= 512) {
        return;
    }
    if (oam->y >= SCREEN_HEIGHT && oam->y + height <= 256) {
        return;
    }
    sOamOrderSub[index] = order;
    sOamSub[index] = *oam;
    sNextOamSub--;
    Oam_SortSub();
}

/* 0x02075650 task, runs after all drawing: writes the affine sets between the entries of the main screen and queues the copy to
 * the OAM */
void Oam_CopyTaskMain(void)
{
    s32 set;
    s32 entry;

    for (entry = 0, set = 0; set < AFFINE_SETS; set++, entry += 4) {
        s16 pa = sAffineMain[set].pa;
        s16 pb = sAffineMain[set].pb;
        s16 pc = sAffineMain[set].pc;
        s16 pd = sAffineMain[set].pd;

        sOamMain[entry].affine = pa;
        sOamMain[entry + 1].affine = pb;
        sOamMain[entry + 2].affine = pc;
        sOamMain[entry + 3].affine = pd;
    }
    {
        VramRequest request = {0};

        request.src = sOamMain;
        request.dst = HW_OAM;
        request.size = sizeof(sOamMain);
        Video_QueueCopy(&request);
    }
}

/* 0x020756EC the same for the sub screen */
void Oam_CopyTaskSub(void)
{
    s32 set;
    s32 entry;

    for (entry = 0, set = 0; set < AFFINE_SETS; set++, entry += 4) {
        s16 pa = sAffineSub[set].pa;
        s16 pb = sAffineSub[set].pb;
        s16 pc = sAffineSub[set].pc;
        s16 pd = sAffineSub[set].pd;

        sOamSub[entry].affine = pa;
        sOamSub[entry + 1].affine = pb;
        sOamSub[entry + 2].affine = pc;
        sOamSub[entry + 3].affine = pd;
    }
    {
        VramRequest request = {0};

        request.src = sOamSub;
        request.dst = HW_DB_OAM;
        request.size = sizeof(sOamSub);
        Video_QueueCopy(&request);
    }
}

/* 0x0207578C moves the newest entry of the main screen behind all with a smaller number; among equal ones the newest is in front */
void Oam_SortMain(void)
{
    s16 i;

    for (i = sNextOamMain + 1; i < OAM_ENTRIES - 1; i++) {
        u16 nextOrder = sOamOrderMain[i + 1];
        u16 order = sOamOrderMain[i];

        if (order > nextOrder) {
            Oam swap;

            sOamOrderMain[i] = nextOrder;
            sOamOrderMain[i + 1] = order;
            swap = sOamMain[i];
            sOamMain[i] = sOamMain[i + 1];
            sOamMain[i + 1] = swap;
        }
    }
}

/* 0x0207582C the same for the sub screen */
void Oam_SortSub(void)
{
    s16 i;

    for (i = sNextOamSub + 1; i < OAM_ENTRIES - 1; i++) {
        u16 nextOrder = sOamOrderSub[i + 1];
        u16 order = sOamOrderSub[i];

        if (order > nextOrder) {
            Oam swap;

            sOamOrderSub[i] = nextOrder;
            sOamOrderSub[i + 1] = order;
            swap = sOamSub[i];
            sOamSub[i] = sOamSub[i + 1];
            sOamSub[i + 1] = swap;
        }
    }
}

/* 0x020758CC makes affine set index of the main screen a rotation. angle: 0x100 = a whole turn */
void Oam_SetRotationMain(u8 index, u8 angle)
{
    sAffineMain[index].pd = gCosineTable[angle];
    sAffineMain[index].pa = sAffineMain[index].pd;
    sAffineMain[index].pc = gSineTable[angle];
    sAffineMain[index].pb = -gSineTable[angle];
}

/* 0x02075928 the same for the sub screen */
void Oam_SetRotationSub(u8 index, u8 angle)
{
    sAffineSub[index].pd = gCosineTable[angle];
    sAffineSub[index].pa = sAffineSub[index].pd;
    sAffineSub[index].pc = gSineTable[angle];
    sAffineSub[index].pb = -gSineTable[angle];
}

/* 0x02075984 makes affine set index of the main screen a rotation with two scales, 0x100 = 1. It turns the other way than
 * Oam_SetRotationMain (the signs of pb and pc). */
void Oam_SetAffineMain(u8 index, s16 scaleX, s16 scaleY, u8 angle)
{
    s32 cosine = gCosineTable[angle] << 8;
    s32 sine = gSineTable[angle] << 8;

    sAffineMain[index].pa = cosine / scaleX;
    sAffineMain[index].pc = -sine / scaleY;
    sAffineMain[index].pb = sine / scaleX;
    sAffineMain[index].pd = cosine / scaleY;
}

/* 0x02075A28 the same for the sub screen */
void Oam_SetAffineSub(u8 index, s16 scaleX, s16 scaleY, u8 angle)
{
    s32 cosine = gCosineTable[angle] << 8;
    s32 sine = gSineTable[angle] << 8;

    sAffineSub[index].pa = cosine / scaleX;
    sAffineSub[index].pc = -sine / scaleY;
    sAffineSub[index].pb = sine / scaleX;
    sAffineSub[index].pd = cosine / scaleY;
}

/* 0x02075ACC fills the next affine set of the main screen from an AnimDataSrt and returns its number for the sprite entry. When all
 * are used, set 0 is filled again. */
s32 Oam_AddAffineMain(void *param)
{
    AnimDataSrt *srt = param;
    s8 index = sNextAffineMain;

    Oam_SetAffineMain(index, srt->scaleX >> 4, srt->scaleY >> 4, srt->rotation >> 8);
    sNextAffineMain--;
    if (sNextAffineMain < 0) {
        sNextAffineMain = 0;
    }
    return index;
}

/* 0x02075B30 the same for the sub screen */
s32 Oam_AddAffineSub(void *param)
{
    AnimDataSrt *srt = param;
    s8 index = sNextAffineSub;

    Oam_SetAffineSub(index, srt->scaleX >> 4, srt->scaleY >> 4, srt->rotation >> 8);
    sNextAffineSub--;
    if (sNextAffineSub < 0) {
        sNextAffineSub = 0;
    }
    return index;
}

/* 0x02075B94 the same with a rotation only: param is an animation frame without scales, its second half word is the angle */
s32 Oam_AddRotationMain(void *param)
{
    u16 *content = param;
    s8 index = sNextAffineMain;

    Oam_SetRotationMain(index, content[1] >> 8);
    sNextAffineMain--;
    if (sNextAffineMain < 0) {
        sNextAffineMain = 0;
    }
    return index;
}

/* 0x02075BE0 the same for the sub screen */
s32 Oam_AddRotationSub(void *param)
{
    u16 *content = param;
    s8 index = sNextAffineSub;

    Oam_SetRotationSub(index, content[1] >> 8);
    sNextAffineSub--;
    if (sNextAffineSub < 0) {
        sNextAffineSub = 0;
    }
    return index;
}
