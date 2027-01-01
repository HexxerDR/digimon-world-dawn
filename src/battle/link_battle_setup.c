/* Overlay 2, file 0224D8F8: what comes before a wireless battle: a task that waits for the connection, and a task with two screens, on
 * which the player arranges the team and chooses a handicap; both are exchanged with the partner. 31 functions 0x0224D8F8-0x02250650.
 * .data 0x0225538C (0x190), .bss 0x0225ED18 (0x1324). Needs the compiler option -ipa file: 0x0224EF10 loads 0x0225ED18 and 0x0225EF18
 * as bases of fields of the layer at 0x0225ED20, beside 0x0225ED20 itself. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/battle.h"
#include "shared/battle_work.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/heap.h"
#include "shared/loading.h"
#include "shared/menu.h"
#include "shared/nitro_sdk.h"
#include "shared/nitro_system.h"
#include "shared/runtime.h"
#include "shared/save.h"
#include "shared/save_data.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"
#include "shared/wireless.h"

/* LinkBattleSetup_GetConnectResult, LinkBattleSetup_GetResult */
enum {
    SETUP_RUNNING = 0,
    SETUP_DONE = 1,
    SETUP_FAILED = 2
};

/* LinkConnectTask.state */
enum {
    CONNECT_START_MUSIC = 0,
    CONNECT_BEGIN = 1,
    CONNECT_WAIT = 2,
    CONNECT_WAIT_SHORT = 3,         /* five more frames */
    CONNECT_END = 4,
    CONNECT_LEAVE = 5
};

/* LinkBattleSetup.state */
enum {
    SETUP_OPEN_FORMATION = 0,
    SETUP_FADE_IN_FORMATION = 1,
    SETUP_CHOOSE_FORMATION = 2,
    SETUP_WAIT_FORMATION = 3,       /* for the team of the partner */
    SETUP_FORMATION_ERROR = 4,
    SETUP_CLOSE_FORMATION = 5,
    SETUP_OPEN_HANDICAP = 6,
    SETUP_FADE_IN_HANDICAP = 7,
    SETUP_CHOOSE_HANDICAP = 8,
    SETUP_WAIT_HANDICAP = 9,        /* for the handicap of the partner */
    SETUP_HANDICAP_ERROR = 10,
    SETUP_CLOSE_HANDICAP = 11,
    SETUP_FINISH = 12
};

/* the third parameter of Link_Send, which the partner's receiver gets */
enum {
    SETUP_MESSAGE_1 = 1,            /* nobody sends it here and it does nothing */
    SETUP_MESSAGE_TEAM = 2,         /* a LinkTeam */
    SETUP_MESSAGE_HANDICAP = 3      /* one byte */
};

/* LinkBattleSetup.sendState (what is to be sent) and .received (what has come last) */
enum {
    SETUP_NOTHING = 0,
    SETUP_TEAM = 1,
    SETUP_HANDICAP = 2
};

/* what the player does on one of the two screens */
enum {
    ACTION_NONE = 0,
    ACTION_CONFIRM = 1,             /* A or the button on the touch screen */
    ACTION_CANCEL = 2,              /* B; does nothing */
    ACTION_PICK = 3                 /* X or the other button: picks a Digimon up, or puts it down */
};

/* numbers of texts: Text_GetSystemText, then file 0 of the texts */
enum {
    SYSTEM_TEXT_SENDING_DIGIMON = 0xB4,
    SYSTEM_TEXT_DIGIMON_SENT = 0xB5,
    SYSTEM_TEXT_SENDING_HANDICAP = 0xB7,
    SYSTEM_TEXT_HANDICAP_SENT = 0xB8,
    SYSTEM_TEXT_LINK_ERROR = 0xB9,
    TEXT_SELECT_DIGIMON = 0x3e,
    TEXT_SELECT_HANDICAP = 0x3f,
    TEXT_HANDICAPS = 0x40           /* and the three behind it: full strength, then 90, 70 and 50 percent of the stats */
};

/* numbers of the sprites (QueuedSprite_Create) */
enum {
    SETUP_SPRITE_RESERVE_FRAME = 0, /* "ReliefDigimon", beside the lower row of places */
    SETUP_SPRITE_CONFIRM = 1,       /* on gLinkSetupFormationOkArea and gLinkSetupHandicapOkArea */
    SETUP_SPRITE_PICK = 2,          /* a tap on it does the same as X */
    SETUP_SPRITE_HANDICAPS = 3,     /* four buttons; image 2 * n, chosen 2 * n + 1 */
    SETUP_SPRITE_TITLE = 0x80       /* "Entry" or "Handicap", sub screen, upper edge */
};

enum {
    TEAM_PLACES = 5,                /* the columns of the formation; party[5] to [9] are the reserve */
    TEAM_SIZE = 3,                  /* Digimon that fight */
    PARTY_PLACES = 10,
    NOT_PICKED = 0xFF,
    FADE_DOWN = 0x80,               /* bit of LinkBattleSetup.fade */
    PANEL_WIDTH = 48,               /* pixels from one place to the next */
    PICK_DELAY = 20,                /* frames */
    LAYER_SLOTS = 4,
    COLOR_BLACK = 0,
    LAYERS_ALL = 0x1F,
    LINK_BROKEN = 2                 /* LinkBattleSetup.isBroken */
};

/* pictures of the sprites */
enum {
    SETUP_IMAGE_PICK = 0x179,
    SETUP_IMAGE_ENTRY = 0x1EB,
    SETUP_IMAGE_HANDICAP = 0x1EC,
    SETUP_IMAGE_RESERVE_FRAME = 0x1F1,
    SETUP_IMAGE_HANDICAP_BUTTON = 0x21B,
    SETUP_IMAGE_CONFIRM = 0x21C
};

/* What one player sends to the other: the ids of the Digimon by column, their data, and what they wear (kind of item, NO_ITEM = nothing) */
typedef struct LinkTeam {
    s32 formation[5];               /* 0x000 */
    DigimonData digimon[3];         /* 0x014 */
    u16 equip0[3];                  /* 0x440 */
    u16 equip1[3];                  /* 0x446 */
    u16 equip2[3];                  /* 0x44C */
} LinkTeam;

/* The task LinkBattleSetup_Task */
typedef struct LinkBattleSetup {
    u8 pad0[0x1C];
    u8 state;               /* 0x1C: SETUP_... */
    u8 substate;            /* 0x1D: step within the state */
    u8 pad1E[2];
    u8 result;              /* 0x20: SETUP_DONE or SETUP_FAILED */
    u8 sendState;           /* 0x21: SETUP_TEAM, SETUP_HANDICAP */
    u8 received;            /* 0x22 */
    u8 unused23;            /* 0x23 */
    s32 lastMessage;        /* 0x24: read by nothing */
    u8 isBroken;            /* 0x28: 2 = the connection has failed */
    u8 statusWindow;        /* 0x29 */
    u8 pad2A[2];
    s32 mainCycle;          /* 0x2C: palette effect */
    u8 unused30[4];
    s32 subCycle;           /* 0x34 */
    u8 unused38[4];
    u8 panelStep;           /* 0x3C: LinkBattleSetup_UpdateStatusPanel, 0 = nothing to do */
    u8 isPanelOpen;         /* 0x3D */
    s16 panelWait;          /* 0x3E: frames */
    s32 shownSpecies;       /* 0x40: -1 = none */
    u8 cursor;              /* 0x44: place 0 to 7; number of the handicap */
    u8 pickedPlace;         /* 0x45: the panel there blinks, NOT_PICKED = none */
    u8 isPicked;            /* 0x46 */
    u8 fade;                /* 0x47: 0 to 0x20, FADE_DOWN */
    s32 party[10];          /* 0x48: ids, 0 = empty place */
    void *unusedBlockA;     /* 0x70 */
    void *unusedBlockB;     /* 0x74 */
    LinkTeam *ownTeam;      /* 0x78 */
    LinkTeam *partnerTeam;  /* 0x7C */
    u8 *ownHandicap;        /* 0x80 */
    u8 *partnerHandicap;    /* 0x84 */
    s32 timer;              /* 0x88 */
} LinkBattleSetup;

/* The task LinkBattleSetup_ConnectTask */
typedef struct LinkConnectTask {
    u8 pad0[0x1C];
    u8 state;               /* 0x1C: CONNECT_... */
    u8 result;              /* 0x1D: SETUP_... */
    u8 pad1E[2];
    s32 timer;              /* 0x20 */
} LinkConnectTask;

/* Parts of a loaded layer. The same object as the shared BattleLayer, with the types that this file needs. */
typedef struct ResImage {
    u16 w;              /* pixels */
    u16 h;
    u8 pad4[8];
    u8 data[4];         /* 0x0C: the data starts here */
} ResImage;

typedef struct ResPalette {
    u8 pad0[0xC];
    void *data;         /* 0x0C */
} ResPalette;

