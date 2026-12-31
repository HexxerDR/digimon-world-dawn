/* ov03_022341b4: hands the connection settings to another console by DS Download Play, for the Wi-Fi setup screen (move.c of
 * Nintendo's DWC utility). Our own C, but for one function:
 * Public code: pokebw2, lib/dwcutilui/src/move.c for 0x022341B4, with our names.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_c.h"
#include "ov03_util.h"

/* the program that is sent */
typedef struct {
    char *program;
    u16 *name;
    u16 *introduction;
    char *iconChar;
    char *iconPalette;
    u32 gameId;
    u8 maxPlayers; /* 0x18: gets the language's digit, '1' for Japanese */
} Ov03MoveGame;

typedef struct {
    u8 context[0x1e280]; /* the download library's */
    u8 user[0x18]; /* 0x1e280: MBUserInfo, 0x16 bytes */
    Ov03MoveCallback callback; /* 0x1e298 */
    Ov03Task *task; /* 0x1e29c */
    u8 pending; /* 0x1e2a0: an event came while there was no callback */
    u8 ended; /* 0x1e2a1 */
} Ov03Move;

/* the download library */
const void *func_ov03_022496CC(void); /* DWCi_GetChildInfo */
void func_ov03_022496DC(u8 *state, u8 *changed); /* DWCi_MOVGetStatus */
void func_ov03_02249724(void); /* DWCi_MOVFramework */
void func_ov03_02249B40(void); /* DWCi_MOVStartDownloadandBootChild */
BOOL func_ov03_02249B80(void); /* DWCi_MOVStartAdmitChild */
BOOL func_ov03_02249C68(void); /* DWCi_MOVFinalize */
void func_ov03_02249D80(void *context, Ov03MoveGame *game); /* DWCi_MOVInit */

void func_ov03_022344BC(Ov03Task *task, void *arg);
void func_ov03_022341B4(Ov03Task *task, void *arg);

Ov03MoveGame data_0225088C = {
    "dwc:/move/child.srl", 0, 0, "dwc:/move/banner.char", "dwc:/move/banner.plt", 0x159, 0,
};
Ov03Move *data_02253A74;

/* 0x02234518 DWCi_MOVlInit */
void func_ov03_02234518(Ov03MoveCallback callback)
{
    Ov03MoveGame game;

    data_02253A74 = func_ov03_0224BB48(sizeof(Ov03Move), 32);
    data_02253A74->callback = callback;
    data_02253A74->pending = FALSE;
    data_02253A74->ended = FALSE;
    game = data_0225088C;
    game.name = func_ov03_022340AC(data_02253A7C, 0);
    game.introduction = func_ov03_022340AC(data_02253A7C, 1);
    game.maxPlayers = func_ov03_02233A78() + '1';
    func_ov03_02249D80(data_02253A74->context, &game);
    if (!func_ov03_02249B80()) {
        sub_02006fdc();
    }
    data_02253A74->task = func_ov03_0224CD08(0, func_ov03_022341B4, 0, 120);
}

/* 0x022344F8 DWCi_MOVlEnd */
void func_ov03_022344F8(void)
{
    func_ov03_0224CD08(0, func_ov03_022344BC, 0, 120);
}

/* 0x022344BC taskEnd */
void func_ov03_022344BC(Ov03Task *task, void *arg)
{
    if (func_ov03_02249C68()) {
        data_02253A74->ended = TRUE;
        func_ov03_0224CC54(0, task);
    }
}

/* 0x022344A0 DWCi_MOVlIsEnd */
BOOL func_ov03_022344A0(void)
{
    return data_02253A74 == 0;
}

/* 0x02234488 DWCi_MOVlChangeCallback */
void func_ov03_02234488(Ov03MoveCallback callback)
{
    data_02253A74->callback = callback;
}

/* 0x0223447C DWCi_MOVlAdmitChild */
void func_ov03_0223447C(void)
{
    func_ov03_02249B40();
}

/* 0x02234460 DWCi_MOVlGetChild */
const void *func_ov03_02234460(void)
{
    return data_02253A74->user;
}

/* the SDK's inline function over MIi_CpuCopy16 (mi.h); the ROM works out the target before the call that gives the source */
static inline void MI_CpuCopy16(const void *src, void *dest, u32 size)
{
    sub_0200745c(src, dest, size);
}

/* 0x022341B4 taskFramework: tells the callback what happened; the states are those of the SDK's Download Play example (public code) */
void func_ov03_022341B4(Ov03Task *task, void *arg)
{
    u8 state;
    u8 changed;

    func_ov03_02249724();
    if (data_02253A74->pending && !data_02253A74->ended) {
        if (data_02253A74->callback == 0) {
            return;
        }
        data_02253A74->callback(OV03_MOVE_ENTERED);
        return;
    }
    func_ov03_022496DC(&state, &changed);
    switch (state) {
    case 5: /* a child has entered */
        if (!changed) {
            return;
        }
        MI_CpuCopy16(func_ov03_022496CC(), data_02253A74->user, 0x16);
        if (data_02253A74->callback != 0) {
            data_02253A74->callback(OV03_MOVE_ENTERED);
            return;
        }
        data_02253A74->pending = TRUE;
        return;
    case 13: /* the child has left */
        if (!changed) {
            return;
        }
        if (data_02253A74->callback != 0) {
            data_02253A74->callback(OV03_MOVE_CHILD_LEFT);
            return;
        }
        data_02253A74->pending = TRUE;
        return;
    case 20: /* the connection has ended */
    case 23:
        if (!changed) {
            return;
        }
        if (data_02253A74->callback != 0) {
            data_02253A74->callback(OV03_MOVE_ENDED);
            return;
        }
        data_02253A74->pending = TRUE;
        return;
    case 26: /* cancelled or an error */
    case 29:
        if (!changed) {
            return;
        }
        if (data_02253A74->callback != 0) {
            data_02253A74->callback(OV03_MOVE_FAILED);
            return;
        }
        data_02253A74->pending = TRUE;
        return;
    case 12: /* sent */
        if (!changed) {
            return;
        }
        if (data_02253A74->callback != 0) {
            data_02253A74->callback(OV03_MOVE_DONE);
            return;
        }
        data_02253A74->pending = TRUE;
        return;
    case 34: /* all over */
        func_ov03_0224CC54(0, task);
        func_ov03_0224BAD4(&data_02253A74);
        return;
    case 1: /* ready, starting, waiting for a child */
    case 2:
    case 3:
    case 4:
    default:
        return;
    }
}