typedef struct Layer {
    void *paletteFile;  /* 0x000 */
    u8 otherFiles[8];
    ResPalette *palette; /* 0x00C */
    void *chars;        /* 0x010 */
    ResImage *screen;   /* 0x014 */
    u8 pad18[0x218 - 0x18];
    u16 tile;           /* 0x218: result of Video_LoadCharsMain or ..Sub */
    u8 pad21A[2];
} Layer;                /* 0x21C */

typedef struct LayerSlot {
    u8 active;          /* 0x000 */
    u8 bg;              /* 0x001 */
    u8 pad2[2];
    Layer layer;        /* 0x004 */
} LayerSlot;            /* 0x220 */

typedef struct LayerInit {
    u8 bg;              /* 0x00 */
    u8 pad1[3];
    s32 graphic;        /* 0x04: number for BattleLayer_Load; of number 0 only six rows are drawn */
    s16 x;              /* 0x08: in tiles */
    s16 y;              /* 0x0A */
} LayerInit;            /* 0x0C */

typedef struct Equip {
    u8 pad0[4];
    u16 id;             /* 0x04 */
} Equip;

/* What Background_CopyScreenMain and ..Sub take; owner display.c */
typedef struct ScreenCopy {
    u8 bg;
    u16 firstTile;
    u16 palette;
    u16 x;          /* 0x06 */
    u16 y;          /* 0x08 */
    u16 srcX;
    u16 srcY;
    u16 width;      /* 0x0E */
    u16 height;     /* 0x10 */
    void *src;      /* 0x14 */
    u16 srcWidth;
    u16 srcHeight;
} ScreenCopy;

void LinkBattleSetup_ConnectTask(void);
void LinkBattleSetup_OnReceive(s32 unused, s32 message);
/* the task and the functions for its states */
void LinkBattleSetup_Task(void);
s32 LinkBattleSetup_HandleMessage(LinkBattleSetup *work);
void LinkBattleSetup_SendNext(LinkBattleSetup *work);
void LinkBattleSetup_OpenFormationScreen(LinkBattleSetup *work);
void LinkBattleSetup_FadeInFormation(LinkBattleSetup *work);
void LinkBattleSetup_ChooseFormation(LinkBattleSetup *work);
void LinkBattleSetup_UpdateStatusPanel(LinkBattleSetup *work);
void LinkBattleSetup_CloseStatusPanel(LinkBattleSetup *work);
void LinkBattleSetup_WaitFormation(LinkBattleSetup *work);
void LinkBattleSetup_ShowFormationError(LinkBattleSetup *work);
void LinkBattleSetup_CloseFormationScreen(LinkBattleSetup *work);
void LinkBattleSetup_OpenHandicapScreen(LinkBattleSetup *work);
void LinkBattleSetup_FadeInHandicap(LinkBattleSetup *work);
void LinkBattleSetup_ChooseHandicap(LinkBattleSetup *work);
void LinkBattleSetup_WaitHandicap(LinkBattleSetup *work);
void LinkBattleSetup_ShowHandicapError(LinkBattleSetup *work);
void LinkBattleSetup_CloseHandicapScreen(LinkBattleSetup *work);
void LinkBattleSetup_Finish(LinkBattleSetup *work);
void LinkBattleSetup_CopyTextTemplate(TextTemplate *src, BattleText *dst);
BOOL LinkBattleSetup_IsStatusPanelReady(LinkBattleSetup *work);
void LinkBattleSetup_FillSnapshot(LinkBattleSetup *work);
void LinkBattleSetup_DrawCursor(u8 place);
void LinkBattleSetup_EraseCursor(void);
void LinkBattleSetup_BlinkPicked(LinkBattleSetup *work);

static inline void *Alloc(s32 size, s32 align) {
    void *block;
    u32 used;
    block = NNS_FndAllocFromExpHeapEx(gHeap, size, align);
    if (block != 0) {
        Heap_CountAlloc();
    }
    if (Overlay_IsMapLoaded() != 0) {
        used = Heap_GetUsedSize();
        if (used <= gHeapPeak) {
            used = gHeapPeak;
        }
        gHeapPeak = used;
    }
    return block;
}

/* .data, sorted by size */
/* 0x0225538C */
u8 gLinkSetupPickDelay = PICK_DELAY; /* frames until the next Digimon can be picked up or put down */
/* 0x02255396 */
Quad16 gLinkSetupFormationOkArea[1] = { { 16, 168, 111, 183 } }; /* touch areas: left, top, right, bottom */
/* 0x0225538E */
Quad16 gLinkSetupHandicapOkArea[1] = { { 16, 168, 111, 183 } };
/* 0x022553D0 */
LayerInit gLinkSetupHandicapSubLayers[2] = { { 3, { 0 }, 197, 0, 0 }, { 1, { 0 }, 195, 0, 0 } };
/* 0x022553B8 */
LayerInit gLinkSetupHandicapMainLayers[2] = { { 3, { 0 }, 197, 0, 0 }, { 2, { 0 }, 191, 0, 0 } };
/* 0x022553A0 */
LayerInit gLinkSetupFormationSubLayers[2] = { { 3, { 0 }, 189, 0, 0 }, { 1, { 0 }, 193, 0, 0 } };
/* 0x022553E8 */
Quad16 gLinkSetupHandicapAreas[4] = {
    { 64, 16, 191, 47 }, { 64, 48, 191, 79 }, { 64, 80, 191, 111 }, { 64, 112, 191, 143 },
};
/* 0x02255408 */
LayerInit gLinkSetupFormationMainLayers[3] = { { 3, { 0 }, 189, 0, 0 }, { 2, { 0 }, 191, 0, 0 }, { 2, { 0 }, 0, 0, 6 } };
/* 0x0225542C */
TextTemplate gLinkSetupHandicapTitle = {
    10, 2, 129, 0, { 12, 0, 0, 0 }, 0xFFFF, 2, { 0 }, 20, 4, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0,
};
/* 0x02255458 */
TextTemplate gLinkSetupFirstHandicapText = {
    7, 13, 133, 0, { 12, 0, 0, 0 }, 100, 2, { 0 }, 18, 4, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0,
};
/* 0x02255484 */
TextTemplate gLinkSetupFormationTitle = {
    10, 2, 129, 0, { 12, 0, 0, 0 }, 0xFFFF, 2, { 0 }, 20, 4, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0,
};
/* 0x022554B0 */
TextTemplate gLinkSetupHandicapText = {
    7, 13, 133, 0, { 12, 0, 0, 0 }, 100, 2, { 0 }, 18, 4, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0,
};
/* 0x022554DC */
Quad16 gLinkSetupPlaceAreas[8] = {
    { 8, 48, 55, 95 }, { 56, 48, 103, 95 }, { 104, 48, 151, 95 }, { 152, 48, 199, 95 },
    { 200, 48, 247, 95 }, { 104, 96, 151, 143 }, { 152, 96, 199, 143 }, { 200, 96, 247, 143 },
};

/* .bss: the compiler lays it out from the last definition to the first */
/* 0x0225F7BC */
LayerSlot gLinkSetupSubLayers[4];
/* 0x0225EF3C */
LayerSlot gLinkSetupMainLayers[4];
/* 0x0225ED20 */
Layer gLinkSetupCursorLayer;
/* 0x0225ED1C */
s32 gLinkSetupMessage; /* SETUP_MESSAGE_... that has just come, 0 = none */
/* 0x0225ED19 */
u8 gLinkSetupResult;
/* 0x0225ED18 */
u8 gLinkSetupConnectResult;

/* 0x0224D8F8 starts the task that waits for the connection */
void LinkBattleSetup_Connect(void) {
    LinkConnectTask *work = Task_Create(LinkBattleSetup_ConnectTask, 0x118);
    work->state = CONNECT_START_MUSIC;
    work->result = SETUP_RUNNING;
    gLinkSetupConnectResult = SETUP_RUNNING;
}

/* 0x0224D928 */
u8 LinkBattleSetup_GetConnectResult(void)
{
    return gLinkSetupConnectResult;
}

/* 0x0224D938 starts the task with the two screens; it ends with a value in LinkBattleSetup_GetResult */
void LinkBattleSetup_Start(void) {
    LinkBattleSetup *work = Task_Create(LinkBattleSetup_Task, 0x118);
    work->state = SETUP_OPEN_FORMATION;
    work->substate = 0;
    work->sendState = SETUP_NOTHING;
    work->received = SETUP_NOTHING;
    work->unused23 = 0;
    work->isBroken = 0;
    work->unusedBlockA = Alloc(2, 4);
    work->unusedBlockB = Alloc(2, 4);
    work->ownTeam = Alloc(sizeof(LinkTeam), 4);
    work->partnerTeam = Alloc(sizeof(LinkTeam), 4);
    work->ownHandicap = Alloc(1, 4);
    work->partnerHandicap = Alloc(1, 4);
    Window_SetLayersMain(0, 1);
    gLinkSetupResult = SETUP_RUNNING;
    Link_SetReceiver(LinkBattleSetup_OnReceive);
    gLinkSetupMessage = 0;
}

/* 0x0224DB78 */
u8 LinkBattleSetup_GetResult(void)
{
    return gLinkSetupResult;
}

/* 0x0224DB88 waits for the connection and leaves the result in gLinkSetupConnectResult. LinkStub_GetError answers 2 or 3 after an error.
   Oddity of the original: an error in the five frames after the connection is overwritten with SETUP_DONE. */
void LinkBattleSetup_ConnectTask(void) {
    LinkConnectTask *work = Task_GetCurrent();
    s32 error = LinkStub_GetError();
    switch (work->state) {
    case CONNECT_START_MUSIC:
        Sound_PlayMusic(0x10);
        work->state = CONNECT_BEGIN;
        break;
    case CONNECT_BEGIN:
        LinkStub_Begin(3);
        work->state = CONNECT_WAIT;
        break;
    case CONNECT_WAIT:
        if (error == 3) {
            LinkStub_Cancel();
            work->result = SETUP_FAILED;
            work->state = CONNECT_END;
        } else if (error == 2) {
            LinkStub_Cancel();
            work->result = SETUP_FAILED;
            work->state = CONNECT_END;
        } else if (LinkStub_IsConnected()) {
            work->timer = 5;
            work->state++;
        }
        break;
    case CONNECT_WAIT_SHORT:
        if (work->timer > 0) {
            work->timer--;
            break;
        }
        if (error == 3) {
            LinkStub_Cancel();
            work->result = SETUP_FAILED;
            work->state = CONNECT_END;
        }
        work->result = SETUP_DONE;
        work->state++;
        break;
    case CONNECT_END:
        work->state++;
        break;
    case CONNECT_LEAVE:
        gLinkSetupConnectResult = work->result;
        Task_End(work);
        work->state++;
        break;
    }
}

/* 0x0224DCC8 receiver of the link layer: only remembers the kind of the message */
void LinkBattleSetup_OnReceive(s32 unused, s32 message)
{
    gLinkSetupMessage = message;
}

/* 0x0224DCD8 the task. If the connection fails while the player chooses or waits, it closes the screen and ends with SETUP_FAILED; since
   the error state starts at its step 2, the text about the error is not shown. */
void LinkBattleSetup_Task(void) {
    LinkBattleSetup *work = Task_GetCurrent();
    u32 errors;

    if (work->isBroken == 0 && (errors = Link_GetErrors()) != 0) {
        if (errors & LINK_ERROR_BROKEN) {
            Link_SetFailed();
        }
        if (work->state == SETUP_CHOOSE_FORMATION || work->state == SETUP_WAIT_FORMATION) {
            work->isBroken = LINK_BROKEN;
            work->state = SETUP_FORMATION_ERROR;
            work->substate = 2;
        } else if (work->state == SETUP_CHOOSE_HANDICAP || work->state == SETUP_WAIT_HANDICAP) {
            work->isBroken = LINK_BROKEN;
            work->state = SETUP_HANDICAP_ERROR;
            work->substate = 2;
        }
    }
    work->lastMessage = LinkBattleSetup_HandleMessage(work);
    gLinkSetupMessage = 0;
    switch (work->state) {
    case SETUP_OPEN_FORMATION:
        if (Link_IsPartnerReady()) {
            LinkBattleSetup_OpenFormationScreen(work);
            gLinkSetupPickDelay = 0;
        }
        break;
    case SETUP_FADE_IN_FORMATION:
        LinkBattleSetup_FadeInFormation(work);
        break;
    case SETUP_CHOOSE_FORMATION:
        LinkBattleSetup_ChooseFormation(work);
        break;
    case SETUP_WAIT_FORMATION:
        LinkBattleSetup_WaitFormation(work);
        break;
    case SETUP_FORMATION_ERROR:
        LinkBattleSetup_ShowFormationError(work);
        break;
    case SETUP_CLOSE_FORMATION:
        LinkBattleSetup_CloseFormationScreen(work);
        break;
    case SETUP_OPEN_HANDICAP:
        LinkBattleSetup_OpenHandicapScreen(work);
        break;
    case SETUP_FADE_IN_HANDICAP:
        LinkBattleSetup_FadeInHandicap(work);
        break;
    case SETUP_CHOOSE_HANDICAP:
        LinkBattleSetup_ChooseHandicap(work);
        break;
    case SETUP_WAIT_HANDICAP:
        LinkBattleSetup_WaitHandicap(work);
        break;
    case SETUP_HANDICAP_ERROR:
        LinkBattleSetup_ShowHandicapError(work);
        break;
    case SETUP_CLOSE_HANDICAP:
        LinkBattleSetup_CloseHandicapScreen(work);
        break;
    case SETUP_FINISH:
        LinkBattleSetup_Finish(work);
        Task_End(Task_GetCurrent());
        break;
    }
    if (work->state <= SETUP_CLOSE_FORMATION) {
        LinkBattleSetup_UpdateStatusPanel(work);
    }
    if (work->state <= SETUP_CLOSE_FORMATION) {     /* asked twice in the ROM */
        BattlePanel_UpdateAll();
    }
    QueuedSprite_UpdateAll();
    LinkBattleSetup_SendNext(work);
}

/* 0x0224DEA8 takes over what the partner has sent; returns the kind of the message */
s32 LinkBattleSetup_HandleMessage(LinkBattleSetup *work) {
    switch (gLinkSetupMessage) {
    case SETUP_MESSAGE_1:
        break;
    case SETUP_MESSAGE_TEAM:
        MI_CpuCopy8(Link_GetReceived(), work->partnerTeam, sizeof(LinkTeam));
        work->received = SETUP_TEAM;
        break;
    case SETUP_MESSAGE_HANDICAP:
        MI_CpuCopy8(Link_GetReceived(), work->partnerHandicap, 1);
        work->received = SETUP_HANDICAP;
        break;
    }
    return gLinkSetupMessage;
}

/* 0x0224DF1C sends what waits for it, as soon as nothing else is on its way */
void LinkBattleSetup_SendNext(LinkBattleSetup *work) {
    if (Link_IsSending() || work->sendState == SETUP_NOTHING) {
        return;
    }
    if (work->sendState == SETUP_TEAM) {
        Link_Send(work->ownTeam, sizeof(LinkTeam), SETUP_MESSAGE_TEAM);
        work->sendState = SETUP_NOTHING;
    } else if (work->sendState == SETUP_HANDICAP) {
        Link_Send(work->ownHandicap, 1, SETUP_MESSAGE_HANDICAP);
        work->sendState = SETUP_NOTHING;
    }
}

/* 0x0224DF88 fills a text object from a template, all but the place on the screen */
void LinkBattleSetup_CopyTextTemplate(TextTemplate *src, BattleText *dst) {
    dst->bg = src->bg;
    dst->tile = src->tile;
    dst->font = src->font;
    dst->width = src->width;
    dst->height = src->height;
    dst->buffer = src->buffer;
    dst->map = src->map;
    dst->flags = src->flags;
}

/* 0x0224DFCC opens the screens for the formation, still dark. Step 0: pictures, status window, sprites, title; step 1: a panel for each
   Digimon of the party. On the main screen a column is 48 pixels wide; the reserve stands in the lower row. */
void LinkBattleSetup_OpenFormationScreen(LinkBattleSetup *work)
{
    s32 k;
    u32 colorCount;
    u32 firstColor;
    LayerInit *init;
    LayerSlot *slot;
    u32 i;
    Layer *layer;
    LayerInit *subInit;
    LayerSlot *subSlot;
    u32 j;
    u32 subFirstColor;
    u32 subColorCount;
    Layer *subLayer;
    u8 count;
    s32 *party;
    DigimonData *digimon;
    ScreenCopy copy;
    BattleText text;

    switch (work->substate) {
    case 0:
        Screen_SetMode(0);
        Video_HideLayersMain(LAYERS_ALL);
        Video_HideLayersSub(LAYERS_ALL);
        BattleSprite_Init();
        BattleSprite_Start(-1, 0);
        Background_SetScrollSub(0, 0, 0);
        Background_SetScrollSub(1, 0, 0);
        Background_SetScrollSub(2, 0, 0);
        Background_SetScrollSub(3, 0, 0);
        Background_SetScrollMain(0, 0, 0);
        Background_SetScrollMain(1, 0, 0);
        Background_SetScrollMain(2, 0, 0);
        Background_SetScrollMain(3, 0, 0);
        Background_SetPrioritiesMain(0, 1, 2, 3);
        Background_SetPrioritiesSub(0, 2, 1, 3);
        Font_LoadMain(FONT_00, 1, 0xa);
        Font_LoadMain(FONT_DG, 2, 0x10);
        Font_LoadMain(FONT_S, 3, 0x10);
        Font_LoadMain(FONT_S2, 4, 0x10);
        Font_LoadSub(FONT_00, 5, 0xc);
        Font_LoadSub(FONT_DG, 6, 0xe);
        Font_LoadSub(FONT_S, 7, 0xe);
        Font_LoadSub(FONT_S2, 8, 0xe);
        Font_LoadSub(FONT_DG, 9, 0x10);
        Font_LoadSub(FONT_S, 0xa, 0x10);
        Font_LoadSub(FONT_S2, 0xb, 0x10);
        BattlePanel_InitAll();
        QueuedSprite_InitAll();
        Window_SetLayersSub(0, 1);

        for (k = 0; k < LAYER_SLOTS; k++) {
            gLinkSetupMainLayers[k].active = 0;
            gLinkSetupSubLayers[k].active = 0;
        }

        firstColor = 0;
        init = gLinkSetupFormationMainLayers;
        slot = gLinkSetupMainLayers;
        for (i = 0; i < 3; init++, slot++, i++) {
            layer = &slot->layer;
            slot->bg = init->bg;
            BattleLayer_Load(init->graphic, layer);
            layer->tile = Video_LoadCharsMain(slot->bg, -1, layer->chars);
            colorCount = Palette_GetSize(layer->paletteFile, layer->palette) >> 1;
            Palette_LoadMain((u16)firstColor, (u16)colorCount, layer->palette->data);
            copy.bg = slot->bg;
            copy.firstTile = layer->tile;
            copy.palette = firstColor / 16;
            copy.x = init->x;
            copy.y = init->y;
            copy.srcX = 0;
            copy.srcY = 0;
            copy.width = layer->screen->w / 8;
            if (init->graphic == 0) {
                copy.height = 6;
            } else {
                copy.height = layer->screen->h / 8;
            }
            copy.src = layer->screen->data;
            copy.srcWidth = layer->screen->w / 8;
            copy.srcHeight = layer->screen->h / 8;
            Background_CopyScreenMain(&copy);
            Background_SetScrollMain(slot->bg, 0, 0);
            slot->active = 1;
            firstColor += colorCount;
        }
        work->mainCycle = PaletteCycle_StartMain(2, 0xe, 6, 1, PALETTE_ENDLESS);
        BattleLayer_Load(2, &gLinkSetupCursorLayer);

        subFirstColor = 0x40;
        subInit = gLinkSetupFormationSubLayers;
        subSlot = gLinkSetupSubLayers;
        for (j = 0; j < 2; subInit++, subSlot++, j++) {
            subLayer = &subSlot->layer;
            subSlot->bg = subInit->bg;
            BattleLayer_Load(subInit->graphic, subLayer);
            subLayer->tile = Video_LoadCharsSub(subSlot->bg, -1, subLayer->chars);
            subColorCount = Palette_GetSize(subLayer->paletteFile, subLayer->palette) >> 1;
            Palette_LoadSub((u16)subFirstColor, (u16)subColorCount, subLayer->palette->data);
            copy.bg = subSlot->bg;
            copy.firstTile = subLayer->tile;
            copy.palette = subFirstColor / 16;
            copy.x = subInit->x;
            copy.y = subInit->y;
            copy.srcX = 0;
            copy.srcY = 0;
            copy.width = subLayer->screen->w / 8;
            copy.height = subLayer->screen->h / 8;
            copy.src = subLayer->screen->data;
            copy.srcWidth = subLayer->screen->w / 8;
            copy.srcHeight = subLayer->screen->h / 8;
            Background_CopyScreenSub(&copy);
            Background_SetScrollSub(subInit->bg, 0, 0);
            subSlot->active = 1;
            subFirstColor += subColorCount;
        }
        Palette_LockMain();
        Palette_LockSub();
        MenuPanels_Start();
        PanelGraphic_LoadSub(0, 0);
        work->statusWindow = (u8)PanelWindow_Open(0, 1, 1, 8);
        work->subCycle = PaletteCycle_StartSub(0x42, 0xe, 6, 1, PALETTE_ENDLESS);

        QueuedSprite_Create(SETUP_IMAGE_ENTRY, 0, 8, 15, 0, SETUP_SPRITE_TITLE);
        QueuedSprite_Show(SETUP_SPRITE_TITLE);
        QueuedSprite_Create(SETUP_IMAGE_RESERVE_FRAME, 24, 144, 3, 0, SETUP_SPRITE_RESERVE_FRAME);
        QueuedSprite_Show(SETUP_SPRITE_RESERVE_FRAME);
        QueuedSprite_SetPriority(SETUP_SPRITE_RESERVE_FRAME, 1);
        QueuedSprite_Create(SETUP_IMAGE_CONFIRM, 16, 168, 13, 0, SETUP_SPRITE_CONFIRM);
        QueuedSprite_Show(SETUP_SPRITE_CONFIRM);
        QueuedSprite_SetPriority(SETUP_SPRITE_CONFIRM, 1);
        QueuedSprite_Create(SETUP_IMAGE_PICK, 184, 152, 14, 0, SETUP_SPRITE_PICK);
        QueuedSprite_Show(SETUP_SPRITE_PICK);
        QueuedSprite_SetPriority(SETUP_SPRITE_PICK, 1);
        TextFile_OpenAndLoad(0);

        LinkBattleSetup_CopyTextTemplate(&gLinkSetupFormationTitle, &text);
        Text_Init(&text);
        Text_Draw(&text, TextFile_GetText(TEXT_SELECT_DIGIMON), 0, TEXT_NO_LIMIT);
        Text_ShowOnBackground(gLinkSetupFormationTitle.x, gLinkSetupFormationTitle.y, &text);
        Text_Free(&text);

        G2x_SetBlendAlpha_(REG_BLDCNT_ADDR, 2, 0x1d, 0xa, 0xc);
        LinkIcon_ShowSub(7, 0xf);
        work->substate++;
        break;
    case 1:
        party = Party_GetIds();
        for (k = 0; k < PARTY_PLACES; k++) {
            work->party[k] = *party++;
        }
        count = 0;
        for (k = 0, party = work->party; k < PARTY_PLACES; party++, k++) {
            if (*party != 0) {
                digimon = Digimon_Find(*party);
                BattlePanel_SetStat(count, digimon->id, digimon->hpMax, digimon->mpMax);
                BattlePanel_Reserve(count);
                if (k < TEAM_PLACES) {
                    BattlePanel_Create(count, k * PANEL_WIDTH + 8, 96);
                } else {
                    BattlePanel_Create(count, (k - TEAM_PLACES) * PANEL_WIDTH + 104, 144);
                }
                BattlePanel_SetPriority(count, 2);
                count++;
            }
        }
        work->cursor = 0;
        LinkBattleSetup_DrawCursor(0);
        work->isPanelOpen = 0;
        if (work->party[work->cursor] != 0) {
            work->panelStep = 1;
        }
        work->pickedPlace = NOT_PICKED;
        Sound_PlayMusic(MUSIC_MENU);
        work->state = SETUP_FADE_IN_FORMATION;
        work->substate = 0;
        break;
    }
}

/* 0x0224E72C both screens become bright; at least 30 frames */
void LinkBattleSetup_FadeInFormation(LinkBattleSetup *work) {
    switch (work->substate) {
    case 0:
        Palette_UnlockMain();
        Palette_UnlockSub();
        Video_ShowLayersMain(LAYERS_ALL);
        Video_ShowLayersSub(LAYERS_ALL);
        work->timer = 30;
        Palette_FadeInMain(COLORS_BG, PALETTE_COLORS, COLOR_BLACK, 0, 4);
        Palette_FadeInMain(COLORS_BG_EXT, EXT_PALETTE_COLORS, COLOR_BLACK, 0, 4);
        Palette_FadeInMain(COLORS_OBJ, PALETTE_COLORS, COLOR_BLACK, 0, 4);
        Palette_FadeInMain(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, COLOR_BLACK, 0, 4);
        Palette_FadeInSub(COLORS_BG, PALETTE_COLORS, COLOR_BLACK, 0, 4);
        Palette_FadeInSub(COLORS_BG_EXT, EXT_PALETTE_COLORS, COLOR_BLACK, 0, 4);
        Palette_FadeInSub(COLORS_OBJ, PALETTE_COLORS, COLOR_BLACK, 0, 4);
        Palette_FadeInSub(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, COLOR_BLACK, 0, 4);
        work->substate++;
        break;
    case 1:
        if (--work->timer > 0) {
            return;
        }
        if (Palette_IsAnyFadingMain()) {
            return;
        }
        if (Palette_IsAnyFadingSub()) {
            return;
        }
        work->state = SETUP_CHOOSE_FORMATION;
        work->substate = 0;
        break;
    }
}

/* 0x0224E8B8 is the status panel done with showing a Digimon? */
BOOL LinkBattleSetup_IsStatusPanelReady(LinkBattleSetup *work) {
    return work->panelStep == 0;
}

/* 0x0224E8CC the player arranges the team: places 0 to 4 = the columns, 5 to 7 = the reserve. X or its button picks up the Digimon under
   the cursor, a second time puts it down there; two Digimon change places. An empty place of the reserve takes nobody, and at most three
   can stand in the columns. A or its button ends it and sends the team. */
void LinkBattleSetup_ChooseFormation(LinkBattleSetup *work) {
    s32 action;
    s32 i;
    u8 oldCursor;
    u8 count;
    s32 other;              /* id of the Digimon under the cursor */
    DigimonData *digimon;
    u8 isMoved;

    if (gLinkSetupPickDelay != 0) {
        gLinkSetupPickDelay--;
    }
    /* two gotos to the one call at the end: a call and a return at both places give other bytes */
    if (work->substate != 0) {
        goto end;
    }
    oldCursor = work->cursor;
    action = ACTION_NONE;
    if ((TouchArea_Check(gLinkSetupFormationOkArea, 1) >> 8) != TOUCH_NONE) {
        action = ACTION_CONFIRM;
    }
    if (Keys_Pressed() & KEY_A) {
        gLinkSetupPickDelay = 0;
        action = ACTION_CONFIRM;
    } else if (Keys_Pressed() & KEY_B) {
        gLinkSetupPickDelay = 0;
        action = ACTION_CANCEL;
    } else if ((Keys_Pressed() & KEY_X) || Sprite_IsTapped(SETUP_SPRITE_PICK) != 0) {
        action = ACTION_PICK;
    } else {
        u8 touched = TouchArea_Check(gLinkSetupPlaceAreas, 8);
        if (touched != TOUCH_NONE) {
            work->cursor = touched;
        }
        if ((Keys_Pressed() & KEY_UP) && work->cursor >= TEAM_PLACES) {
            work->cursor -= 3;
        }
        if (Keys_Pressed() & KEY_DOWN) {
            if (work->cursor <= 2) {
                work->cursor = 5;
            } else if (work->cursor < TEAM_PLACES) {
                work->cursor += 3;
            }
        }
        if ((Keys_Pressed() & KEY_LEFT) && work->cursor != 0) {
            if (work->cursor == 5) {
                work->cursor = 1;
            } else {
                work->cursor--;
            }
        }
        if ((Keys_Pressed() & KEY_RIGHT) && work->cursor != 4 && work->cursor != 7) {
            work->cursor++;
        }
    }
    if (action == ACTION_CONFIRM && LinkBattleSetup_IsStatusPanelReady(work) == 1) {
        Sound_PlayEffect(SOUND_CONFIRM);
        LinkBattleSetup_EraseCursor();
        Party_SetAll(&work->party[0]);
        LinkBattleSetup_FillSnapshot(work);
        Dialog_OpenSystemText(SYSTEM_TEXT_SENDING_DIGIMON, 0, -1, 0xE, 0xF, DIALOG_NO_QUESTION | DIALOG_MAIN);
        work->state = SETUP_WAIT_FORMATION;
        work->substate = 0;
    } else if (action == ACTION_CANCEL && LinkBattleSetup_IsStatusPanelReady(work) == 1) {
        /* B does nothing, but the original asks for it */
    } else if (action == ACTION_PICK && LinkBattleSetup_IsStatusPanelReady(work) == 1) {
        if (gLinkSetupPickDelay != 0) {
            goto end;
        }
        gLinkSetupPickDelay = PICK_DELAY;
        Sound_PlayEffect(SOUND_CONFIRM);
        if (work->isPicked == 0) {
            if (work->party[work->cursor] != 0) {
                work->isPicked = 1;
                work->pickedPlace = work->cursor;
                work->fade = 0;
            }
        } else {
            isMoved = 0;
            other = work->party[work->cursor];
            if (other == 0) {
                if (work->cursor < TEAM_PLACES) {
                    count = 0;
                    for (i = 0; i < TEAM_PLACES; i++) {
                        if (work->party[i] != 0) {
                            count++;
                        }
                    }
                    if (work->pickedPlace < TEAM_PLACES || count < TEAM_SIZE) {
                        work->party[work->cursor] = work->party[work->pickedPlace];
                        work->party[work->pickedPlace] = 0;
                        isMoved = 1;
                    }
                }
            } else if (work->pickedPlace < TEAM_PLACES || (work->pickedPlace >= TEAM_PLACES && work->cursor < TEAM_PLACES)) {
                work->party[work->cursor] = work->party[work->pickedPlace];
                work->party[work->pickedPlace] = other;
                if (work->cursor != work->pickedPlace) {
                    isMoved = 1;
                } else {
                    work->isPicked = 0;
                }
            }
            if (isMoved == 1) {
                count = 0;
                for (i = 0; i < PARTY_PLACES; i++) {
                    if (work->party[i] != 0) {
                        digimon = Digimon_Find(work->party[i]);
                        BattlePanel_Delete((s8)count);
                        BattlePanel_SetStat(count, digimon->id, digimon->hpMax, digimon->mpMax);
                        BattlePanel_Reserve(count);
                        if (i < TEAM_PLACES) {
                            BattlePanel_Create(count, i * PANEL_WIDTH + 8, 96);
                        } else {
                            BattlePanel_Create(count, (i - TEAM_PLACES) * PANEL_WIDTH + 104, 144);
                        }
                        BattlePanel_SetPriority(count, 2);
                        count++;
                    }
                }
                work->isPicked = 0;
            }
        }
    } else if (oldCursor != work->cursor) {
        Sound_PlayEffect(SOUND_CURSOR);
        LinkBattleSetup_EraseCursor();
        LinkBattleSetup_DrawCursor(work->cursor);
    }
    if (work->panelStep == 0) {
        if (work->party[work->cursor] == 0) {
            LinkBattleSetup_CloseStatusPanel(work);
        } else {
            digimon = Digimon_Find(work->party[work->cursor]);
            if (digimon == NULL) {
                LinkBattleSetup_CloseStatusPanel(work);
            } else if (work->shownSpecies != digimon->species) {
                work->panelStep = 1;
            }
        }
    }
end:
    LinkBattleSetup_BlinkPicked(work);
}

/* 0x0224ED4C copies the Digimon of the five columns and what they wear into ownTeam and has it sent. Only the id of the unused places is
   cleared, the rest of them is what stood on the stack. */
void LinkBattleSetup_FillSnapshot(LinkBattleSetup *work) {
    DigimonData blank;
    s32 i;
    u8 count = 0;
    Equip *equip;
    for (i = 0; i < TEAM_PLACES; i++) {
        work->ownTeam->formation[i] = work->party[i];
        if (work->party[i] != 0) {
            memcpy(&work->ownTeam->digimon[count], Digimon_Find(work->party[i]), sizeof(DigimonData));
            equip = Bag_GetEquipOf(work->party[i], 0);
            if (equip != NULL) {
                work->ownTeam->equip0[count] = equip->id;
            } else {
                work->ownTeam->equip0[count] = NO_ITEM;
            }
            equip = Bag_GetEquipOf(work->party[i], 1);
            if (equip != NULL) {
                work->ownTeam->equip1[count] = equip->id;
            } else {
                work->ownTeam->equip1[count] = NO_ITEM;
            }
            equip = Bag_GetEquipOf(work->party[i], 2);
            if (equip != NULL) {
                work->ownTeam->equip2[count] = equip->id;
            } else {
                work->ownTeam->equip2[count] = NO_ITEM;
            }
            count++;
        }
    }
    blank.id = 0;
    for (i = count; i < TEAM_SIZE; i++) {
        memcpy(&work->ownTeam->digimon[i], &blank, sizeof(DigimonData));
        work->ownTeam->equip0[i] = NO_ITEM;
        work->ownTeam->equip1[i] = NO_ITEM;
        work->ownTeam->equip2[i] = NO_ITEM;
    }
    work->sendState = SETUP_TEAM;
}

/* 0x0224EF10 draws the frame around a place (0 to 7). The picture is reached through a pointer to the layer, the other fields directly:
   the ROM shows both. */
void LinkBattleSetup_DrawCursor(u8 place) {
    Layer *layer;
    ScreenCopy copy;
    u16 y;
    u32 paletteSize;

    Background_FillMain(1, 0, 5, 0x20, 0xE, 0);
    layer = &gLinkSetupCursorLayer;
    gLinkSetupCursorLayer.tile = Video_LoadCharsMain(1, -1, gLinkSetupCursorLayer.chars);
    paletteSize = Palette_GetSize(gLinkSetupCursorLayer.paletteFile, gLinkSetupCursorLayer.palette);
    Palette_LoadMain(0x40, (u16)(paletteSize / 2), gLinkSetupCursorLayer.palette->data);

    copy.bg = 1;
    copy.firstTile = gLinkSetupCursorLayer.tile;
    copy.palette = 4;
    if (place < TEAM_PLACES) {
        y = 5;
    } else {
        place -= 3;
        y = 11;
    }
    place = place * 6 + 1;
    copy.x = place;
    copy.y = y;
    copy.srcX = 0;
    copy.srcY = 0;
    copy.width = 6;
    copy.height = 8;
    copy.src = layer->screen->data;
    copy.srcWidth = layer->screen->w / 8;
    copy.srcHeight = layer->screen->h / 8;
    Background_CopyScreenMain(&copy);
    Background_SetScrollMain(1, 0, 0);
}

/* 0x0224F038 */
void LinkBattleSetup_EraseCursor(void) {
    Background_FillMain(1, 0, 5, 0x20, 0xE, 0);
    Video_FreeTilesMain(1, gLinkSetupCursorLayer.tile);
}

/* 0x0224F07C shows the Digimon under the cursor on the sub screen, in steps over several frames: 1 waits, 2 opens the panel or gives it
   the other Digimon, 3 waits four frames and then loads the picture of the Digimon */
void LinkBattleSetup_UpdateStatusPanel(LinkBattleSetup *work) {
    DigimonData *digimon;
    StatusPanelSetup setup;
    s32 species;
    s16 *offset;

    switch (work->panelStep) {
    case 1:
        work->panelStep = 2;
        return;
    case 2:
        digimon = Digimon_Find(work->party[work->cursor]);
        if (digimon == NULL) {
            LinkBattleSetup_CloseStatusPanel(work);
            work->panelStep = 0;
            return;
        }
        work->shownSpecies = digimon->species;
        if (work->isPanelOpen == 0) {
            setup.window = work->statusWindow;
            setup.digimon = digimon;
            setup.x = 1;
            setup.y = 5;
            setup.nameX = 1;
            setup.nameY = 1;
            setup.labelPalette = 0;
            setup.hpLabelPalette = 1;
            setup.iconPalette = 2;
            setup.gaugePalette = 3;
            setup.textColors[0] = 0;
            setup.textColors[1] = 0;
            setup.textColors[2] = 0;
            setup.textColors[3] = 0;
            setup.textColors[4] = 0;
            setup.priority = 1;
            setup.bg = 0;
            setup.tile = 100;
            setup.font = FONT_00;
            setup.flags = 3;
            setup.showBonuses = 1;
            StatusPanel_Open(0, &setup);
            work->isPanelOpen = 1;
        } else {
            StatusPanel_SetDigimon(0, digimon);
            BattleSprite_Delete(0, BATTLE_SPRITE_SUB);
        }
        work->panelStep++;
        work->panelWait = 4;
        return;
    case 3:
        if (work->panelWait > 0) {
            work->panelWait--;
            return;
        }
        species = Species_GetBattleSprite(work->shownSpecies);
        offset = BattlePicture_GetOffset(species);
        BattleSprite_Create(species, (s16)(offset[1] + 0xC0), (s16)(offset[2] + offset[2] / 2 + 0xB8), 0, 0, 0, 0, 0, BATTLE_SPRITE_SUB);
        BattleSprite_ClearFlags(0, SPRITE_HIDDEN, BATTLE_SPRITE_SUB);
        BattleSprite_SetPriority(0, 3, BATTLE_SPRITE_SUB);
        work->panelStep = 0;
    }
}

/* 0x0224F264 */
void LinkBattleSetup_CloseStatusPanel(LinkBattleSetup *work) {
    StatusPanel_DeleteSprites(0);
    StatusPanel_Close(0);
    Background_FillSub(0, 1, 8, 0xF, 0x10, 0);
    BattleSprite_Delete(0, BATTLE_SPRITE_SUB);
    work->isPanelOpen = 0;
    work->shownSpecies = -1;
}

/* 0x0224F2C4 the panel of the Digimon that is picked up grows brighter and darker; its palette follows from its number among the panels */
void LinkBattleSetup_BlinkPicked(LinkBattleSetup *work) {
    u8 place = work->pickedPlace;
    s32 i;
    u8 panel;
    u16 firstColor;

    if (place == NOT_PICKED) {
        return;
    }
    panel = 0;
    for (i = 0; i < place; i++) {
        if (work->party[i] != 0) {
            panel++;
        }
    }
    firstColor = (panel + 5) * 16 + COLORS_OBJ;
    if (work->isPicked == 0) {
        work->pickedPlace = NOT_PICKED;
        Palette_SetBrightnessMain((s16)firstColor, 16, 0);
    } else {
        Palette_SetBrightnessMain((s16)firstColor, 16, 14 - (work->fade & ~FADE_DOWN) / 2);
    }
    Palette_MarkChangedMain();
    if (work->fade & FADE_DOWN) {
        work->fade -= 2;
        if ((work->fade & ~FADE_DOWN) == 0) {
            work->fade &= ~FADE_DOWN;
        }
    } else {
        work->fade += 2;
        if (work->fade >= 0x20) {
            work->fade = FADE_DOWN | 0x1C;
        }
    }
}

/* 0x0224F3C4 waits for the team of the partner, then shows for three seconds that it is done */
void LinkBattleSetup_WaitFormation(LinkBattleSetup *work) {
    switch (work->substate) {
    case 0:
        if (work->received != SETUP_TEAM) {
            return;
        }
        Dialog_SetSystemText(SYSTEM_TEXT_DIGIMON_SENT, -1, DIALOG_NO_QUESTION);
        work->timer = 180;
        work->substate++;
        break;
    case 1:
        if (--work->timer > 0) {
            return;
        }
        Dialog_Close();
        work->state = SETUP_CLOSE_FORMATION;
        work->substate = 0;
        break;
    }
}

/* 0x0224F444 shows the text about the error until A; LinkBattleSetup_Task starts it at step 2, without the text */
void LinkBattleSetup_ShowFormationError(LinkBattleSetup *work) {
    switch (work->substate) {
    case 0:
        Dialog_OpenSystemText(SYSTEM_TEXT_LINK_ERROR, 0, -1, 0xE, 0xF, DIALOG_NO_QUESTION | DIALOG_MAIN);
        work->substate++;
        break;
    case 1:
        if (Keys_Pressed() & KEY_A) {
            Dialog_Close();
            work->substate++;
        }
        break;
    case 2:
        work->state = SETUP_CLOSE_FORMATION;
        work->substate = 0;
        break;
    }
}

/* 0x0224F4EC the screens become dark, everything is given back; on to the handicaps, or to the end after an error */
void LinkBattleSetup_CloseFormationScreen(LinkBattleSetup *work) {
    s32 k;
    LayerSlot *subSlot;
    s32 i;
    Layer *subLayer;
    LayerSlot *slot;
    s32 j;
    Layer *layer;

    switch (work->substate) {
    case 0:
        work->timer = 30;
        Palette_FadeOutMain(COLORS_BG, PALETTE_COLORS, COLOR_BLACK, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ, PALETTE_COLORS, COLOR_BLACK, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, COLOR_BLACK, 0, 4);
        Palette_FadeOutSub(COLORS_BG, PALETTE_COLORS, COLOR_BLACK, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ, PALETTE_COLORS, COLOR_BLACK, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, COLOR_BLACK, 0, 4);
        work->substate++;
        return;
    case 1:
        work->timer--;
        if (work->timer > 0) {
            return;
        }
        if (Palette_IsAnyFadingMain() != 0) {
            return;
        }
        if (Palette_IsAnyFadingSub() != 0) {
            return;
        }
        Palette_LockMain();
        Palette_LockSub();
        for (k = 0; k < 6; k++) {
            BattlePanel_Delete((s8)k);
        }
        BattlePanel_FreeTexts();
        StatusPanel_DeleteSprites(0);
        StatusPanel_Close(0);
        PanelGraphic_ReleaseSub();
        MenuPanels_Stop();
        Window_Close(work->statusWindow);
        BattleSprite_DeleteAll(BATTLE_SPRITE_SUB);
        BattleSprite_End();
        BattleLayer_Release(&gLinkSetupCursorLayer);
        for (i = LAYER_SLOTS - 1, subSlot = &gLinkSetupSubLayers[LAYER_SLOTS - 1]; i >= 0; subSlot--, i--) {
            if (subSlot->active == 1) {
                subLayer = &subSlot->layer;
                Video_FreeTilesSub(subSlot->bg, subLayer->tile);
                BattleLayer_Release(subLayer);
                Background_FillSub(subSlot->bg, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
                subSlot->active = 0;
            }
        }
        for (j = LAYER_SLOTS - 1, slot = &gLinkSetupMainLayers[LAYER_SLOTS - 1]; j >= 0; slot--, j--) {
            if (slot->active == 1) {
                layer = &slot->layer;
                Video_FreeTilesMain(slot->bg, layer->tile);
                BattleLayer_Release(layer);
                Background_FillMain(slot->bg, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
                slot->active = 0;
            }
        }
        QueuedSprite_Delete(SETUP_SPRITE_TITLE);
        QueuedSprite_Delete(SETUP_SPRITE_RESERVE_FRAME);
        QueuedSprite_Delete(SETUP_SPRITE_CONFIRM);
        QueuedSprite_Delete(SETUP_SPRITE_PICK);
        PaletteEffect_EndMain(work->mainCycle);
        PaletteEffect_EndSub(work->subCycle);
        Background_FillSub(0, 0, 0, 0x20, 0x20, 0);
        if (work->isBroken == LINK_BROKEN) {
            work->result = SETUP_FAILED;
            work->state = SETUP_FINISH;
            return;
        }
        work->state = SETUP_OPEN_HANDICAP;
        return;
    }
}

/* 0x0224F7BC opens the screens for the handicap, still dark: pictures, four buttons, the title and the text of the first handicap */
void LinkBattleSetup_OpenHandicapScreen(LinkBattleSetup *work)
{
    u32 i;
    u8 count;
    u32 colorCount;
    u32 firstColor;
    LayerInit *init;
    LayerSlot *slot;
    Layer *layer;
    LayerSlot *subSlot;
    u32 subFirstColor;
    u8 subCount;
    u32 j;
    LayerInit *subInit;
    u32 subColorCount;
    Layer *subLayer;
    ScreenCopy copy;
    BattleText text;

    Background_SetScrollSub(0, 0, 0);
    Background_SetScrollSub(1, 0, 0);
    Background_SetScrollSub(2, 0, 0);
    Background_SetScrollSub(3, 0, 0);
    Background_SetScrollMain(0, 0, 0);
    Background_SetScrollMain(1, 0, 0);
    Background_SetScrollMain(2, 0, 0);
    Background_SetScrollMain(3, 0, 0);
    Background_SetPrioritiesMain(0, 1, 2, 3);
    Background_SetPrioritiesSub(0, 2, 1, 3);

    firstColor = 0;
    count = 0;
    slot = gLinkSetupMainLayers;
    for (i = 0; i < 2; i++) {
        if (slot->active == 0) {
            init = &gLinkSetupHandicapMainLayers[count];
            layer = &slot->layer;
            slot->bg = init->bg;
            BattleLayer_Load(init->graphic, layer);
            layer->tile = Video_LoadCharsMain(slot->bg, -1, layer->chars);
            colorCount = Palette_GetSize(layer->paletteFile, layer->palette) >> 1;
            Palette_LoadMain((u16)firstColor, (u16)colorCount, layer->palette->data);
            copy.bg = slot->bg;
            copy.firstTile = layer->tile;
            copy.palette = firstColor / 16;
            copy.x = init->x;
            copy.y = init->y;
            copy.srcX = 0;
            copy.srcY = 0;
            copy.width = layer->screen->w / 8;
            copy.height = layer->screen->h / 8;
            copy.src = layer->screen->data;
            copy.srcWidth = layer->screen->w / 8;
            copy.srcHeight = layer->screen->h / 8;
            Background_CopyScreenMain(&copy);
            Background_SetScrollMain(slot->bg, 0, 0);
            slot->active = 1;
            count++;
            firstColor += colorCount;
        }
        slot++;
    }
    work->mainCycle = PaletteCycle_StartMain(1, 0xc, 6, 1, PALETTE_ENDLESS);

    subFirstColor = 0;
    subCount = 0;
    subSlot = gLinkSetupSubLayers;
    for (j = 0; j < 2; j++) {
        if (subSlot->active == 0) {
            subInit = &gLinkSetupHandicapSubLayers[subCount];
            subLayer = &subSlot->layer;
            subSlot->bg = subInit->bg;
            BattleLayer_Load(subInit->graphic, subLayer);
            subLayer->tile = Video_LoadCharsSub(subSlot->bg, -1, subLayer->chars);
            subColorCount = Palette_GetSize(subLayer->paletteFile, subLayer->palette) >> 1;
            Palette_LoadSub((u16)subFirstColor, (u16)subColorCount, subLayer->palette->data);
            copy.bg = subSlot->bg;
            copy.firstTile = subLayer->tile;
            copy.palette = subFirstColor / 16;
            copy.x = subInit->x;
            copy.y = subInit->y;
            copy.srcX = 0;
            copy.srcY = 0;
            copy.width = subLayer->screen->w / 8;
            copy.height = subLayer->screen->h / 8;
            copy.src = subLayer->screen->data;
            copy.srcWidth = subLayer->screen->w / 8;
            copy.srcHeight = subLayer->screen->h / 8;
            Background_CopyScreenSub(&copy);
            Background_SetScrollSub(subSlot->bg, 0, 0);
            subSlot->active = 1;
            subCount++;
            subFirstColor += subColorCount;
        }
        subSlot++;
    }
    work->subCycle = PaletteCycle_StartSub(1, 0xc, 6, 1, PALETTE_ENDLESS);

    QueuedSprite_Create(SETUP_IMAGE_HANDICAP, 0, 8, 15, 0, SETUP_SPRITE_TITLE);
    QueuedSprite_Show(SETUP_SPRITE_TITLE);
    work->cursor = 0;
    QueuedSprite_Create(SETUP_IMAGE_HANDICAP_BUTTON, 64, 16, 3, 0, SETUP_SPRITE_HANDICAPS);
    QueuedSprite_Show(SETUP_SPRITE_HANDICAPS);
    QueuedSprite_SetAnim(SETUP_SPRITE_HANDICAPS, 1);
    QueuedSprite_SetPriority(SETUP_SPRITE_HANDICAPS, 1);
    QueuedSprite_Create(SETUP_IMAGE_HANDICAP_BUTTON, 64, 48, 3, 0, SETUP_SPRITE_HANDICAPS + 1);
    QueuedSprite_Show(SETUP_SPRITE_HANDICAPS + 1);
    QueuedSprite_SetAnim(SETUP_SPRITE_HANDICAPS + 1, 2);
    QueuedSprite_SetPriority(SETUP_SPRITE_HANDICAPS + 1, 1);
    QueuedSprite_Create(SETUP_IMAGE_HANDICAP_BUTTON, 64, 80, 3, 0, SETUP_SPRITE_HANDICAPS + 2);
    QueuedSprite_Show(SETUP_SPRITE_HANDICAPS + 2);
    QueuedSprite_SetAnim(SETUP_SPRITE_HANDICAPS + 2, 4);
    QueuedSprite_SetPriority(SETUP_SPRITE_HANDICAPS + 2, 1);
    QueuedSprite_Create(SETUP_IMAGE_HANDICAP_BUTTON, 64, 112, 3, 0, SETUP_SPRITE_HANDICAPS + 3);
    QueuedSprite_Show(SETUP_SPRITE_HANDICAPS + 3);
    QueuedSprite_SetAnim(SETUP_SPRITE_HANDICAPS + 3, 6);
    QueuedSprite_SetPriority(SETUP_SPRITE_HANDICAPS + 3, 1);
    QueuedSprite_Create(SETUP_IMAGE_CONFIRM, 16, 168, 13, 0, SETUP_SPRITE_CONFIRM);
    QueuedSprite_Show(SETUP_SPRITE_CONFIRM);
    QueuedSprite_SetPriority(SETUP_SPRITE_CONFIRM, 1);
    TextFile_OpenAndLoad(0);

    LinkBattleSetup_CopyTextTemplate(&gLinkSetupHandicapTitle, &text);
    Text_Init(&text);
    Text_Draw(&text, TextFile_GetText(TEXT_SELECT_HANDICAP), 0, TEXT_NO_LIMIT);
    Text_ShowOnBackground(gLinkSetupHandicapTitle.x, gLinkSetupHandicapTitle.y, &text);
    Text_Free(&text);

    LinkBattleSetup_CopyTextTemplate(&gLinkSetupFirstHandicapText, &text);
    Text_Init(&text);
    Text_Draw(&text, TextFile_GetText(TEXT_HANDICAPS), 0, TEXT_NO_LIMIT);
    Text_ShowOnBackground(gLinkSetupFirstHandicapText.x, gLinkSetupFirstHandicapText.y, &text);
    Text_Free(&text);

    work->state = SETUP_FADE_IN_HANDICAP;
    work->substate = 0;
}

/* 0x0224FD80 both screens become bright; at least 30 frames */
void LinkBattleSetup_FadeInHandicap(LinkBattleSetup *work) {
    switch (work->substate) {
    case 0:
        Palette_UnlockMain();
        Palette_UnlockSub();
        work->timer = 30;
        Palette_FadeInMain(COLORS_BG, PALETTE_COLORS, COLOR_BLACK, 0, 4);
        Palette_FadeInMain(COLORS_OBJ, PALETTE_COLORS, COLOR_BLACK, 0, 4);
        Palette_FadeInMain(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, COLOR_BLACK, 0, 4);
        Palette_FadeInSub(COLORS_BG, PALETTE_COLORS, COLOR_BLACK, 0, 4);
        Palette_FadeInSub(COLORS_OBJ, PALETTE_COLORS, COLOR_BLACK, 0, 4);
        Palette_FadeInSub(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, COLOR_BLACK, 0, 4);
        work->substate++;
        break;
    case 1:
        if (--work->timer > 0) {
            return;
        }
        if (Palette_IsAnyFadingMain()) {
            return;
        }
        if (Palette_IsAnyFadingSub()) {
            return;
        }
        work->state = SETUP_CHOOSE_HANDICAP;
        work->substate = 0;
        break;
    }
}

/* 0x0224FEC4 the player chooses one of the four handicaps; A or the button sends it, B does nothing */
void LinkBattleSetup_ChooseHandicap(LinkBattleSetup *work) {
    s32 action;
    u8 oldCursor;
    u8 touched;
    BattleText text;

    if (work->substate != 0) {
        return;
    }
    oldCursor = work->cursor;
    action = ACTION_NONE;
    if ((TouchArea_Check(gLinkSetupHandicapOkArea, 1) >> 8) != TOUCH_NONE) {
        action = ACTION_CONFIRM;
    }
    if (Keys_Pressed() & KEY_A) {
        action = ACTION_CONFIRM;
    } else if (Keys_Pressed() & KEY_B) {
        action = ACTION_CANCEL;
    } else {
        touched = TouchArea_Check(gLinkSetupHandicapAreas, 4);
        if (touched != TOUCH_NONE) {
            work->cursor = touched;
        }
        if ((Keys_Pressed() & KEY_UP) && work->cursor != 0) {
            work->cursor--;
        }
        if ((Keys_Pressed() & KEY_DOWN) && work->cursor < 3) {
            work->cursor++;
        }
    }
    if (action == ACTION_CONFIRM) {
        Sound_PlayEffect(SOUND_CONFIRM);
        Dialog_OpenSystemText(SYSTEM_TEXT_SENDING_HANDICAP, 0, -1, 0xE, 0xF, DIALOG_NO_QUESTION | DIALOG_MAIN);
        *work->ownHandicap = work->cursor;
        work->sendState = SETUP_HANDICAP;
        work->state = SETUP_WAIT_HANDICAP;
        work->substate = 0;
        return;
    }
    if (action != ACTION_CANCEL && oldCursor != work->cursor) {
        Sound_PlayEffect(SOUND_CURSOR);
        QueuedSprite_SetAnim(oldCursor + SETUP_SPRITE_HANDICAPS, oldCursor * 2);
        QueuedSprite_SetAnim(work->cursor + SETUP_SPRITE_HANDICAPS, work->cursor * 2 + 1);
        Background_FillSub(0, 9, 0xD, 0xE, 4, 0);
        LinkBattleSetup_CopyTextTemplate(&gLinkSetupHandicapText, &text);
        Text_Init(&text);
        Text_Draw(&text, TextFile_GetText(work->cursor + TEXT_HANDICAPS), 0, TEXT_NO_LIMIT);
        Text_ShowOnBackground(gLinkSetupHandicapText.x, gLinkSetupHandicapText.y, &text);
        Text_Free(&text);
    }
}

/* 0x022500A0 waits for the handicap of the partner, then shows for three seconds that it is done */
void LinkBattleSetup_WaitHandicap(LinkBattleSetup *work) {
    switch (work->substate) {
    case 0:
        if (work->received != SETUP_HANDICAP) {
            return;
        }
        Dialog_SetSystemText(SYSTEM_TEXT_HANDICAP_SENT, -1, DIALOG_NO_QUESTION);
        work->timer = 180;
        work->substate++;
        break;
    case 1:
        if (--work->timer > 0) {
            return;
        }
        Dialog_Close();
        work->state = SETUP_CLOSE_HANDICAP;
        work->substate = 0;
        break;
    }
}

/* 0x02250120 as LinkBattleSetup_ShowFormationError */
void LinkBattleSetup_ShowHandicapError(LinkBattleSetup *work) {
    switch (work->substate) {
    case 0:
        Dialog_OpenSystemText(SYSTEM_TEXT_LINK_ERROR, 0, -1, 0xE, 0xF, DIALOG_NO_QUESTION | DIALOG_MAIN);
        work->substate++;
        break;
    case 1:
        if (Keys_Pressed() & KEY_A) {
            Dialog_Close();
            work->substate++;
        }
        break;
    case 2:
        work->state = SETUP_CLOSE_HANDICAP;
        work->substate = 0;
        break;
    }
}

/* 0x022501C8 the screens become dark, everything is given back; the result is settled */
void LinkBattleSetup_CloseHandicapScreen(LinkBattleSetup *work) {
    s32 i;
    LayerSlot *subSlot;
    Layer *subLayer;
    LayerSlot *slot;
    s32 j;
    Layer *layer;

    switch (work->substate) {
    case 0:
        work->timer = 30;
        Palette_FadeOutMain(COLORS_BG, PALETTE_COLORS, COLOR_BLACK, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ, PALETTE_COLORS, COLOR_BLACK, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, COLOR_BLACK, 0, 4);
        Palette_FadeOutSub(COLORS_BG, PALETTE_COLORS, COLOR_BLACK, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ, PALETTE_COLORS, COLOR_BLACK, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ_EXT, EXT_PALETTE_COLORS, COLOR_BLACK, 0, 4);
        work->substate++;
        return;
    case 1:
        work->timer--;
        if (work->timer > 0) {
            return;
        }
        if (Palette_IsAnyFadingMain() != 0) {
            return;
        }
        if (Palette_IsAnyFadingSub() != 0) {
            return;
        }
        for (i = LAYER_SLOTS - 1, subSlot = &gLinkSetupSubLayers[LAYER_SLOTS - 1]; i >= 0; subSlot--, i--) {
            if (subSlot->active == 1) {
                subLayer = &subSlot->layer;
                Video_FreeTilesSub(subSlot->bg, subLayer->tile);
                BattleLayer_Release(subLayer);
                Background_FillSub(subSlot->bg, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
                subSlot->active = 0;
            }
        }
        for (j = LAYER_SLOTS - 1, slot = &gLinkSetupMainLayers[LAYER_SLOTS - 1]; j >= 0; slot--, j--) {
            if (slot->active == 1) {
                layer = &slot->layer;
                Video_FreeTilesMain(slot->bg, layer->tile);
                BattleLayer_Release(layer);
                Background_FillMain(slot->bg, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
                slot->active = 0;
            }
        }
        QueuedSprite_Delete(SETUP_SPRITE_CONFIRM);
        QueuedSprite_Delete(SETUP_SPRITE_HANDICAPS + 3);
        QueuedSprite_Delete(SETUP_SPRITE_HANDICAPS + 2);
        QueuedSprite_Delete(SETUP_SPRITE_HANDICAPS + 1);
        QueuedSprite_Delete(SETUP_SPRITE_HANDICAPS);
        QueuedSprite_Delete(SETUP_SPRITE_TITLE);
        PaletteEffect_EndMain(work->mainCycle);
        PaletteEffect_EndSub(work->subCycle);
        if (work->isBroken == LINK_BROKEN) {
            work->result = SETUP_FAILED;
        } else {
            work->result = SETUP_DONE;
        }
        work->state = SETUP_FINISH;
        return;
    }
}

/* 0x02250420 hands the team of the partner and both handicaps over to the battle and frees everything */
void LinkBattleSetup_Finish(LinkBattleSetup *work) {
    s32 i;
    u8 count;
    void *block;

    Font_ReleaseMain(FONT_00);
    Font_ReleaseMain(FONT_DG);
    Font_ReleaseMain(FONT_S);
    Font_ReleaseMain(FONT_S2);
    Font_ReleaseSub(FONT_00);
    Font_ReleaseSub(FONT_DG);
    Font_ReleaseSub(FONT_S);
    Font_ReleaseSub(FONT_S2);
    Font_ReleaseSub(FONT_DG);
    Font_ReleaseSub(FONT_S);
    Font_ReleaseSub(FONT_S2);
    TextFile_Close();
    PaletteEffect_EndMain(-1);
    PaletteEffect_EndSub(-1);
    if (work->result == SETUP_DONE) {
        LinkOpponent_Clear();
        LinkOpponent_SetFormation(work->partnerTeam);
        count = 0;
        for (i = 0; i < TEAM_PLACES; i++) {
            if (work->partnerTeam->formation[i] != 0) {
                LinkOpponent_SetDigimon(count, &work->partnerTeam->digimon[count]);
                LinkOpponent_AddEquip1(work->partnerTeam->formation[i], work->partnerTeam->equip0[count]);
                LinkOpponent_AddEquip2(work->partnerTeam->formation[i], work->partnerTeam->equip1[count]);
                LinkOpponent_AddEquip3(work->partnerTeam->formation[i], work->partnerTeam->equip2[count]);
                count++;
            }
        }
    }
    LinkBattle_SetHandicap(0, *work->ownHandicap);
    LinkBattle_SetHandicap(1, *work->partnerHandicap);
    LinkIcon_HideSub();
    block = work->unusedBlockA;
    if (block != 0) {
        Heap_CountFree();
    }
    NNS_FndFreeToExpHeap(gHeap, block);
    block = work->unusedBlockB;
    if (block != 0) {
        Heap_CountFree();
    }
    NNS_FndFreeToExpHeap(gHeap, block);
    block = work->ownTeam;
    if (block != 0) {
        Heap_CountFree();
    }
    NNS_FndFreeToExpHeap(gHeap, block);
    block = work->partnerTeam;
    if (block != 0) {
        Heap_CountFree();
    }
    NNS_FndFreeToExpHeap(gHeap, block);
    block = work->ownHandicap;
    if (block != 0) {
        Heap_CountFree();
    }
    NNS_FndFreeToExpHeap(gHeap, block);
    block = work->partnerHandicap;
    if (block != 0) {
        Heap_CountFree();
    }
    NNS_FndFreeToExpHeap(gHeap, block);
    gLinkSetupResult = work->result;
}

/* 0x02250634 Is this round of the movie behind the battle over? 1 also if no movie runs */
u8 Battle_IsMovieRoundDone(void) {
    if (gMovieTask != NULL) {
        return gMovieTask->roundDone;
    }
    return 1;
}
