/* Overlay 2, file 02227E20: the battle task, made from src\ov02\func_<ADDR>.c: 132 functions
 * 0x02227E20-0x022483E0. Needs -ipa file: the ROM reaches the own data through the start of its section. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_lib_d.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_d.h"
#include "shared/arm9_args.h"
#include "shared/overlays.h"
#include "shared/ov01.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/globals_c.h"
#include "shared/globals_d.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/ov02.h"
#include "shared/ov02_d.h"

typedef struct XY {
    s16 x;
    s16 y;
} XY;
/* Text position and its settings, copied into a TextObj by 0222CB8C */
typedef struct TextTemplate {
    s16 x;       /* 0x00 */
    s16 y;       /* 0x02 */
    u32 unk4;    /* 0x04 */
    u16 unk8;    /* 0x08 */
    u8 unkA[4];
    u16 unkE;    /* 0x0E */
    u16 unk10;   /* 0x10 */
    u8 unk12[4];
    s16 unk16;   /* 0x16 */
    s16 unk18;   /* 0x18 */
    u8 unk1A[6];
    u32 unk20;   /* 0x20 */
    u32 unk24;   /* 0x24 */
    s32 unk28;   /* 0x28: read by nothing */
} TextTemplate;
/* Object that 02058E64 returns */
typedef struct Sprite {
    u32 flags;   /* 0x00: bit 1 visible? */
    u8 unk4[0xC];
    u16 unk10;   /* 0x10 */
    u8 unk12[2];
    Split32 x;   /* 0x14 */
    Split32 y;   /* 0x18 */
} Sprite;
/* Picture of an enemy that 021FD930 returns, 0x64 bytes (name GUESS) */
typedef struct EnemyPic {
    Split32 x;   /* 0x00 */
    Split32 y;   /* 0x04 */
    u8 unk8[0x30];
    u16 unk38;   /* 0x38: number of its palette */
} EnemyPic;
/* Figure on the map or the result screen that 02062370 returns (name GUESS, only the fields used here) */
typedef struct FieldSprite {
    u8 unk0[0x7A];
    s16 unk7A;   /* 0x7A: number of the animation that 02062B9C started */
    u8 unk7C[8];
    s16 unk84;   /* 0x84 */
} FieldSprite;
typedef struct FxPair {
    Split32 x;
    Split32 y;
} FxPair;
/* Card of the turn order on screen, 0x220 bytes. Card 0 stands alone at 02256B68, the next five at 02256D88 */
typedef struct TurnCard {
    union {
        u8 flags;      /* 0x000: bit 0 in use, bit 1 moving, bit 2/bit 3 mode */
        struct {       /* 0222E15C writes it as single bits: the ROM hands the stored byte on (and r0, r1, #0xff) */
            u8 b0 : 1;
            u8 b1 : 1;
            u8 b2 : 1;
            u8 b3 : 1;
        } bits;
    };
    s8 byte1;          /* 0x001: slot of 02059750 */
    u8 unk2[2];
    u8 state;          /* 0x004 */
    u8 byte5;          /* 0x005: sprite ids */
    u8 byte6;          /* 0x006 */
    u8 byte7;          /* 0x007 */
    s32 unk8;          /* 0x008 */
    TextObj obj0C[3];  /* 0x00C */
    ObjA4 obj84;       /* 0x084 */
    ObjA4 obj128;      /* 0x128 */
    u16 unk1CC;        /* 0x1CC: frames left */
    u16 unk1CE;        /* 0x1CE: delay */
    FxPair pt[9];      /* 0x1D0 */
    s32 unk218;        /* 0x218: step x */
    s32 unk21C;        /* 0x21C: step y */
} TurnCard;
/* MoveTargeting of shared/ov02.h with the byte at 0x12 as a bit field: the ROM of 02229C90 loads it as one (reported) */
typedef struct MoveRecord {
    u16 unk0;
    s16 mpCost;             /* 0x02 */
    u8 unk4;                /* 0x04: below 8 = icon */
    u8 unk5;
    u8 unk6;                /* 0x06: 1 to 4 = unk8 is shown */
    u8 unk7;
    s16 unk8;               /* 0x08 */
    u8 unkA[6];
    union {
        struct {
            u32 unk0 : 31;
            u32 fixed : 1;
        } b;
        struct {
            u16 scope : 16; /* 0x10: 02231F9C loads the word and takes the lower half */
            u8 count : 8;   /* 0x12 */
            u8 range;       /* 0x13 */
        } w;
    } t;                    /* 0x10 */
} MoveRecord;
/* Parameter block of 0204A3D0 / 0204A3A4 */
typedef struct BgLayerParam {
    u8 layer;    /* 0x00 */
    u8 unk1;
    u16 pal;     /* 0x02 */
    u16 unk4;    /* 0x04 */
    s16 x0;      /* 0x06 */
    s16 y0;      /* 0x08 */
    s16 unkA;    /* 0x0A */
    s16 unkC;    /* 0x0C */
    s16 x1;      /* 0x0E */
    s16 y1;      /* 0x10 */
    u8 unk12[2];
    void *data;  /* 0x14 */
    u16 w;       /* 0x18: in tiles */
    u16 h;       /* 0x1A */
} BgLayerParam;
/* Parameter block of 02049F5C */
typedef struct AnimParams {
    s32 unk0;
    s32 unk4;
    void *unk8;
    s32 unkC;
    s32 unk10;
    u16 unk14;
    u16 unk16;
} AnimParams;
/* Work area of the battle task (0x118 bytes, made by 02227E30), handed to the steps */
typedef struct BattleTask {
    u8 unk0[0x1C];
    u8 unk1C;    /* 0x1C: state */
    u8 unk1D;    /* 0x1D: step inside the state */
    u8 unk1E;    /* 0x1E */
    u8 unk1F;    /* 0x1F */
    u8 turnHead; /* 0x20: last used index into battle->turns */
    u8 unk21[3];
    s16 *pc;     /* 0x24: next word of battle->script */
    s16 wait;    /* 0x28 */
    u8 unk2A;    /* 0x2A */
    u8 unk2B;    /* 0x2B */
    u8 unk2C;
    u8 unk2D;    /* 0x2D */
    u8 unk2E;    /* 0x2E */
    u8 unk2F;    /* 0x2F */
    u8 unk30[0x10];
    s32 unk40;   /* 0x40: number of the encounter (test start, state 20) */
    u8 unk44;    /* 0x44 */
    u8 unk45[3];
    s32 unk48;   /* 0x48 */
    s32 unk4C;   /* 0x4C */
} BattleTask;
/* Record of 02059750: HP and MP as they are shown */
typedef struct BattleSlotInfo {
    s16 unk0;          /* 0x00: HP before the change */
    s16 unk2;          /* 0x02: HP */
    s16 unk4;          /* 0x04: HP shown */
    s16 unk6;          /* 0x06: max HP */
    s16 unk8;          /* 0x08: MP */
    s16 unkA;          /* 0x0A: MP before the change */
    s16 unkC;          /* 0x0C: max MP */
    u8 hpFrames;       /* 0x0E */
    u8 mpFrames;       /* 0x0F */
    u8 unk10;          /* 0x10: status icon */
    u8 unk11;          /* 0x11: previous status icon */
    u8 level;          /* 0x12 */
    u8 unk13;
    s32 unk14;         /* 0x14: party uid / enemy id */
    Split32 hpPos;     /* 0x18 */
    Split32 hpStep;    /* 0x1C */
    Split32 mpPos;     /* 0x20 */
    Split32 mpStep;    /* 0x24 */
} BattleSlotInfo;
/* What the panels show of a unit */
typedef struct SlotStat {
    s32 hp;      /* 0x00 */
    s32 mp;      /* 0x04 */
    u8 status;   /* 0x08 */
} SlotStat;
/* Parameter block of 0204F510 (fade) */
typedef struct FadeConfig {
    u16 f0;
    s32 f4;
    s32 f8;
    u8 fc;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    u16 f20;
    u16 f22;
    u16 f24;
    u16 f26;
    u16 f28;
    s32 f2c;
} FadeConfig;
typedef struct PalCopy {
    u8 a[12];
    u8 b[20];
} PalCopy;
/* One line of a command menu */
typedef struct MenuLine {
    u16 txt[0x23];
} MenuLine;
/* The fields of Battle (shared/ov02.h) that the command menus use and that have no name there: unk5760[] and unk688E[]
 * (reported) */
typedef struct BattleMenus {
    u8 unk0[0x5768];
    u8 moveLines;           /* 0x5768: lines of the move menu */
    u8 itemCount;           /* 0x5769 */
    u8 itemLines;           /* 0x576A: lines of the item menu */
    u8 unk576B;
    MenuLine menu[0x39];    /* 0x576C */
    u8 unk6702[2];
    u16 *menuPtr[0x39];     /* 0x6704 */
    u16 menuId[0x39];       /* 0x67E8 */
    u8 unk685A[2];
    s32 list;               /* 0x685C: handle of 0205FB14 */
    s8 command;             /* 0x6860: line of the main menu */
    s8 line;                /* 0x6861: line of the menu below it */
    u8 targets[5];          /* 0x6862: position mask per pick */
    u8 pick;                /* 0x6867: number of the pick */
    u8 picks;               /* 0x6868 */
    u8 unk6869[0x25];
    u8 unk688E;             /* 0x688E */
    u8 unk688F;             /* 0x688F */
    u8 unk6890;             /* 0x6890: free positions */
    u8 unk6891;
    u8 row;                 /* 0x6892: line of the menu on screen */
    u8 scroll;              /* 0x6893: first line on screen */
    u8 blinkUp;             /* 0x6894: arrows */
    u8 blinkDown;           /* 0x6895 */
} BattleMenus;
#define MENUS ((BattleMenus *)g_Battle)
/* Parameter block of 02069768 (window with the values of a Digimon) */
typedef struct StatsParam {
    u8 panel;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u8 unkA[2];
    DigimonData *mon;      /* 0x0C */
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
    u8 unk18[0xA];
    u16 unk22;
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u8 unk2C;
} StatsParam;
/* Parameter block of 0205FB14 (list that scrolls) */
typedef struct ListParam {
    u16 **lines;    /* 0x00 */
    u16 *ids;       /* 0x04 */
    u8 unk8;        /* 0x08 */
    u8 unk9;        /* 0x09 */
    u16 unkA;       /* 0x0A */
    u16 unkC;       /* 0x0C */
    s16 unkE;       /* 0x0E */
    u16 rows;       /* 0x10: lines on screen */
    u16 count;      /* 0x12 */
    void *pos;      /* 0x14 */
    u16 unk18;      /* 0x18 */
    u16 unk1A;
    u16 first;      /* 0x1C: first line on screen */
    u16 unk1E;
    void *text;     /* 0x20 */
    u8 unk24;       /* 0x24 */
    u8 unk25[8];    /* 0x25 */
    u8 unk2D[3];
} ListParam;
/* Record that 02032D88 returns for a used item (name GUESS) */
typedef struct ItemRecord {
    u8 unk0[8];
    u16 unk8;               /* 0x08: number of the animation script, halved */
} ItemRecord;
/* Object that 0204FBDC returns */
typedef struct GfxObj {
    u8 unk0[0x12];
    s16 x;             /* 0x12 */
    s16 y;             /* 0x14 */
    u8 unk16[0xA];
    u16 *unk20;        /* 0x20 */
    u8 unk24[5];
    u8 infoId;         /* 0x29 */
    s16 unk2A;         /* 0x2A */
    s16 unk2C;         /* 0x2C */
} GfxObj;
/* Record that 0204F4FC returns, 0x2c bytes */
typedef struct GfxInfo {
    u8 unk0[6];
    s16 unk6;          /* 0x06 */
    u8 unk8[2];
    s16 unkA;          /* 0x0A */
    u8 unkC[0x1C];
    u8 *data;          /* 0x28 */
} GfxInfo;
/* Side of a link battle, goes to Battle.linkChild (names GUESS) */
typedef enum { LC_HOST, LC_CHILD } LinkRole;

/* functions of this file that are not in ov02.h */
void func_ov02_02227EC0(void);
void func_ov02_02228D84(void);
void func_ov02_02228DB4(void);
void func_ov02_02228E4C(void);
void func_ov02_02228E84(void);
void func_ov02_02228EBC(void);
void func_ov02_02228EE8(void);
void func_ov02_02228EFC(void);
void func_ov02_02228F10(s8 *row);
void func_ov02_0222907C(s32 side);
void func_ov02_022291E8(s32 side, s8 *out);
void func_ov02_02229310(BattleTask *task);
void func_ov02_02229488(BattleTask *task);
void func_ov02_022295D0(BattleTask *task);
s32 func_ov02_02229A48(u8 idx); /* ROM narrow 2 of 2, both */
void func_ov02_02229C90(u8 idx);
void Battle_ComputeActionWait(s32 reset);
void func_ov02_0222AA58(BattleTurn *out);
void func_ov02_0222AC3C(BattleTask *task);
void func_ov02_0222AD28(s32 value);
void func_ov02_0222AD50(u8 a, u8 b);
void func_ov02_0222AD84(s32 a, s32 b, s32 c, s32 d);
void func_ov02_0222ADD0(s32 a, s32 b, s32 c, s32 d);
void func_ov02_0222AE1C(s32 a, s32 b);
void func_ov02_0222AE50(void);
void func_ov02_0222AE64(void);
void func_ov02_0222AE78(void);
void func_ov02_0222B0F0(void);
void func_ov02_0222B234(void);
void func_ov02_0222B454(void);
void func_ov02_0222B6C0(void);
void func_ov02_0222BA48(void);
u16 func_ov02_0222C934(s32 value, s16 x, s16 y, u8 half);
void func_ov02_0222CB8C(TextTemplate *src, TextObj *dst);
void func_ov02_0222CBD0(u8 kind, u16 arg); /* kind: ROM narrow u8 2; arg: ldrh */
void func_ov02_0222CD38(void);
void Battle_TickPairs(void);
BOOL Battle_AddPair(s16 a, u16 b); /* b: ROM narrow 5 */
void func_ov02_0222CE4C(void);
void func_ov02_0222D24C(void);
void func_ov02_0222D4D8(void);
void BattleUnit0_SetByte1(s8 value);
s32 BattleUnit_GetByte1(u8 idx);
void func_ov02_0222D58C(u8 idx, s8 val);
void func_ov02_0222D5AC(s32 keepPos);
void func_ov02_0222D690(u8 idx, s32 keepPos);
void func_ov02_0222D774(s32 a, s32 b);
void func_ov02_0222DCE0(u8 idx, s16 a, s16 b);
void func_ov02_0222E09C(void);
void func_ov02_0222E108(u8 idx);
void func_ov02_0222E15C(s32 mode, Split32 x, Split32 y, u16 a, u16 b);
void func_ov02_0222E1E0(s32 mode, u8 idx, Split32 x, Split32 y, u16 a, u16 b);
s32 func_ov02_0222E248(u8 idx);
void func_ov02_0222E26C(u8 idx, u16 x, u16 y);
void func_ov02_0222E28C(s8 idx, u8 mode); /* mode of these three: ROM narrow u8 2 each */
void func_ov02_0222E4C0(s8 idx, u8 keepStatus, s32 delta);
void func_ov02_0222E6D0(s8 idx, u8 keepStatus, s32 delta);
void func_ov02_0222E8C8(void);
void func_ov02_0222EA80(void);
void func_ov02_0222EAEC(void);
void func_ov02_0222EC78(BattlePanel *panel);
void func_ov02_0222ED10(void *obj, u16 a, u16 b);
void func_ov02_0222EE58(void);
void func_ov02_0222F240(void);
void func_ov02_0222F2E4(BattleTask *task);
void func_ov02_0222F3EC(BattleTask *task);
void func_ov02_0222F540(BattleTask *task);
void func_ov02_0222FBAC(BattleTask *task);
void Battle_SeedRandTable(BattleTask *task);
void func_ov02_02231AF4(Split32 p, Split32 q, s32 sel, s16 y);
void func_ov02_02231DD0(Split32 p, Split32 q, s32 sel, s16 y, s16 step);
void func_ov02_02231F9C(BattleTask *t);
void func_ov02_02239878(u16 id); /* these four and 0223A320: ROM ldrh, also from an s16 field */
void func_ov02_0223995C(u16 id);
void func_ov02_02239C28(u16 id, u8 column);
void func_ov02_02239D0C(u16 value);
void func_ov02_02239F3C(void);
void func_ov02_02239F80(u16 value);
void func_ov02_0223A320(u16 value);
void func_ov02_0223A594(void);
void func_ov02_0223A62C(s8 unit);
void func_ov02_0223A738(void);
void func_ov02_0223A768(u32 maskA, u32 maskB);
void func_ov02_0223A988(void);
void func_ov02_0223A9D8(u32 mask, s32 turn);
BOOL func_ov02_0223AC8C(void);
void func_ov02_0223ADE8(s32 mode);
void func_ov02_0223B048(void);
void func_ov02_0223B0C0(void);
void func_ov02_0223B220(void);
void func_ov02_0223B278(BattleObjFx *fx);
BOOL func_ov02_0223B2EC(BattleTask *obj);
void func_ov02_0223B980(void);
BOOL func_ov02_0223DDC4(BattleTask *o);
void func_ov02_022410B4(void);
void func_ov02_022410F8(void);
void func_ov02_022411F4(void);
void func_ov02_022414A0(void);
void func_ov02_02241604(void);
void func_ov02_02241674(void);
void func_ov02_02241738(void);
void func_ov02_022417B8(void);
void func_ov02_02241828(void);
BOOL func_ov02_02241980(s32 mode);
BOOL func_ov02_02241BD4(void);
void func_ov02_02241C44(BattleTask *w);
void func_ov02_02243538(BattleTask *work);
void func_ov02_02243C78(BattleTask *task);
void func_ov02_02243FB8(BattleTask *task);
void func_ov02_022444F4(BattleTask *o);
void func_ov02_022465E8(s32 unitIdx);
void func_ov02_02246D8C(void);
void func_ov02_02247174(void);
void func_ov02_02247338(BattleTask *w);
void func_ov02_02248278(BattleTask *work);

/* The flag tests of the battle: bit 6 = link battle */
static inline BOOL IsLinkBattle(void) {
    return (sub_0205487c() & 0x40) ? TRUE : FALSE;
}
static inline BOOL IsLocalBattle(void) {
    return (sub_0205487c() & 0x40) ? FALSE : TRUE;
}
/* The same for any of the flags: bit 3 = 022485D4 */
static inline BOOL BFlag(u8 m) {
    return (sub_0205487c() & m) != 0;
}
static inline BOOL BNot(u8 m) {
    return (sub_0205487c() & m) == 0;
}
static inline BattleUnit *GetUnit(s32 i) {
    return &g_Battle->units[i];
}
static inline UnitCore *GetCore(BattleUnit *x) {
    return &x->core;
}
static inline BOOL IsSpecies(const BattleUnit *f, s32 species) {
    return f->core.species == species;
}

/* Own data. The compiler sorts all objects of the file by size; the sort is not stable, so the order of the definitions here,
   together with the tables inside the functions, gives the order in the ROM. */
u8 data_02256AC1;                   /* 1 = the panels take over the shown HP and MP */
Battle data_02257828;
TurnCard data_02256B68;
SlotStat data_02256AD8[12];
u8 data_02256AC0;                   /* last column that was picked */
TurnCard data_02256D88[5];
s32 data_02256AC4;                  /* last answer of the link battle, written by 02227E20 */
u8 data_0225ECFC[5];
XY data_02256AC8[4];
Quad16 data_022546C0[5] = {
    { 8, 136, 55, 184 }, { 56, 136, 103, 184 }, { 104, 136, 151, 184 }, { 152, 136, 199, 184 },
    { 200, 136, 247, 184 },
};
XY data_022545DC[5] = {
    { 0, 128 }, { 0, 96 }, { 0, 64 }, { 0, 32 }, { 0, 0 },
};
s16 data_02254462[5] = {
    0, 16, 108, 200, 216,
};
FadeConfig data_022549D0[2] = {
    { 2, 6, 2, 0, 0, 0, 10, 4, 0, 0, 0, 0, 0, 0 },
    { 2, 16, 2, 0, 10, 0, 10, 4, 0, 0, 0, 0, 0, 0 },
};
XY data_022546E8[10] = {
    { 8, 240 }, { 56, 240 }, { 104, 240 }, { 152, 240 }, { 200, 240 }, { 8, 0 }, { 56, 0 }, { 104, 0 },
    { 152, 0 }, { 200, 0 },
};
s16 data_022544E0[6] = {
    224, 176, 128, 96, 64, 32,
};
s32 data_02254B0C[76] = {
    25, 25, 25, 27, 27, 27, 29, 29, 29, 31, 31, 31, 35, 35, 35, 37, 37, 37, 39,
    39, 39, 41, 41, 41, 43, 43, 43, 45, 45, 45, 47, 47, 47, 49, 49, 49, 51, 51,
    51, 53, 53, 53, 55, 55, 55, 57, 59, 59, 59, 61, 61, 61, 65, 65, 65, 67, 67,
    67, 69, 69, 69, 71, 71, 71, 73, 75, 77, 77, 77, 79, 79, 79, 81, 83, 85, 87,
};
Rect16 data_02254650[4] = {
    { 0, 0, 10, 4 }, { 0, 4, 10, 4 }, { 10, 0, 10, 4 }, { 10, 4, 10, 4 },
};
u16 data_0225454C[8] = {
    166, 167, 161, 168, 163, 165, 164, 162,
};
XY data_022545A0[5] = {
    { 149, 167 }, { 167, 167 }, { 183, 167 }, { 201, 167 }, { 219, 167 },
};
TextTemplate data_02254710[1] = {
    { 0, 0, 1, 3, { 0, 0, 0, 0 }, 0xFFFF, 1, { 0, 0, 0, 0 }, 9, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
};
Quad16 data_02254698[5] = {
    { 8, 80, 55, 128 }, { 56, 80, 103, 128 }, { 104, 80, 151, 128 }, { 152, 80, 199, 128 },
    { 200, 80, 247, 128 },
};
TextTemplate data_0225473C[1] = {
    { 3, 21, 128, 0, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 25, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
};
Battle *g_Battle = &data_02257828;
const u8 data_02251710[4] = { 0, 0, 0, 0 }; /* .rodata: the block that the link battle sends when only the number counts */

/* 0x02227E20 */
void func_ov02_02227E20(s32 a, s32 v)
{
    data_02256AC4 = v;
}

/* 0x02227E30: start the battle task. */
void func_ov02_02227E30(u8 arg) {
    BattleTask *task;
    sub_0202deac();
    sub_0202df54();
    task = sub_02082320(func_ov02_02227EC0, 0x118);
    task->unk44 = arg;
    task->unk1C = 0;
    task->unk1D = 0;
    data_02256AC1 = 0;
    if (!IsLinkBattle()) {
        return;
    }
    sub_020d9a9c(func_ov02_02227E20);
    data_02256AC4 = 0;
    task->unk2A = 0;
    task->unk2B = 0;
    task->unk2F = 0;
    sub_02053d9c(0);
    task->unk2D = 0;
    task->unk2E = 0;
}

/* 0x02227EC0: the task, one step per frame */
void func_ov02_02227EC0(void)
{
    BattleTask *w;
    BattleUnit *ent;
    BattleSlotInfo *p8;
    s32 i;
    s32 j;
    s32 slot;
    s32 v;
    s32 r;
    u16 k;

    w = sub_0208245c();
    if (IsLinkBattle()) {
        if (w->unk2D == 0) {
            if (sub_020d99ec()) {
                sub_020d9a2c();
                if (w->unk1C == 2 || w->unk1C == 3 || w->unk1C == 4 || w->unk1C == 6 || w->unk1C == 7
                    || w->unk1C == 10 || w->unk1C == 11 || w->unk1C == 12) {
                    w->unk2D = 2;
                    w->unk1C = 0x13;
                    w->unk1D = 0;
                } else if (w->unk1C == 9) {
                    if (w->unk1D == 8) {
                        w->unk2D = 2;
                        w->unk1C = 0x13;
                        w->unk1D = 0;
                    }
                } else if (w->unk1C == 0x11) {
                    if (w->unk1D >= 4 && w->unk1D < 0xc) {
                        w->unk2D = 2;
                        w->unk2E = (w->unk1D >= 8) ? 1 : 0;
                        w->unk1D = 0xd;
                    }
                }
            }
            if (w->unk2D == 0) {
                func_ov02_0222F2E4(w);
            }
        }
    }

    for (i = 0; i < 12; i++) {
        g_Battle->slotInit[i] = 0;
    }

    switch (w->unk1C) {
    case 0:
        if (IsLinkBattle()) {
            if (!sub_020d9a74()) {
                break;
            }
        }
        func_ov02_0222F540(w);
        break;

    case 1:
        func_ov02_0222FBAC(w);
        break;

    case 2:
        Battle_SeedRandTable(w);
        break;

    case 3: {
        u8 ailment = Battle_TickBuff(g_Battle, g_Battle->turns[w->turnHead].unit);

        if (ailment != 0xff && (ailment == 6 || ailment == 7)) {
            g_Battle->unk7110 = 1;
            g_Battle->unk7111 = 0;
        }
        w->unk1C = 4;
        break;
    }

    case 4: {
        Battle *b;
        BattleCmd *cmd;
        u8 st;

        if (g_Battle->unk7110 != 0) {
            break;
        }
        g_Battle->unk6869 = 1;
        Battle_TickAilment(g_Battle, g_Battle->turns[w->turnHead].unit);
        b = g_Battle;
        slot = b->turns[w->turnHead].unit;
        st = g_Battle->units[slot].core.ailment;
        if (st != 0xff) {
            data_02256AD8[slot].status = st;
            func_ov02_0222E28C(b->turns[w->turnHead].unit, 0);
        } else {
            data_02256AD8[slot].status = 0xff;
            func_ov02_0222E28C(b->turns[w->turnHead].unit, 0);
        }
        p8 = sub_02059750(g_Battle->turns[w->turnHead].unit);
        p8->unk10 = data_02256AD8[g_Battle->turns[w->turnHead].unit].status;
        data_02256AC1 = 1;
        r = Battle_StatusActionOverride(g_Battle, g_Battle->turns[w->turnHead].unit);
        if (r == 0) {
            if (g_Battle->turns[w->turnHead].unit < 6) {
                w->unk1C = 5;
                w->unk1D = 0;
                break;
            }
            if (IsLocalBattle()) {
                w->unk1C = 8;
                w->unk48 = 0x14;
            } else {
                w->unk1C = 7;
                w->unk1D = 0;
            }
            break;
        }
        b = g_Battle;
        cmd = &b->cmd;
        cmd->unit = b->turns[w->turnHead].unit;
        cmd->move = (u16)r;
        if (IsLocalBattle()) {
            w->unk1C = 0xb;
            break;
        }
        if (g_Battle->turns[w->turnHead].unit < 6) {
            w->unk2A = 2;
            w->unk1C = 6;
        } else {
            w->unk1C = 7;
            w->unk1D = 0;
        }
        break;
    }

    case 5:
        func_ov02_02231F9C(w);
        break;

    case 6:
        if (w->unk2B != 6) {
            break;
        }
        w->unk2A = 0;
        w->unk2B = 0;
        if (g_Battle->cmd.unk8[0] == 0) {
            w->unk1C = 0xb;
        } else {
            w->unk1C = 0xa;
            w->unk1D = 0;
        }
        break;

    case 7:
        if (w->unk1D == 0) {
            if (w->unk2B == 2) {
                w->unk2A = 7;
                w->unk1D++;
            }
            break;
        }
        if (w->unk1D == 1 && w->unk2A == 0) {
            if (!sub_020d9a90()) {
                g_Battle->cmd.unit += 6;
                if (g_Battle->cmd.unk8[0] == 0) {
                    w->unk1C = 0xb;
                } else {
                    w->unk1C = 9;
                    w->unk1D = 0;
                }
            }
        }
        break;

    case 8:
        if (w->unk48 > 0) {
            w->unk48 -= 1;
            break;
        }
        AI_ChooseAction(g_Battle, g_Battle->turns[w->turnHead].unit);
        w->unk1C = 0xb;
        break;

    case 9:
        if (func_ov02_0223B2EC(w) != 0) {
            w->unk1C = 0xb;
        }
        break;

    case 10:
        if (w->unk1D == 0) {
            if (w->unk2B == 4) {
                w->unk2A = 8;
                w->unk1D++;
            }
            break;
        }
        if (w->unk1D == 1 && w->unk2A == 0) {
            if (!sub_020d9a90()) {
                w->unk2A = 0;
                w->unk2B = 0;
                w->unk1C = 0xb;
            }
        }
        break;

    case 11: {
        s8 info[5];
        BattleUnit *u;
        u16 k;

        g_Battle->unk703C = 0;
        func_ov02_0222E09C();
        sub_02058dcc(0x1d);
        func_ov02_022291E8(0, info);
        func_ov02_02228F10(info);
        func_ov02_0222907C(0);
        if (IsLinkBattle()) {
            func_ov02_022291E8(1, info);
            func_ov02_02228F10(info);
            func_ov02_0222907C(1);
        }
        u = g_Battle->units;
        for (k = 0; k < 0xc; k++) {
            data_02256AD8[k].hp = g_Battle->units[k].core.hp;
            data_02256AD8[k].mp = g_Battle->units[k].core.mp;
            data_02256AD8[k].status = g_Battle->units[k].core.ailment;
            if (u->unk0 != -1) {
                func_ov02_0222E28C(k, 0);
                ((BattleSlotInfo *)sub_02059750(k))->unk10 = data_02256AD8[k].status;
            }
            u++;
        }
        Battle_ResolveAction(g_Battle, g_Battle->turns[w->turnHead].unit);
        g_Battle->unk485E = 3;
        w->unk1C++;
    }
        /* fall through */
    case 12:
        func_ov02_0223B980();
        w->pc = g_Battle->script;
        w->wait = 0;
        w->unk1C++;
        break;

    case 13: {
        u16 k;
        BattleUnit *u;

        if (func_ov02_0223DDC4(w) == 0) {
            break;
        }
        u = g_Battle->units;
        for (k = 0; k < 12; k++) {
            if (u->unk0 != -1) {
                data_02256AD8[k].hp = g_Battle->units[k].core.hp;
                data_02256AD8[k].mp = g_Battle->units[k].core.mp;
                if (g_Battle->units[k].core.hp > 0 && g_Battle->units[k].core.ailment == 2) {
                    g_Battle->units[k].core.ailment = 0xff;
                }
                data_02256AD8[k].status = g_Battle->units[k].core.ailment;
                func_ov02_0222E28C(k, 0);
            }
            u++;
        }
        g_Battle->cmd.unk8[0] = 0;
        if (func_ov02_02241980(0)) {
            if (IsLocalBattle()) {
                w->unk1C = 0x10;
                w->unk1D = 0;
                w->unk48 = 0x3c;
                if (g_Battle->unk703D != 1) {
                    break;
                }
                ent = g_Battle->units;
                for (k = 0; k < 6; k++) {
                    if (ent->unk4 != 0) {
                        sub_0203387c(ent->unk4, 0xf);
                    }
                    ent++;
                }
                sub_020548ac(0x22);
            } else {
                w->unk1C = 0x11;
                w->unk1D = 0;
            }
        } else {
            if (func_ov02_02241BD4()) {
                w->unk1C = 0xe;
                w->unk1D = 0;
            } else {
                w->unk1C = 0xf;
                w->unk1D = 0;
            }
            g_Battle->unk485E = 0;
        }
        break;
    }

    case 14:
        func_ov02_02241C44(w);
        break;

    case 15:
        if (g_Battle->unk7110 == 0) {
            func_ov02_02243538(w);
        }
        break;

    case 16:
        func_ov02_022444F4(w);
        break;

    case 17:
        func_ov02_02247338(w);
        break;

    case 18:
        if (w->unk44 == 1) {
            sub_02081cdc();
            sub_02081c98(7);
            sub_02049a58();
            sub_02049a88();
        } else if (IsLocalBattle()) {
            sub_02053d9c(1);
        } else {
            sub_02053d9c((w->unk2D == 0) ? 1 : 2);
            sub_020d9ac4();
        }
        sub_020823d8(sub_0208245c());
        sub_02054834(0);
        break;

    case 19:
        func_ov02_02248278(w);
        break;

    case 20:
        if (sub_02080abc() & 1) {
            s8 info[5];
            s32 *sp4;
            u16 idx;

            sub_02054304(w->unk40, 0);
            sp4 = sub_02054908();
            for (i = 0; i < 5; i++) {
                g_Battle->unk4[i] = *sp4++;
            }
            sub_0202e7a8(0);
            {
                s32 tmp[10] = {0};
                DigimonData *mon;
                s32 n;

                n = 0;
                do {
                    mon = sub_02032b4c(n);
                    idx = sub_02082090(5);
                    for (;;) {
                        if (tmp[idx] == 0) {
                            break;
                        }
                        idx++;
                        if (idx >= 5) {
                            idx = 0;
                        }
                    }
                    tmp[idx] = mon->id;
                    n++;
                    mon->skill[0] = mon->skill[1] = mon->skill[2] = mon->skill[3] = -1;
                } while (n < 4);
                sub_02032f4c(tmp);
            }
            g_Battle->counters[0].id = 0x85;
            g_Battle->counters[0].count = 0x63;
            for (i = 0; i < 12; i++) {
                if (func_ov02_02229A48((u8)i)) {
                    func_ov02_02229C90((u8)i);
                }
            }
            {
                s32 count = 0;
                s32 i;
                BattleUnit *unit = g_Battle->units;

                for (i = 0; i <= 5; i++) {
                    if (unit->unk0 != -1) {
                        g_Battle->formation[0][count] = i;
                        count++;
                    }
                    unit++;
                }
            }
            {
                s32 i;
                BattleUnit *unit = &g_Battle->units[6];
                s32 count = 0;

                for (i = 6; i <= 11; i++) {
                    if (unit->unk0 != -1) {
                        g_Battle->formation[1][count] = i;
                        count++;
                    }
                    unit++;
                }
            }
            sub_020548ac(0x10);
            sub_0204becc(sub_020548bc());
            func_ov02_022291E8(0, info);
            func_ov02_02228F10(info);
            func_ov02_0222907C(0);
            Battle_ComputeActionWait(1);
            for (i = 0; i < 200; i++) {
                func_ov02_0222AA58(&g_Battle->turns[i]);
            }
            func_ov02_02229310(w);
            func_ov02_02229488(w);
            func_ov02_022295D0(w);
            w->unk1C = 1;
            w->unk1D = 0;
        } else if (sub_02080abc() & 4) {
            sub_020823d8(sub_0208245c());
        } else {
            if (sub_02080abc() & 0x90) {
                w->unk40 += 1;
            }
            if (sub_02080abc() & 0x60) {
                w->unk40 -= 1;
            }
            if (w->unk40 < 0) {
                w->unk40 = 0x177;
            } else if (w->unk40 >= 0x178) {
                w->unk40 = 0;
            }
        }
        sub_02081b24(7);
        sub_02081b50(4, 9, "Encount No: %d", w->unk40);
        break;
    }

    func_ov02_0222B6C0();
    func_ov02_0223B048();
    if (g_Battle->unk48A1) {
        func_ov02_0222BA48();
    }
    if (g_Battle->unk7110 == 1) {
        func_ov02_02243C78(w);
    } else if (g_Battle->unk7110 == 2) {
        func_ov02_02243FB8(w);
    }
    Battle_TickPairs();
    func_ov02_0222CE4C();
    func_ov02_0222EAEC();
    sub_02058908();
    if (!IsLinkBattle()) {
        return;
    }
    if (w->unk2D != 0) {
        return;
    }
    func_ov02_0222F3EC(w);
}

/* 0x02228C70 */
void *func_ov02_02228C70(void) {
    return &data_02257828;
}

/* 0x02228C7C: next value from the 30-entry battle random table, modulo n */
s32 BattleRand(s32 n) {
    s32 r = g_Battle->randTbl[g_Battle->randIdx++] % n;
    if (g_Battle->randIdx >= 30) {
        g_Battle->randIdx = 0;
    }
    return r;
}

/* 0x02228CD0 */
void func_ov02_02228CD0(s32 id, void *res) {
    BattleLayer *l = res;
    char *const *src = sub_0205adf0(id);
    l->res[0] = sub_02081f10(&l->out[0], src[0]);
    l->res[1] = sub_02081e68(&l->out[1], src[1]);
    l->res[2] = sub_02081fb8(&l->out[2], src[2]);
}

/* 0x02228D14: release the three resources loaded by 0x02228CD0 */
void func_ov02_02228D14(void *res) {
    BattleLayer *l = res;
    void *p;
    p = l->res[0];
    if (p != NULL) {
        sub_020807cc();
    }
    sub_020c6d28(g_0218EA0C, p);
    p = l->res[1];
    if (p != NULL) {
        sub_020807cc();
    }
    sub_020c6d28(g_0218EA0C, p);
    p = l->res[2];
    if (p != NULL) {
        sub_020807cc();
    }
    sub_020c6d28(g_0218EA0C, p);
}

#define REG_POWCNT1 (reg_GX_POWCNT)
/* 0x02228D84: apply the LCD swap flag (POWCNT1 bit 15); vblank callback queued by 0x0222AD28 */
void func_ov02_02228D84(void) {
    REG_POWCNT1 = (g_Battle->unk4828 << 15) | (REG_POWCNT1 & ~0x8000);
}

#define REG_DB_BG3CNT (reg_G2S_DB_BG3CNT)
/* 0x02228DB4 (vblank callback queued by 0x0222AD50) */
void func_ov02_02228DB4(void) {
    u8 mode = g_Battle->unk482E;
    if (mode == 0) {
        sub_02000e20(0);
        REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 4;
    } else if (mode == 1) {
        sub_02000e20(3);
        REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 4 | 0x4000;
    } else if (mode == 2) {
        sub_02000e20(0);
        REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x84;
    }
}

/* 0x02228E4C: apply main-screen blend params (vblank callback) */
void func_ov02_02228E4C(void) {
    Battle *b = g_Battle;
    sub_02002860(REG_BLDCNT_ADDR, b->blend0[0], b->blend0[1], b->blend0[2], b->blend0[3]);
}

/* 0x02228E84: apply sub-screen blend params (vblank callback) */
void func_ov02_02228E84(void) {
    Battle *b = g_Battle;
    sub_02002860(REG_DB_BLDCNT_ADDR, b->blend1[0], b->blend1[1], b->blend1[2], b->blend1[3]);
}

/* 0x02228EBC: write sub-screen BLDALPHA from blend1[2..3] (vblank callback) */
void func_ov02_02228EBC(void) {
    reg_G2S_DB_BLDALPHA = g_Battle->blend1[2] | (g_Battle->blend1[3] << 8);
}

/* 0x02228EE8: clear main-screen BLDCNT (vblank callback) */
void func_ov02_02228EE8(void) {
    reg_G2_BLDCNT = 0;
}

/* 0x02228EFC: clear sub-screen BLDCNT (vblank callback) */
void func_ov02_02228EFC(void) {
    reg_G2S_DB_BLDCNT = 0;
}

/* 0x02228F10: work out the formation icons from each column's neighbours (row[i] = fighter index or -1). */
void func_ov02_02228F10(s8 *row) {
    long i;
    for (i = 0; i < 5; i++) {
        g_Battle->icons[i][0].id = g_Battle->icons[i][1].id = 0;
        g_Battle->icons[i][0].unk1 = g_Battle->icons[i][1].unk1 = 0;
        if (row[i] != -1) {
            if (i > 0 && row[i - 1] != -1) {
                UnitCore *c = &g_Battle->units[row[i - 1]].core;
                if (c->hp > 0) {
                    u8 *base = sub_02032ba4(c->species);
                    g_Battle->icons[i][0].id = sub_02054df8(base[0x2C]);
                    g_Battle->icons[i][0].unk1 = sub_02054e08(base[0x2C], 0);
                }
            }
            if (i < 4 && row[i + 1] != -1) {
                UnitCore *c = &g_Battle->units[row[i + 1]].core;
                if (c->hp > 0) {
                    u8 *base = sub_02032ba4(c->species);
                    g_Battle->icons[i][1].id = sub_02054df8(base[0x2C]);
                    g_Battle->icons[i][1].unk1 = sub_02054e08(base[0x2C], 0);
                }
            }
        }
    }
}

/* 0x0222907C: reset the formation stat modifiers of one side, then apply the icons of each column */
void func_ov02_0222907C(s32 side) {
    s32 i;
    s32 j;
    s8 first = (side == 0) ? 0 : 6;
    for (i = 0; i < 6; i++) {
        if (g_Battle->units[first + i].unk0 != -1) {
            UnitCore *c = &g_Battle->units[first + i].core;
            for (j = 0; j <= 3; j++) {
                c->stats[j][2] = 0;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        s8 idx = g_Battle->formation[side][i];
        if (idx != -1) {
            BattleUnit *f = &g_Battle->units[idx];
            UnitCore *c = &f->core;
            for (j = 0; j < 5; j++) {
                if (f->unk1 & (0x10 >> j)) {
                    u8 s = g_Battle->icons[j][0].id;
                    if (s != 0) {
                        c->stats[s - 1][2] += g_Battle->icons[j][0].unk1;
                    }
                    s = g_Battle->icons[j][1].id;
                    if (s != 0) {
                        c->stats[s - 1][2] += g_Battle->icons[j][1].unk1;
                    }
                    break;
                }
            }
        }
    }
}

/* 0x022291E8: for one side, map each of the 5 columns to the living fighter standing there (-1 = none) */
void func_ov02_022291E8(s32 side, s8 *out) {
    s32 i;
    s32 j;
    for (i = 0; i < 5; i++) {
        out[i] = -1;
    }
    for (i = 0; i < 3; i++) {
        s8 idx = g_Battle->formation[side][i];
        if (idx != -1) {
            BattleUnit *f = &g_Battle->units[idx];
            if (f->core.hp > 0) {
                for (j = 0; j < 5; j++) {
                    if (f->unk1 & (0x10 >> j)) {
                        out[j] = idx;
                        break;
                    }
                }
            }
        }
    }
}

/* 0x0222928C: tail-call thunk to ARM9 0x02058908 (arguments pass through) */
void func_ov02_0222928C(void) {
    sub_02058908();
}

/* 0x02229298: tail-call thunk to ARM9 0x02058B74 (arguments pass through) */
void func_ov02_02229298(void) {
    sub_02058b74();
}

/* 0x022292A4: tail-call thunk to ARM9 0x020592D4 (arguments pass through) */
void func_ov02_022292A4(void) {
    sub_020592d4();
}

/* 0x022292B0: tail-call thunk to ARM9 0x0205967C (arguments pass through) */
void func_ov02_022292B0(void) {
    sub_0205967c();
}

/* 0x022292BC: tail-call thunk to ARM9 0x02059724 (arguments pass through) */
void func_ov02_022292BC(void) {
    sub_02059724();
}

/* 0x022292C8: tail-call thunk to ARM9 0x02059914 (arguments pass through) */
void func_ov02_022292C8(s8 i) {
    sub_02059914(i);
}

/* 0x022292D4: tail-call thunk to ARM9 0x02059940 (arguments pass through) */
void func_ov02_022292D4(s8 i, s16 x, s16 y) {
    sub_02059940(i, x, y);
}

/* 0x022292E0: tail-call thunk to ARM9 0x02059E38 (arguments pass through) */
void func_ov02_022292E0(s8 i) {
    sub_02059e38(i);
}

/* 0x022292EC: tail-call thunk to ARM9 0x02059E9C (arguments pass through) */
void func_ov02_022292EC(s8 i, s16 x, s16 y) {
    sub_02059e9c(i, x, y);
}

/* 0x022292F8: tail-call thunk to ARM9 0x0205A1D4 (arguments pass through) */
void func_ov02_022292F8(s8 i, u16 v) {
    sub_0205a1d4(i, v);
}

/* 0x02229304: tail-call thunk to ARM9 0x0205A238 (arguments pass through) */
void func_ov02_02229304(s8 i, s32 id, s16 a, s16 b) {
    sub_0205a238(i, id, a, b);
}

/* 0x02229310: battle screen setup */
void func_ov02_02229310(BattleTask *task) {
    func_ov02_02250690();
    sub_021fc2a8();
    sub_021fc63c(0, -1);
    sub_021fc63c(-1, 0x280);
    func_ov02_0225072C(sub_0205489c(), 0x87, 0x3C);
    func_ov01_021FA900();
    func_ov01_021FFBB4();
    func_ov01_021FEFCC();
    sub_0205faf0();
    sub_02081cdc();
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & 0x43) | 0x4618;
    sub_0204edbc(2, 1, 10);
    sub_0204edbc(1, 2, 0x10);
    sub_0204edbc(4, 3, 0x10);
    sub_0204edbc(5, 4, 0x10);
    sub_0204ef08(2, 5, 0xC);
    sub_0204ef08(1, 6, 0xE);
    sub_0204ef08(4, 7, 0xE);
    sub_0204ef08(5, 8, 0xE);
    sub_0204ef08(1, 9, 0x10);
    sub_0204ef08(4, 10, 0x10);
    sub_0204ef08(5, 11, 0x10);
    g_Battle->unk4860 = data_ov02_0218A870.unk10 * 8 - 0x100;
    g_Battle->unk4862 = data_ov02_0218A870.unk14 * 8 - 0xC0;
    g_Battle->unk485E = 3;
    g_Battle->unk485F = 1;
}

/* 0x02229488: load the battle background resources. */
void func_ov02_02229488(BattleTask *task) {
    Battle *battle;
    BattleLayer *bg;
    u32 w;

    sub_0204e82c(1, 1);
    func_ov02_02228CD0(1, &g_Battle->layers[0]);
    func_ov02_02228CD0(2, &g_Battle->layers[1]);
    func_ov02_02228CD0(0, &g_Battle->layers[2]);
    func_ov02_02228CD0(7, &g_Battle->layers[3]);
    func_ov02_02228CD0(12, &g_Battle->layers[7]);
    bg = &g_Battle->layers[7];
    bg->unk218 = sub_0204a32c(1, -1, bg->out[1]);
    func_ov02_02228CD0(10, &g_Battle->layers[4]);
    battle = g_Battle;
    bg = &battle->layers[4];
    bg->unk218 = sub_0204a32c(1, -1, bg->out[1]);
    w = sub_0207e2e4(battle->layers[4].res[0], bg->out[0]) >> 1;
    sub_0204cba0(0xF0, w, bg->out[0]->unkC);
    sub_0204b62c(1, 0, 0);
    sub_02049d94(2, 0, 1, 3);
    func_ov02_0222AE78();
    func_ov02_0222D24C();
    func_ov02_0222E8C8();
}

/* 0x022295D0: set up the enemy-select screen: enemy icons, cursor start column, queued-action count */
void func_ov02_022295D0(BattleTask *task) {
    s32 i;
    s32 k;
    u8 flag;
    u16 col;
    BattleUnit *f;
    s32 cnt;
    s32 id;
    BOOL bf;
    BattleTurn *e;
    s32 j;

    flag = g_Battle->unk5755 == 0;
    cnt = 0;
    f = &g_Battle->units[6];
    for (i = 6; i < 12; i++, f++) {
        if (f->unk0 != -1) {
            for (k = 0; k < 5; k++) {
                if (f->unk1 == (0x10 >> k)) {
                    col = k;
                    break;
                }
            }
            if (IsSpecies(f, 0x205)) {
                flag = 0;
            }
            id = sub_020306dc(f->core.species);
            if (id != 0xFFFF) {
                sub_021fc7d0(id, -1, -1, cnt, cnt, col, g_Battle->unk5755, flag, 0);
                func_021FD994(cnt, 0, -1, 0);
                if (g_Battle->unk5755 != 1 || f->unk4 == sub_02055d18(f->unk4)) {
                    sub_02058b9c(sub_02030700(f->core.species), data_022545A0[col].x - 8, data_022545A0[col].y,
                                  i - 6, 0, i + 0x8A);
                    if ((i - 6) & 1) {
                        sub_02059074(i + 0x8A, 1);
                    }
                    sub_02033a08(f->core.species, 1);
                } else {
                    sub_021fd8f4(cnt, 0x10, 0);
                }
                cnt = (u8)(cnt + 1);
            }
        }
    }
    f = &g_Battle->units[6];
    for (i = 0; i < 6; i++, f++) {
        if (f->unk0 != -1 &&
            (g_Battle->unk5755 == 0 || (g_Battle->unk5755 == 1 && f->unk4 == sub_02055d18(f->unk4)))) {
            for (k = 0; k < 5; k++) {
                if (f->unk1 & (0x10 >> k)) {
                    break;
                }
            }
            break;
        }
    }
    func_ov02_022516C8(data_02254462[k], 0x3C);
    if (g_Battle->unk5755 == 1) {
        cnt = 1;
    }
    g_Battle->unk5757 = cnt;
    task->turnHead = 0;
    e = &g_Battle->turns[0];
    for (i = 0; i < 200; i++, e++) {
        if (!(e->unit > 2 && e->unit < 6)) {
            BattleUnit0_SetByte1(e->unit);
            break;
        }
        task->turnHead++;
    }
    for (j = 0; j < 5; j++, e++) {
        if (!(e->unit > 2 && e->unit < 6)) {
            func_ov02_0222D58C(j, e->unit);
            data_0225ECFC[j] = e->unit;
        } else {
            j--;
        }
    }
    sub_02058b9c(0x3C, -0x68, 0x80, 0xF, 0, 0x80);
    func_ov02_0222AD84(2, 0x38, 0x1F, 6);
    sub_02058b9c(0x18B, 0x78, 0x30, 5, 0, 0x9B);
    sub_02058b9c(0x18C, 0xBC, 0x30, 5, 0, 0x9C);
    sub_02058b9c(0x18D, 0x78, 0x40, 5, 0, 0x9D);
    sub_02058b9c(0x91, 0xBA, 0x40, 5, 0, 0x9E);
    for (i = 0; i < 8; i++) {
        sub_02058b9c(data_0225454C[i], 0xE0, 0x40, 6, 0, i + 0x9F);
    }
    sub_02058b9c(0x201, 0x78, 0x10, 4, 0, 0xA7);
    bf = (sub_0205487c() & 0x40) != 0;
    if (bf) {
        sub_0205b368(7, 0xF);
    }
}

/* 0x02229A48: assign fighter slot idx its slot number, uid and column mask, depending on battle mode flags */
s32 func_ov02_02229A48(u8 idx) {
    BattleUnit *unit = &g_Battle->units[idx];
    u8 mode = 0;
    s32 *p;
    s32 j;
    u8 n;

    if (idx <= 5) {
        if ((BFlag(0x40) || BFlag(8)) && idx <= 2) {
            mode = 1;
        } else if (BNot(0x40) && BNot(8)) {
            mode = 1;
        }
    } else {
        if (BFlag(0x40) && idx <= 8) {
            mode = 3;
        } else {
            mode = 2;
        }
    }
    if (mode == 1) {
        p = sub_02032ea0();
        n = 0;
        for (j = 0; j < 10; j++, p++) {
            if (*p != 0) {
                if (idx == n) {
                    unit->unk0 = n;
                    unit->unk4 = *p;
                    if (j < 5) {
                        unit->unk1 = 0x10 >> j;
                    } else {
                        unit->unk1 = 4 >> (n - 3);
                    }
                    return 1;
                }
                n = n + 1;
            }
        }
    } else if (mode == 2) {
        n = 6;
        if (BNot(0x40)) {
            for (j = 0; j < 5; j++) {
                s32 v = g_Battle->unk4[j];
                if (v != -1 && v != 0xFFFF) {
                    if (idx == n) {
                        unit->unk0 = idx;
                        unit->unk4 = g_Battle->unk4[j];
                        unit->unk1 = 0x10 >> j;
                        return 1;
                    }
                    n = n + 1;
                }
            }
        }
    } else if (mode == 3) {
        p = sub_02053e28();
        n = 6;
        for (j = 0; j < 5; j++, p++) {
            if (*p != 0) {
                if (idx == n) {
                    unit->unk0 = n;
                    unit->unk4 = *p;
                    unit->unk1 = 0x10 >> j;
                    return 1;
                }
                n = n + 1;
            }
        }
    }
    unit->unk0 = -1;
    return 0;
}

/* 0x02229C90 */
void func_ov02_02229C90(u8 idx)
{
    static s32 data_0225457C[4] = {
        100, 90, 70, 50,
    };
    BattleUnit *u;
    UnitCore *c;
    DigimonData *pd;
    BaseDigimon *base;
    EnemyData *en;
    MoveRecord *md;
    s32 m;
    s32 r;
    s32 sp;
    s32 i;
    u8 n;
    s8 id8;

    u = &g_Battle->units[idx];
    c = &u->core;
    c->flags = 0;

    if ((u32)idx <= 5) {
        pd = sub_02032ae4(u->unk4);
        base = sub_02032ba4(pd->species);
        c->species = pd->species;
        c->unk5 = pd->unk1A;
        c->level = pd->level;
        c->hp = pd->hp;
        c->startHp = pd->hp;
        c->maxHp = pd->hpMax;
        c->mp = pd->mp;
        c->maxMp = pd->mpMax;
        c->stats[0][0] = pd->stat[0];
        c->stats[0][0] += sub_02054fdc(0, u->unk4);
        c->stats[1][0] = pd->stat[1];
        c->stats[1][0] += sub_020550a4(0, u->unk4);
        c->stats[2][0] = pd->stat[2];
        c->stats[2][0] += sub_0205516c(0, u->unk4);
        c->stats[3][0] = pd->stat[3];
        c->stats[3][0] += sub_02055234(0, u->unk4);
        if (IsLinkBattle()) {
            m = data_0225457C[sub_02054030(0)];
            c->startHp = c->hp = c->maxHp = c->maxHp * m / 100;
            c->mp = c->maxMp = c->maxMp * m / 100;
            c->stats[0][0] = c->stats[0][0] * m / 100;
            c->stats[1][0] = c->stats[1][0] * m / 100;
            c->stats[2][0] = c->stats[2][0] * m / 100;
            c->stats[3][0] = c->stats[3][0] * m / 100;
        }
        c->stats[4][0] = 0;
        c->stats[4][0] += sub_020552fc(0, u->unk4);
        c->stats[5][0] = pd->unk50;
        c->stats[5][0] += sub_0205534c(0, u->unk4);
        if (IsLinkBattle()) {
            c->friendship = 100;
        } else {
            c->friendship = pd->unk70;
        }
        c->critBonus = sub_020553e4(0, u->unk4);
        c->flatDamage = sub_020554cc(0, u->unk4);
        for (i = 0; i < 8; i++) {
            c->stats[6 + i][0] = pd->resist[i];
            c->stats[6 + i][0] += sub_020555bc(0, u->unk4, i);
        }
        for (i = 0; i < 6; i++) {
            c->wards[i] = sub_020556c4(0, u->unk4, i);
        }
        n = 0;
        for (i = 0; i < 7; i++) {
            md = sub_02032e4c(pd->equip[i]);
            if (md != NULL) {
                if ((i < 4 && base->learnLv[i] <= c->level) || i >= 4) {
                    c->moves[n].id = pd->equip[i];
                    if (md->mpCost <= c->mp) {
                        c->moves[n].noMp = 0;
                    } else {
                        c->moves[n].noMp = 1;
                    }
                    c->moves[n].attr = md->t.w.range;
                    c->moves[n].attr |= md->t.w.count << 8;
                    if (md->t.b.fixed == 0) {
                        c->moves[n].attr |= 0x80;
                    } else {
                        c->moves[n].attr &= ~0x80;
                    }
                    n++;
                }
            }
        }
        md = sub_02032e4c(base->move);
        if (md != NULL) {
            c->moves[n].id = base->move;
            if (md->mpCost <= c->mp) {
                c->moves[n].noMp = 0;
            } else {
                c->moves[n].noMp = 1;
            }
            c->moves[n].attr = md->t.w.range;
            c->moves[n].attr |= md->t.w.count << 8;
            if (md->t.b.fixed == 0) {
                c->moves[n].attr |= 0x80;
            } else {
                c->moves[n].attr &= ~0x80;
            }
            n++;
        }
        for (i = n; i < 7; i++) {
            c->moves[i].noMp = 1;
            c->moves[i].id = -1;
        }
        c->unkCC = base->elements;
        c->ailment = 0xFF;
        c->ailmentTurns = 0;
        c->buff = 0xFF;
        c->buffTurns = 0;
        for (i = 0; i < 4; i++) {
            c->traits[i] = pd->skill[i];
        }
        c->unkC4 = 0;
    } else if (IsLocalBattle()) {
        en = sub_02032c38(u->unk4);
        c->species = en->species;
        if (g_Battle->unk5755 == 1) {
            sp = en->species;
            if (sp == sub_02055d18(sp)) {
                sub_0203315c(sp);
            }
        } else {
            sub_0203315c(en->species);
        }
        c->unk5 = en->unk3;
        c->level = en->level;
        c->hp = c->maxHp = en->hp;
        c->mp = c->maxMp = en->mp;
        c->stats[0][0] = en->atk;
        c->stats[0][0] += sub_02054fdc(1, u->unk4);
        c->stats[1][0] = en->def;
        c->stats[1][0] += sub_020550a4(1, u->unk4);
        c->stats[2][0] = en->spi;
        c->stats[2][0] += sub_0205516c(1, u->unk4);
        c->stats[3][0] = en->spd;
        c->stats[3][0] += sub_02055234(1, u->unk4);
        if (c->stats[3][0] < 100) {
            r = sub_020820cc(11);
        } else {
            r = sub_020820cc(5);
        }
        c->stats[3][0] += c->stats[3][0] * (r + 100) / 100 - c->stats[3][0];
        if (c->stats[3][0] <= 0) {
            c->stats[3][0] = 1;
        }
        c->stats[4][0] = 0;
        c->stats[4][0] += sub_020552fc(1, u->unk4);
        c->stats[5][0] = en->eva;
        c->stats[5][0] += sub_0205534c(1, u->unk4);
        c->friendship = sub_02082090(0x28) + 0x32;
        c->critBonus = sub_020553e4(1, u->unk4);
        c->flatDamage = sub_020554cc(1, u->unk4);
        for (i = 0; i < 8; i++) {
            c->stats[6 + i][0] = en->res[i];
            c->stats[6 + i][0] += sub_020555bc(1, u->unk4, i);
        }
        for (i = 0; i < 6; i++) {
            c->wards[i] = sub_020556c4(1, u->unk4, i);
        }
        for (i = 0; i <= 4; i++) {
            c->moves[i].noMp = 1;
            if (en->moves[i] != 0xFFFF && en->moves[i] != -1) {
                md = sub_02032e4c(en->moves[i]);
                c->moves[i].id = en->moves[i];
                c->moves[i].noMp = 0;
                c->moves[i].attr = md->t.w.range;
                c->moves[i].attr |= md->t.w.count << 8;
                if (md->t.b.fixed == 0) {
                    c->moves[i].attr |= 0x80;
                } else {
                    c->moves[i].attr &= ~0x80;
                }
            }
        }
        c->ailment = 0xFF;
        c->ailmentTurns = 0;
        c->buff = 0xFF;
        c->buffTurns = 0;
        c->unkCC = en->elements;
        for (i = 0; i < 4; i++) {
            c->traits[i] = en->traits[i];
        }
        c->unkC4 = 0;
    } else {
        pd = sub_02053e58((s8)(idx - 6));
        base = sub_02032ba4(pd->species);
        c->species = pd->species;
        c->unk5 = pd->unk1A;
        c->level = pd->level;
        c->hp = pd->hp;
        c->maxHp = pd->hpMax;
        c->mp = pd->mp;
        c->maxMp = pd->mpMax;
        c->stats[0][0] = pd->stat[0];
        c->stats[0][0] += sub_02054fdc(2, u->unk4);
        c->stats[1][0] = pd->stat[1];
        c->stats[1][0] += sub_020550a4(2, u->unk4);
        c->stats[2][0] = pd->stat[2];
        c->stats[2][0] += sub_0205516c(2, u->unk4);
        c->stats[3][0] = pd->stat[3];
        c->stats[3][0] += sub_02055234(2, u->unk4);
        m = data_0225457C[sub_02054030(1)];
        r = c->maxHp * m / 100;
        c->maxHp = r;
        c->hp = r;
        r = c->maxMp * m / 100;
        c->maxMp = r;
        c->mp = r;
        c->stats[0][0] = c->stats[0][0] * m / 100;
        c->stats[1][0] = c->stats[1][0] * m / 100;
        c->stats[2][0] = c->stats[2][0] * m / 100;
        c->stats[3][0] = c->stats[3][0] * m / 100;
        c->stats[4][0] = 0;
        c->stats[4][0] += sub_020552fc(2, u->unk4);
        c->stats[5][0] = pd->unk50;
        c->stats[5][0] += sub_0205534c(2, u->unk4);
        if (IsLinkBattle()) {
            c->friendship = 100;
        } else {
            c->friendship = pd->unk70;
        }
        c->critBonus = sub_020553e4(2, u->unk4);
        c->flatDamage = sub_020554cc(2, u->unk4);
        for (i = 0; i < 8; i++) {
            c->stats[6 + i][0] = pd->resist[i];
            c->stats[6 + i][0] += sub_020555bc(2, u->unk4, i);
        }
        for (i = 0; i < 6; i++) {
            c->wards[i] = sub_020556c4(2, u->unk4, i);
        }
        n = 0;
        for (i = 0; i < 7; i++) {
            md = sub_02032e4c(pd->equip[i]);
            if (md != NULL) {
                if ((i < 4 && base->learnLv[i] <= c->level) || i >= 4) {
                    c->moves[n].id = pd->equip[i];
                    if (md->mpCost <= c->mp) {
                        c->moves[n].noMp = 0;
                    } else {
                        c->moves[n].noMp = 1;
                    }
                    c->moves[n].attr = md->t.w.range;
                    c->moves[n].attr |= md->t.w.count << 8;
                    if (md->t.b.fixed == 0) {
                        c->moves[n].attr |= 0x80;
                    } else {
                        c->moves[n].attr &= ~0x80;
                    }
                    n++;
                }
            }
        }
        md = sub_02032e4c(base->move);
        if (md != NULL) {
            c->moves[n].id = base->move;
            if (md->mpCost <= c->mp) {
                c->moves[n].noMp = 0;
            } else {
                c->moves[n].noMp = 1;
            }
            c->moves[n].attr = md->t.w.range;
            c->moves[n].attr |= md->t.w.count << 8;
            if (md->t.b.fixed == 0) {
                c->moves[n].attr |= 0x80;
            } else {
                c->moves[n].attr &= ~0x80;
            }
            n++;
        }
        for (i = n; i < 7; i++) {
            c->moves[i].noMp = 1;
            c->moves[i].id = -1;
        }
        c->ailment = 0xFF;
        c->ailmentTurns = 0;
        c->buff = 0xFF;
        c->buffTurns = 0;
        c->unkCC = base->elements;
        for (i = 0; i < 4; i++) {
            c->traits[i] = pd->skill[i];
        }
        c->unkC4 = 0;
    }

    id8 = idx;
    data_02256AD8[idx].hp = g_Battle->units[idx].core.hp;
    data_02256AD8[idx].mp = g_Battle->units[idx].core.mp;
    data_02256AD8[idx].status = g_Battle->units[idx].core.ailment;
    func_ov02_0222E28C(id8, 0);
    func_ov02_0222E28C(id8, 0);
    ((BattleSlotInfo *)sub_02059750(id8))->unk0 = data_02256AD8[idx].hp;
}

/* 0x0222A8C8: turn order. wait = 200000 / speed, with speeds compressed to at most 5:1 (see notes/code.md) */
void Battle_ComputeActionWait(s32 reset) {
    s32 max = 0;
    s32 i;
    s32 k;
    s32 min = 10000;
    s32 spd;
    BattleUnit *f;

    for (i = 0; i <= 11; i++) {
        BattleUnit *q = &g_Battle->units[i];
        if (q->unk0 != -1) {
            spd = q->core.stats[3][0] + q->core.stats[3][1] + q->core.stats[3][2];
            if (spd <= 0) {
                spd = 1;
            }
            if (spd < min) {
                min = spd;
            }
            if (max < spd) {
                max = spd;
            }
        }
    }
    f = g_Battle->units;
    if (min * 5 <= max) {
        k = min * 4000 / (max - min);
        for (i = 0; i <= 11; i++) {
            if (f->unk0 != -1) {
                s32 d;
                spd = f->core.stats[3][0] + f->core.stats[3][1] + f->core.stats[3][2];
                if (spd <= 0) {
                    spd = 1;
                }
                d = spd - min;
                f->core.wait = 200000 / (spd - (d - d * k / 1000));
                if (reset == 1) {
                    f->core.counter = f->core.wait;
                }
            }
            f++;
        }
    } else {
        for (i = 0; i <= 11; i++) {
            if (f->unk0 != -1) {
                spd = f->core.stats[3][0] + f->core.stats[3][1] + f->core.stats[3][2];
                if (spd <= 0) {
                    spd = 1;
                }
                f->core.wait = 200000 / spd;
                if (reset == 1) {
                    f->core.counter = f->core.wait;
                }
            }
            f++;
        }
    }
}

/* 0x0222AA58: pick the next fighter to act (lowest counter; ties broken by bumping the others) */
void func_ov02_0222AA58(BattleTurn *out) {
    s8 order[12];
    s32 i;
    u32 min = 0xFFFFFFFF;
    u8 best;
    u32 cnt;

    if (IsLocalBattle()) {
        for (i = 0; i < 12; i++) {
            order[i] = i;
        }
    } else if (g_Battle->linkChild == 0) {
        for (i = 0; i < 12; i++) {
            order[i] = i;
        }
    } else {
        for (i = 6; i < 12; i++) {
            order[i - 6] = i;
        }
        for (i = 0; i <= 5; i++) {
            order[i + 6] = i;
        }
    }
    for (i = 0; i < 12; i++) {
        if (g_Battle->units[order[i]].unk0 != -1) {
            UnitCore *c = &g_Battle->units[order[i]].core;
            if (i < 6 || c->hp != 0) {
                if ((u32)c->counter < min) {
                    min = c->counter;
                    best = order[i];
                }
            }
        }
    }
restart:
    cnt = 0;
    for (i = 0; i < 12; i++) {
        if (g_Battle->units[order[i]].unk0 != -1) {
            UnitCore *c = &g_Battle->units[order[i]].core;
            if (c->counter == min) {
                if (best != order[i]) {
                    c->counter++;
                }
                cnt++;
            }
        }
        if (cnt > 1) {
            goto restart;
        }
    }
    out->unit = best;
    out->time = min;
    {
        UnitCore *c = &g_Battle->units[best].core;
        c->counter += c->wait;
    }
}

/* 0x0222AC3C */
void func_ov02_0222AC3C(BattleTask *task) {
    s32 i;
    u8 idx;
    BattleTurn *entry;
    UnitCore *f;

    idx = task->turnHead + 1;
    if (idx >= 200) {
        idx = 0;
    }
    entry = &g_Battle->turns[idx];
    for (i = 1; i < 200; i++) {
        f = &g_Battle->units[entry->unit].core;
        entry++;
        f->counter -= f->wait;
        idx++;
        if (idx >= 200) {
            idx = 0;
            entry = g_Battle->turns;
        }
    }
    Battle_ComputeActionWait(0);
    idx = task->turnHead + 1;
    if (idx >= 200) {
        idx = 0;
    }
    for (i = 1; i < 200; i++) {
        func_ov02_0222AA58(&g_Battle->turns[idx]);
        idx++;
        if (idx >= 200) {
            idx = 0;
        }
    }
}

/* 0x0222AD28 */
void func_ov02_0222AD28(s32 value) {
    g_Battle->unk4828 = value;
    sub_02049b28(func_ov02_02228D84);
}

/* 0x0222AD50 */
void func_ov02_0222AD50(u8 a, u8 b) {
    g_Battle->unk482F = a;
    g_Battle->unk482E = b;
    sub_02049b28(func_ov02_02228DB4);
}

/* 0x0222AD84: set main-screen blend params and queue the vblank callback */
void func_ov02_0222AD84(s32 a, s32 b, s32 c, s32 d) {
    g_Battle->blend0[0] = a;
    g_Battle->blend0[1] = b;
    g_Battle->blend0[2] = c;
    g_Battle->blend0[3] = d;
    sub_02049b28(func_ov02_02228E4C);
}

/* 0x0222ADD0: set sub-screen blend params and queue the vblank callback */
void func_ov02_0222ADD0(s32 a, s32 b, s32 c, s32 d) {
    g_Battle->blend1[0] = a;
    g_Battle->blend1[1] = b;
    g_Battle->blend1[2] = c;
    g_Battle->blend1[3] = d;
    sub_02049b28(func_ov02_02228E84);
}

/* 0x0222AE1C */
void func_ov02_0222AE1C(s32 a, s32 b) {
    g_Battle->blend1[2] = a;
    g_Battle->blend1[3] = b;
    sub_02049b28(func_ov02_02228EBC);
}

/* 0x0222AE50 */
void func_ov02_0222AE50(void) {
    sub_02049b28(func_ov02_02228EE8);
}

/* 0x0222AE64 */
void func_ov02_0222AE64(void) {
    sub_02049b28(func_ov02_02228EFC);
}

/* 0x0222AE78: load the four BG layer resources and set their palettes / scroll parameters.
   Matches only with two corrected lines of arm9_game_b.h: 0204A984 (long id) and 0204A368 (long a); the same for
   0222B234. With s32 (int) there the registers of 42 words differ. */
void func_ov02_0222AE78(void) {
    static s32 data_022544EC[4] = {
        15, 17, 13, 8,
    };
    static XY data_022544FC[4] = {
        { 17, 32 }, { 32, 8 }, { 32, 24 }, { 32, 32 },
    };
    static u16 data_0225445A[4] = {
        0, 1, 2, 0,
    };
    static XY data_0225450C[4] = {
        { 14, 0 }, { 0, 16 }, { 0, 0 }, { 0, 0 },
    };
    BgLayerParam p;
    AnimParams par;
    long i;
    u16 acc = 0;
    u32 w;
    BattleLayer *bg;

    i = 0;
    do {
        sub_0204a984(i, 0, 0, 0x20, 0x20, 0);
        bg = &g_Battle->bgMain[i];
        if (i < 3) {
            func_ov02_02228CD0(data_022544EC[i], bg);
            bg->unk218 = sub_0204a368(i, -1, bg->out[1]);
            w = sub_0207e2e4(bg->res[0], bg->out[0]) >> 1;
            sub_0204cbb4(acc, w, bg->out[0]->unkC);
        } else {
            if (sub_02054844() == 0) {
                func_ov02_02228CD0(9, bg);
            } else {
                func_ov02_02228CD0(8, bg);
            }
            par.unk4 = bg->out[1]->unk14;
            par.unk8 = sub_0200233c();
            par.unk14 = bg->out[1]->unk10;
            sub_02049f5c(&par);
            bg->unk218 = 0;
            sub_0204cbb4(data_0225445A[i] * 0x100 + 0x100, 0x100, bg->out[0]->unkC);
            sub_0205b180(0, 0x20);
            sub_0205b1c8(0x80, 0x80);
            sub_0205b238(0x500, 0);
            func_ov02_0222ADD0(8, 0x37, 0, 0x10);
        }
        if (i >= 2) {
            p.layer = i;
            p.pal = bg->unk218;
            p.unk4 = data_0225445A[i];
            p.x0 = data_0225450C[i].x;
            p.y0 = data_0225450C[i].y;
            p.unkA = p.unkC = 0;
            p.x1 = data_022544FC[i].x;
            p.y1 = data_022544FC[i].y;
            p.data = &bg->out[2]->unkC;
            p.w = bg->out[2]->w / 8;
            p.h = bg->out[2]->h / 8;
            sub_0204a3d0(&p);
        }
        sub_0204b64c(i, data_02256AC8[i].x, data_02256AC8[i].y);
        acc = acc + w;
        i++;
    } while (i < 4);
    sub_02049e24(1, 2, 3, 0);
    func_ov02_0222AD50(3, 1);
}

/* 0x0222B0F0: battle teardown of the display side */
void func_ov02_0222B0F0(void) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (i >= 2) {
            sub_0204b99c((u8)i, g_Battle->bgMain[i].unk218);
        }
        sub_0204a984(i, 0, 0, 0x20, 0x20, 0);
    }
    for (i = 4; i >= 0; i--) {
        func_ov02_0222E108((u8)i);
    }
    func_ov02_0222F240();
    g_Battle->unk6C98 = 0;
    for (i = 0; i < 5; i++) {
        Sprite *spr = sub_02058e64(i + 0x90);
        if (spr != NULL && (spr->flags & 2)) {
            g_Battle->unk6C98 |= 1 << i;
        }
    }
    for (i = 0x80; i < 0xA8; i++) {
        sub_02058dcc(i);
    }
    sub_0204f2bc(5);
    sub_0204f2bc(6);
    sub_0204f2bc(7);
    sub_0204f2bc(8);
    sub_0204f2bc(9);
    sub_0204f2bc(10);
    sub_0204f2bc(11);
    g_Battle->unk486F = 2;
}

/* 0x0222B234: load and set up the four main-screen BG layers */
void func_ov02_0222B234(void) {
    static s32 data_0225451C[4] = {
        15, 17, 13, 25,
    };
    static XY data_0225452C[4] = {
        { 17, 32 }, { 32, 8 }, { 32, 24 }, { 17, 32 },
    };
    static u16 data_0225444A[4] = {
        0, 1, 2, 3,
    };
    static XY data_0225453C[4] = {
        { 14, 0 }, { 0, 16 }, { 0, 0 }, { 14, 0 },
    };
    BgLayerParam p;
    long i;
    u16 pos;
    u32 w;
    BattleLayer *bg;

    sub_0204ef08(2, 5, 0xC);
    sub_0204ef08(1, 6, 0xE);
    sub_0204ef08(4, 7, 0xE);
    sub_0204ef08(5, 8, 0xE);
    sub_0204ef08(1, 9, 0x10);
    sub_0204ef08(4, 10, 0x10);
    sub_0204ef08(5, 11, 0x10);
    pos = 0;
    for (i = 0; i < 4; i++) {
        sub_0204a984(i, 0, 0, 0x20, 0x20, 0);
        bg = &g_Battle->bgMain[i];
        if (i <= 2) {
            func_ov02_02228CD0(data_0225451C[i], bg);
        } else {
            func_ov02_02228CD0(data_02254B0C[sub_0205489c()], bg);
        }
        bg->unk218 = sub_0204a368(i, -1, bg->out[1]);
        w = sub_0207e2e4(bg->res[0], bg->out[0]) >> 1;
        sub_0204cbb4(pos, w, bg->out[0]->unkC);
        p.layer = i;
        p.pal = bg->unk218;
        p.unk4 = data_0225444A[i];
        p.x0 = data_0225453C[i].x;
        p.y0 = data_0225453C[i].y;
        p.unkA = p.unkC = 0;
        p.x1 = data_0225452C[i].x;
        p.y1 = data_0225452C[i].y;
        p.data = &bg->out[2]->unkC;
        p.w = bg->out[2]->w / 8;
        p.h = bg->out[2]->h / 8;
        sub_0204a3d0(&p);
        sub_0204b64c(i, 0, 0);
        pos += w;
    }
    sub_02049e24(1, 2, 3, 0);
}

/* 0x0222B454: place the battle-select screen sprites (column cursors, enemy icons, fixed labels) */
void func_ov02_0222B454(void) {
    static XY data_0225458C[5] = {
        { 0, 176 }, { 0, 128 }, { 0, 96 }, { 0, 64 }, { 0, 32 },
    };
    u8 n;
    s32 i;
    s32 k;
    u8 col;
    BattleUnit *f;

    func_ov02_0222EE58();
    for (i = 0; i < 5; i++) {
        func_ov02_0222DCE0(i, data_0225458C[i].x, data_0225458C[i].y);
    }
    sub_02058b9c(0x3C, 8, 0x80, 0xF, 0, 0x80);
    sub_02058eb8(0x80);
    n = 0;
    f = &g_Battle->units[6];
    for (i = 6; i < 12; i++, f++) {
        if (f->unk0 != -1) {
            for (k = 0; k < 5; k++) {
                if (f->unk1 == (0x10 >> k)) {
                    col = k;
                    break;
                }
            }
            if (g_Battle->unk6C98 & (1 << n)) {
                sub_02058b9c(sub_02030700(f->core.species), data_022545A0[col].x - 8, data_022545A0[col].y,
                              i - 6, 0, i + 0x8A);
                sub_02058eb8(i + 0x8A);
                if ((i - 6) & 1) {
                    sub_02059074(i + 0x8A, 1);
                }
            }
            n++;
        }
    }
    sub_02058b9c(0x18B, 0x78, 0x30, 5, 0, 0x9B);
    sub_02058b9c(0x18C, 0xBC, 0x30, 5, 0, 0x9C);
    sub_02058b9c(0x18D, 0x78, 0x40, 5, 0, 0x9D);
    sub_02058b9c(0x91, 0xBA, 0x40, 5, 0, 0x9E);
    for (i = 0; i < 8; i++) {
        sub_02058b9c(data_0225454C[i], 0xE0, 0x40, 6, 0, i + 0x9F);
    }
    sub_02058b9c(0x201, 0x78, 0x10, 4, 0, 0xA7);
    g_Battle->unk486F = 0;
}

/* 0x0222B6C0: per-frame scroll / cursor-drag update of the battle camera */
void func_ov02_0222B6C0(void) {
    Battle *battle;
    Split32 sumX;
    Split32 sumY;
    Split32 outX;
    Split32 outY;
    u32 tx;
    u32 ty;
    s32 vx;
    s32 vy;
    u8 dir;

    battle = g_Battle;
    switch (battle->unk485E) {
    case 0:
        dir = battle->unk485F;
        if (dir == 1 && battle->unk4860 <= data_ov02_0218A870.unk0.h.hi) {
            battle->unk485F = 0;
        } else if (dir == 0 && data_ov02_0218A870.unk0.h.hi <= 0) {
            battle->unk485F = 1;
        }
        g_Battle->unk4864.w = (g_Battle->unk485F == 1) ? 0x8000 : -0x8000;
        break;
    case 1:
        battle->unk4868.w = 0;
        g_Battle->unk4864.w = g_Battle->unk4868.w;
        if (sub_0208113c() == 0) {
            tx = 0xFFFF;
            ty = tx;
        } else {
            tx = sub_0208118c();
            ty = sub_0208119c();
        }
        if (tx < 0x78 || (sub_02080aac() & 0x20) != 0) {
            g_Battle->unk4864.h.hi = -2;
        } else if ((tx != 0xFFFF && tx >= 0x88) || (sub_02080aac() & 0x10) != 0) {
            g_Battle->unk4864.h.hi = 2;
        }
        if (ty < 0x5A || (sub_02080aac() & 0x40) != 0) {
            g_Battle->unk4868.h.hi = -2;
        } else if ((ty != 0xFFFF && ty >= 0x66) || (sub_02080aac() & 0x80) != 0) {
            g_Battle->unk4868.h.hi = 2;
        }
        break;
    case 2:
        if (battle->unk486C == 0) {
            battle->unk4868.w = 0;
            g_Battle->unk4864.w = g_Battle->unk4868.w;
            g_Battle->unk485E = 3;
        } else {
            battle->unk486C--;
        }
        break;
    case 3:
        battle->unk4868.w = 0;
        g_Battle->unk4864.w = g_Battle->unk4868.w;
        break;
    }
    battle = g_Battle;
    vx = battle->unk4864.w;
    vy = battle->unk4868.w;
    sumX.w = data_ov02_0218A870.unk0.w + vx;
    sumY.w = data_ov02_0218A870.unk8.w + vy;
    if (sumX.h.hi < 0 || battle->unk4860 < sumX.h.hi) {
        outX.w = 0;
    } else {
        outX.w = vx;
    }
    if (sumY.h.hi < 0 || battle->unk4862 < sumY.h.hi) {
        outY.w = 0;
    } else {
        outY.w = vy;
    }
    func_ov02_022516DC(outX, outY);
    if (g_Battle->unk486E == 1) {
        sub_0204b62c(0, data_ov02_0218A870.unk0.h.hi - outX.h.hi, data_ov02_0218A870.unk8.h.hi - outY.h.hi);
    }
    battle = g_Battle;
    if (battle->unk486F == 0) {
        battle->unk4870.w += 0x4000;
        sub_0204b64c(0, 0, g_Battle->unk4870.h.hi);
        g_Battle->unk4874.w += 0x10000;
        sub_0204b64c(1, g_Battle->unk4874.h.hi, 0);
        return;
    }
    if (battle->unk486F != 1) {
        return;
    }
    sub_0204b64c(0, 0, 0);
    sub_0204b64c(1, 0, 0);
}

/* 0x0222BA48 */
void func_ov02_0222BA48(void)
{
    u8 st;
    s32 side;
    BattleLayer *w1;
    u8 v4;
    u8 v3;
    u8 v2;
    u8 v1;
    u8 v0;
    BattleLayer *w2;
    s32 i;
    s32 j;
    s8 slot;
    BattleUnit *u;
    u8 col;
    s8 n;
    BgLayerParam d;
    Split32 x0;
    Split32 y0;
    Split32 y7;
    Split32 y6;
    Split32 y5;
    Split32 y4;
    Split32 y3;
    Split32 y2;
    Split32 y1;
    Split32 x7;
    Split32 x6;
    Split32 x5;
    Split32 x4;
    Split32 x3;
    Split32 x2;
    Split32 x1;
    s16 yy;

    st = g_Battle->unk48A1;
    w1 = &g_Battle->layers[2];
    w2 = &g_Battle->layers[3];
    if (st == 2 && g_Battle->unk48A3 == 0) {
        sub_0204b934(1, w1->unk218);
        sub_0204a8e0(1, 0, 0, 0x20, 0x20, 0);
        g_Battle->unk48A1 = 0;
        g_Battle->unk48A0 = 0;
        return;
    }

    v3 = 0;
    v4 = 0;
    side = v3;
    switch (g_Battle->unk48A2) {
    case 0:
        if (st == 1) {
            v1 = v0 = 0xb;
            side = 1;
            v2 = v0;
        } else if (st == 2) {
            v1 = v0 = 0xb;
            side = 2;
            v2 = v0;
        }
        break;
    case 1:
        if (st == 1) {
            v3 = 1;
            v1 = 0xb;
            side = v3;
            v2 = v1;
            v0 = 0xc;
        } else if (st == 2) {
            v3 = 2;
            v1 = 0xb;
            side = v3;
            v2 = v1;
            v0 = 0xc;
        }
        break;
    case 2:
        if (st == 1) {
            v4 = 1;
            v0 = 0xc;
            side = v4;
            v1 = v0;
            v2 = 0xb;
        } else if (st == 2) {
            v4 = 2;
            v0 = 0xc;
            side = v4;
            v1 = v0;
            v2 = 0xb;
        }
        break;
    case 3:
        v4 = 2;
        v0 = 0xc;
        side = v4;
        v1 = v0;
        v2 = 0xb;
        break;
    case 4:
        if (st == 1) {
            v1 = v0 = 0xc;
            v2 = v0;
            v3 = 1;
        } else if (st == 2) {
            v1 = v0 = 0xc;
            v2 = v0;
            v3 = 2;
        }
        break;
    case 5:
        if (st == 1) {
            v0 = 0xb;
            side = 1;
            v3 = side;
            v1 = v0;
            v2 = v0;
        } else if (st == 2) {
            v0 = 0xb;
            side = 2;
            v3 = side;
            v1 = v0;
            v2 = v0;
        }
        break;
    case 6:
        if (st == 1) {
            v4 = 1;
            v0 = 0xc;
            side = v4;
            v1 = v0;
            v2 = 0xb;
        } else {
            v4 = 2;
            v0 = 0xc;
            side = v4;
            v1 = v0;
            v2 = 0xb;
        }
        break;
    }

    if (st == 1 && g_Battle->unk48A3 == 1) {
        sub_0204b62c(1, 0, 0);
        if (!(g_Battle->unk48A0 & 1)) {
            w1->unk218 = sub_0204a32c(1, -1, w1->out[1]);
            g_Battle->unk48A0 |= 1;
        }
        if (!(g_Battle->unk48A0 & 2)) {
            w2->unk218 = sub_0204a32c(1, -1, w2->out[1]);
            g_Battle->unk48A0 |= 2;
        }
    }

    if (side != 0) {
        if (side == 1 && g_Battle->unk48A3 == 1) {
            sub_0204cba0(v2 << 4, 0x10, w1->out[0]->unkC);
            y0.w = 0;
            x0.w = 0;
            y0.h.hi = -8;
            for (i = 0; i < 3; i++) {
                slot = g_Battle->formation[0][i];
                if (slot == -1) {
                    continue;
                }
                u = &g_Battle->units[slot];
                if (u->unk0 == -1) {
                    continue;
                }
                for (j = 0; j < 5; j++) {
                    if (u->unk1 == (0x10 >> j)) {
                        col = j;
                        break;
                    }
                }
                sub_02059914(u->unk0);
                if (g_Battle->unk48A2 == 1 || g_Battle->unk48A2 == 6) {
                    yy = data_022546E8[col].y - 8;
                } else {
                    yy = data_022546E8[col].y;
                }
                sub_02059940(u->unk0, data_022546E8[col].x, yy);
                sub_0205a134(0, u->unk0, x0, y0, 7, 0);
                if (g_Battle->unk48A2 == 0 || g_Battle->unk48A2 == 5 || g_Battle->unk48A2 == 6 || g_Battle->unk48A2 == 2) {
                    sub_0205a1d4(slot, 1);
                } else {
                    sub_0205a1d4(slot, 0);
                }
            }
        }
        if (side == 1 && g_Battle->unk48A3 == 8) {
            y1.w = 0;
            x1.w = 0;
            y1.h.hi = -8;
            for (i = 0; i < 3; i++) {
                slot = g_Battle->formation[0][i];
                if (slot != -1 && sub_0205a3f8(slot) != -1) {
                    sub_0205a134(0, slot, x1, y1, 7, 0);
                    sub_0205a1d4(slot, 1);
                }
            }
        }
        if (side == 2 && g_Battle->unk48A3 == 0xf) {
            y2.w = 0;
            x2.w = 0;
            y2.h.hi = 8;
            for (i = 0; i < 3; i++) {
                slot = g_Battle->formation[0][i];
                if (slot != -1 && sub_0205a3f8(slot) != -1) {
                    sub_0205a134(0, slot, x2, y2, 7, 0);
                }
            }
        }
        if (side == 2 && g_Battle->unk48A3 == 7) {
            y3.w = 0;
            x3.w = 0;
            y3.h.hi = 8;
            for (i = 0; i < 3; i++) {
                slot = g_Battle->formation[0][i];
                if (slot != -1 && sub_0205a3f8(slot) != -1) {
                    sub_0205a134(1, slot, x3, y3, 7, 1);
                }
            }
        }
        sub_0204a8e0(1, 0, 9, 0x20, 0xf, 0);
        n = g_Battle->unk48A3;
        if (side == 1) {
            if (g_Battle->unk48A3 > 0xe) {
                n = 0xe;
            }
        } else if (side == 2) {
            if (n >= 8) {
                n = n - 2;
            }
        }
        d.layer = 1;
        d.pal = w1->unk218;
        d.unk4 = v2;
        d.x0 = 0;
        if (g_Battle->unk48A2 == 1 || g_Battle->unk48A2 == 2 || g_Battle->unk48A2 == 6 || g_Battle->unk48A2 == 3) {
            d.y0 = 0x17 - n;
        } else {
            d.y0 = 0x18 - n;
        }
        d.unkA = d.unkC = 0;
        d.x1 = 0x20;
        n = g_Battle->unk48A3;
        if (g_Battle->unk48A3 > 6) {
            n = 6;
        }
        d.y1 = n;
        d.data = &w1->out[2]->unkC;
        d.w = d.h = 0x20;
        sub_0204a3a4(&d);
    }

    if (v4 != 0) {
        if (v4 == 1 && g_Battle->unk48A3 == 8) {
            sub_0204cba0(v1 << 4, 0x10, w2->out[0]->unkC);
            y4.w = 0;
            x4.w = 0;
            y4.h.hi = -8;
            for (i = 3; i < 6; i++) {
                slot = g_Battle->formation[0][i];
                if (slot == -1) {
                    continue;
                }
                u = &g_Battle->units[slot];
                if (u->unk0 == -1) {
                    continue;
                }
                for (j = 0; j < 5; j++) {
                    if (u->unk1 == (0x10 >> j)) {
                        col = j;
                        break;
                    }
                }
                sub_02059914(u->unk0);
                sub_02059940(u->unk0, data_022546E8[col].x, data_022546E8[col].y);
                sub_0205a134(0, u->unk0, x4, y4, 7, 0);
                sub_0205a1d4(slot, 1);
            }
        }
        if (v4 == 2 && g_Battle->unk48A3 == 0xf) {
            y5.w = 0;
            x5.w = 0;
            y5.h.hi = 8;
            for (i = 3; i < 6; i++) {
                slot = g_Battle->formation[0][i];
                if (slot != -1 && sub_0205a3f8(slot) != -1) {
                    sub_0205a134(1, slot, x5, y5, 7, 0);
                }
            }
        }
        if (side == 1) {
            n = g_Battle->unk48A3 - 8;
        } else if (side == 2) {
            n = g_Battle->unk48A3 - 9;
        }
        n -= 3;
        if (n > 0) {
            d.layer = 1;
            d.pal = w2->unk218;
            d.unk4 = v1;
            d.x0 = 3;
            d.y0 = 0x17 - n;
            d.unkA = d.unkC = 0;
            d.x1 = 0x1c;
            if (n > 4) {
                n = 4;
            }
            d.y1 = n;
            d.data = &w2->out[2]->unkC;
            d.w = d.h = 0x20;
            sub_0204a3a4(&d);
        }
    }

    if (v3 != 0) {
        if (v3 == 1 && (g_Battle->unk48A3 == 2 || g_Battle->unk48A3 == 0xf)) {
            sub_0204cba0(v0 << 4, 0x10, w1->out[0]->unkC);
            y6.w = 0;
            x6.w = 0;
            y6.h.hi = 8;
            for (i = 0; i < 6; i++) {
                slot = g_Battle->formation[1][i];
                if (slot == -1) {
                    continue;
                }
                u = &g_Battle->units[slot];
                if (u->unk0 == -1) {
                    continue;
                }
                if (u->core.maxHp <= 0) {
                    continue;
                }
                for (j = 0; j < 5; j++) {
                    if (u->unk1 == (0x10 >> j)) {
                        col = j;
                        break;
                    }
                }
                sub_02059914(u->unk0);
                sub_02059940(u->unk0, data_022546E8[col + 5].x, data_022546E8[col + 5].y);
                sub_0205a134(0, u->unk0, x6, y6, 6, 1);
                sub_0205a1d4(slot, g_Battle->unk48A2 == 4);
            }
        }
        if ((v3 == 2 && g_Battle->unk48A3 == 7) || (v3 == 3 && g_Battle->unk48A3 == 8)) {
            y7.w = 0;
            x7.w = 0;
            y7.h.hi = -8;
            for (i = 0; i < 6; i++) {
                slot = g_Battle->formation[1][i];
                if (slot != -1 && sub_0205a3f8(slot) != -1) {
                    sub_0205a134(1, slot, x7, y7, 6, 0);
                }
            }
        }
        sub_0204a8e0(1, 0, 0, 0x20, 7, 0);
        n = (s8)g_Battle->unk48A3;
        if (v3 == 1) {
            if (n >= 8) {
                n = 0x10 - n;
            }
        } else if (v3 == 2 || v3 == 3) {
            if (n >= 8) {
                n = 0xe - n;
            }
        }
        if (n >= 2) {
            d.layer = 1;
            d.pal = w1->unk218;
            d.unk4 = v0;
            d.x0 = 0;
            d.y0 = 0;
            d.unkA = 0;
            d.unkC = 6 - (n - 1);
            d.x1 = 0x20;
            d.y1 = n - 1;
            d.data = &w1->out[2]->unkC;
            d.w = d.h = 0x20;
            sub_0204a3a4(&d);
        }
    }

    if (g_Battle->unk48A1 == 1) {
        g_Battle->unk48A3++;
        if (g_Battle->unk48A2 == 2 || g_Battle->unk48A2 == 6) {
            if (g_Battle->unk48A3 < 0x10) {
                return;
            }
            g_Battle->unk48A3 = 0xf;
            g_Battle->unk48A1 = 0;
            return;
        }
        if (g_Battle->unk48A3 < 8) {
            return;
        }
        g_Battle->unk48A3 = 7;
        g_Battle->unk48A1 = 0;
        return;
    }
    if (g_Battle->unk48A1 != 2) {
        return;
    }
    g_Battle->unk48A3--;
    if (g_Battle->unk48A2 != 2) {
        return;
    }
    if (g_Battle->unk48A3 > 8) {
        return;
    }
    g_Battle->unk48A3 = 7;
    g_Battle->unk48A1 = 0;
    sub_0204b934(1, w2->unk218);
    g_Battle->unk48A0 &= ~2;
}

/* 0x0222C934: draw a number (up to 4 digits, or a special glyph for >= 10000) as sprites starting at id 0x2C.
   Returns the first free sprite id. */
u16 func_ov02_0222C934(s32 value, s16 x, s16 y, u8 half) {
    /* the 37 words that can stand in place of a number: picture, sound (-1 = none), palette */
    static u16 data_022547E8[37] = {
        74, 76, 78, 80, 82, 84, 86, 88, 90, 92, 94, 96, 98, 100, 102, 104, 106, 108, 110,
        112, 114, 116, 118, 120, 122, 124, 126, 128, 130, 138, 139, 140, 133, 134, 135, 136, 137,
    };
    static s16 data_02254832[37] = {
        131, 53, 46, 46, 46, 45, 46, 45, 46, 45, 46, 45, 46, 45, 46, 45, 46, 45, 46,
        45, 46, 45, 46, 45, 46, 45, 46, 45, 46, 45, 46, 45, 46, 46, 46, 46, 46,
    };
    static u16 data_0225487C[37] = {
        13, 13, 15, 13, 13, 15, 15, 15, 15, 15, 15, 15, 15, 3, 3, 3, 3, 3, 3,
        3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3,
    };
    s32 i;
    u16 div;
    s32 kind;
    u16 cur;
    u16 id;
    u8 *p;
    u8 digits[4];
    s32 k;
    u8 neg = 0;
    s32 cnt;

    if (value < 0) {
        neg = 1;
        if (value < 0) {
            value = -value;
        }
        value = (s16)(value - 1);
    }
    if (value < 10000) {
        cnt = 0;
        div = 1000;
        for (i = 4; i > 0; i--) {
            digits[i - 1] = value / div;
            value = (s16)(value % div);
            if (digits[i - 1] != 0 && cnt == 0) {
                cnt = (u8)i;
            }
            if (digits[i - 1] == 0 && i == 1 && cnt == 0) {
                cnt = 1;
            }
            div /= 10;
        }
    } else {
        cnt = 1;
    }
    id = 0x2C;
    for (k = 0; k < 4; k++) {
        if (sub_02058e64(id) == 0) {
            break;
        }
        id += 5;
    }
    if (half == 0) {
        x -= (cnt - 1) * 10;
    } else {
        x -= (cnt - 1) * 5;
    }
    cur = id;
    if (value < 10000) {
        kind = neg ? 0x22 : 0x20;
        if (cnt > 0) {
            p = &digits[cnt];
            do {
                sub_02058b9c(kind, x, y, 0xF, 0, cur);
                sub_02058eb8(cur);
                sub_020590cc(cur, p[-1]);
                sub_02059024(cur, 0);
                sub_02059074(cur, 10);
                x += 10;
                cur++;
                p--;
                cnt--;
            } while (cnt > 0);
        }
    } else {
        value -= 10000;
        sub_02058b9c(data_022547E8[value], x, y, data_0225487C[value], 0, id);
        sub_02058eb8(id);
        if (data_02254832[value] >= 0) {
            Battle_AddPair(data_02254832[value], 0);
        }
    }
    return id;
}

/* 0x0222CB8C */
void func_ov02_0222CB8C(TextTemplate *src, TextObj *dst) {
    dst->unk4 = src->unk8;
    dst->unkA = src->unkE;
    dst->unkC = src->unk10;
    dst->unk12 = src->unk16;
    dst->unk14 = src->unk18;
    dst->unk1C = src->unk20;
    dst->unk20 = src->unk24;
    dst->unk0 = src->unk4;
}

/* 0x0222CBD0: open the battle message window (kind 0x47 = string id `arg`, else message `kind`).
   0x0203C5E8 expands the message text it is given (ROM: r0 goes straight from one call into the next).
   Matches only with the alignment on Battle.unk4E94, which is a guess: see the comment there. The same plain C also
   matches this function's twin in Digimon World DS. */
void func_ov02_0222CBD0(u8 kind, u16 arg) {
    u16 spr;
    Battle *battle;
    void *text;
    TextObj *obj;

    sub_0204b62c(1, 0, 0);
    sub_0204a8e0(1, 0, 2, 0x20, 4, 0);
    if (kind == 0x47) {
        text = sub_0203d77c(arg);
    } else {
        sub_0203d354(0);
        text = sub_0203c5e8(sub_0203d40c(kind));
    }
    battle = g_Battle;
    obj = &battle->unk4E94[0];
    sub_02051bc4(obj);
    obj->unk4 = 1;
    obj->unkA = 0xFFFF;
    obj->unkC = 2;
    obj->unk12 = 0xE;
    obj->unk14 = 4;
    obj->unk1C = -1;
    obj->unk20 = -1;
    battle->unk4E94[0].unk0 = 0x84;
    sub_02051330(obj);
    sub_02052a0c(obj, text, 0, 9999);
    sub_02052474(9, 2, obj);
    if (kind <= 8 || kind == 0x13) {
        spr = 0x48;
    } else {
        spr = 0x46;
    }
    sub_02058b9c(spr, 0x80, 0x28, 0xF, 0, 0x2B);
    sub_02058eb8(0x2B);
    sub_02059024(0x2B, 2);
    g_Battle->unk4E8D = 1;
}

/* 0x0222CD38 */
void func_ov02_0222CD38(void) {
    sub_0204a8e0(1, 0, 2, 0x20, 4, 0);
    sub_02051bc4(&g_Battle->unk4E94[0]);
    sub_02058dcc(0x2B);
    g_Battle->unk4E8D = 0;
}

/* 0x0222CD9C: count down every used pair slot; when one reaches 0, fire it and free the slot */
void Battle_TickPairs(void) {
    s32 i;
    BattlePair *pair = g_Battle->pairs;
    for (i = 0; i < 10; i++) {
        if (pair->a != -1) {
            if (pair->b != 0) {
                pair->b--;
            } else {
                sub_0204bfa4(pair->a);
                pair->a = -1;
            }
        }
        pair++;
    }
}

/* 0x0222CDF8: store (a, b) in the first free pair slot; FALSE if all 10 are used */
BOOL Battle_AddPair(s16 a, u16 b) {
    s32 i;
    BattlePair *pair = g_Battle->pairs;
    for (i = 0; i < 10; i++) {
        if (pair->a == -1) {
            pair->a = a;
            pair->b = b;
            return TRUE;
        }
        pair++;
    }
    return FALSE;
}

/* 0x0222CE4C: per-frame update of the six battle units' sprites (slide-in movement, flag handling) */
void func_ov02_0222CE4C(void) {
    s32 i;
    TurnCard *unit;

    sub_020592d4();
    for (i = 0; i < 6; i++) {
        if (i == 0) {
            unit = &data_02256B68;
        } else if (i < 6) {
            unit = (TurnCard *)((u8 *)data_02256D88 + (i - 1) * 0x220);
        }
        if (unit->flags & 0x20) {
            if (sub_02059778(unit->byte1) == 0) {
                sub_020597a4(unit->byte1);
            }
            unit->flags &= ~0x20;
        }
        if (unit->flags & 1) {
            if (unit->flags & 2) {
                if (unit->unk1CE != 0) {
                    unit->unk1CE = unit->unk1CE - 1;
                } else {
                    if (unit->unk1CC != 0) {
                        unit->pt[0].x.w += unit->unk218;
                        unit->pt[0].y.w += unit->unk21C;
                        sub_02058f3c(unit->byte5, unit->pt[0].x.h.hi, unit->pt[0].y.h.hi);
                        unit->pt[2].x.w += unit->unk218;
                        unit->pt[2].y.w += unit->unk21C;
                        unit->pt[4].x.w += unit->unk218;
                        unit->pt[4].y.w += unit->unk21C;
                        if (unit->byte6 != 0xFF) {
                            unit->pt[5].x.w += unit->unk218;
                            unit->pt[5].y.w += unit->unk21C;
                            sub_02058f3c(unit->byte6, unit->pt[5].x.h.hi, unit->pt[5].y.h.hi);
                        }
                        unit->pt[6].x.w += unit->unk218;
                        unit->pt[6].y.w += unit->unk21C;
                        sub_02058f3c(unit->byte7, unit->pt[6].x.h.hi, unit->pt[6].y.h.hi);
                        if (i < 6) {
                            unit->pt[8].x.w += unit->unk218;
                            unit->pt[8].y.w += unit->unk21C;
                        }
                        if (i == 0) {
                            unit->pt[1].x.w += unit->unk218;
                            unit->pt[1].y.w += unit->unk21C;
                            unit->pt[3].x.w += unit->unk218;
                            unit->pt[3].y.w += unit->unk21C;
                            unit->pt[7].x.w += unit->unk218;
                            unit->pt[7].y.w += unit->unk21C;
                            sub_02058f3c(4, unit->pt[7].x.h.hi - 0x18, unit->pt[7].y.h.hi + 8);
                        }
                        unit->unk1CC = unit->unk1CC - 1;
                        if (unit->unk1CC == 0) {
                            unit->flags &= ~0xA;
                            if (unit->flags & 4) {
                                if (i == 0) {
                                    func_ov02_0222E09C();
                                } else if (i < 6) {
                                    func_ov02_0222E108(i - 1);
                                }
                            }
                        }
                    }
                }
            }
            if (unit->flags & 1) {
                if (i == 0) {
                    if (sub_02059778(unit->byte1) == 1 || data_02256AC1 != 0) {
                        func_ov02_0222D5AC(data_02256AC1);
                    }
                } else if (i < 6) {
                    if (sub_02059778(unit->byte1) == 1 || data_02256AC1 != 0) {
                        func_ov02_0222D690(i - 1, data_02256AC1);
                    }
                }
                if ((unit->flags & 0x10) == 0) {
                    sub_02053444(&unit->obj84, unit->pt[2].x.h.hi, unit->pt[2].y.h.hi);
                    if (unit->byte1 <= 5) {
                        sub_02053444(&unit->obj128, unit->pt[4].x.h.hi, unit->pt[4].y.h.hi);
                    }
                    if ((unit->flags & 8) == 0) {
                        sub_0203d14c(unit->unk8, unit->pt[8].x, unit->pt[8].y);
                    }
                    if (i == 0 && unit->byte1 <= 5) {
                        sub_020527d8(&unit->obj0C[0], unit->pt[1].x.h.hi, unit->pt[1].y.h.hi);
                        sub_020527d8(&unit->obj0C[1], unit->pt[3].x.h.hi, unit->pt[3].y.h.hi);
                    }
                    if (i == 0 && (unit->flags & 8) == 0) {
                        sub_020527d8(&unit->obj0C[2], unit->pt[7].x.h.hi, unit->pt[7].y.h.hi);
                    }
                } else {
                    unit->flags &= ~0x10;
                }
            }
        }
    }
    data_02256AC1 = 0;
}

/* 0x0222D24C */
void func_ov02_0222D24C(void) {
    s32 i;
    TurnCard *unit;
    ObjA4 *o;
    u8 *info;

    sub_0205967c();
    for (i = 0; i < 6; i++) {
        if (i == 0) {
            unit = &data_02256B68;
        } else if (i < 6) {
            unit = (TurnCard *)((u8 *)data_02256D88 + (i - 1) * 0x220);
        }
        unit->flags = 0;
        if (i > 0) {
            unit->obj84.unk0 = 0;
            unit->obj84.unk1 = 4;
            unit->obj84.unk2 = 0xFFFF;
            unit->obj84.unk4 = 1;
            unit->obj84.unk6 = 4;
            unit->obj84.unk5 = unit->obj84.unk8 = unit->obj84.unkC = 0;
            unit->obj84.unk10 = 1;
            unit->obj84.unk14 = unit->obj84.unk16 = 0;
            if (i == 0 || i >= 6) {
                sub_02052ec8(&unit->obj84);
            } else {
                sub_02052f98(&unit->obj84);
            }
            o = &unit->obj128;
            o->unk0 = 1;
            o->unk1 = 4;
            o->unk2 = 0xFFFF;
            o->unk4 = 1;
            o->unk6 = 4;
            o->unk5 = o->unk8 = o->unkC = 0;
            o->unk10 = 1;
            o->unk14 = o->unk16 = 0;
            if (i == 0 || i >= 6) {
                sub_02052ec8(o);
            } else {
                sub_02052f98(o);
            }
        }
        if (i == 0) {
            info = sub_0204f2c8(4);
            unit->obj0C[0].unk4 = 4;
            unit->obj0C[0].unk6 = 0;
            unit->obj0C[0].unkA = 0xFFFF;
            unit->obj0C[0].unkC = 4;
            unit->obj0C[0].unk12 = (*(u16 *)(info + 0xE) * 10 + 8) / 8;
            unit->obj0C[0].unk14 = 1;
            unit->obj0C[0].unk1C = unit->obj0C[0].unk20 = -1;
            unit->obj0C[0].unk24 = unit->obj0C[0].unk26 = 0;
            unit->obj0C[0].unk0 = 2;
            sub_02051330(&unit->obj0C[0]);
            unit->obj0C[1].unk4 = 4;
            unit->obj0C[1].unk6 = 0;
            unit->obj0C[1].unkA = 0xFFFF;
            unit->obj0C[1].unkC = 4;
            unit->obj0C[1].unk12 = (*(u16 *)(info + 0xE) * 10 + 8) / 8;
            unit->obj0C[1].unk14 = 1;
            unit->obj0C[1].unk1C = unit->obj0C[1].unk20 = -1;
            unit->obj0C[1].unk24 = unit->obj0C[1].unk26 = 0;
            unit->obj0C[1].unk0 = 2;
            sub_02051330(&unit->obj0C[1]);
            info = sub_0204f2c8(5);
            unit->obj0C[2].unk4 = 4;
            unit->obj0C[2].unk6 = 0;
            unit->obj0C[2].unkA = 0xFFFF;
            unit->obj0C[2].unkC = 5;
            unit->obj0C[2].unk12 = (*(u16 *)(info + 0xE) * 2 + 8) / 8;
            unit->obj0C[2].unk14 = 1;
            unit->obj0C[2].unk1C = unit->obj0C[2].unk20 = -1;
            unit->obj0C[2].unk24 = unit->obj0C[2].unk26 = 0;
            unit->obj0C[2].unk0 = 2;
            sub_02051330(&unit->obj0C[2]);
        }
    }
}

/* 0x0222D4D8. The unit pointer must be built from a byte offset ((i - 1) * 0x220): array indexing gives mla,
   the byte form lets CW strength-reduce i * 0x220 like the original. */
void func_ov02_0222D4D8(void) {
    s32 i;
    TurnCard *unit;
    sub_02059724();
    for (i = 0; i < 6; i++) {
        if (i == 0) {
            unit = &data_02256B68;
        } else if (i < 6) {
            unit = (TurnCard *)((u8 *)data_02256D88 + (i - 1) * 0x220);
        }
        if (i > 0) {
            sub_0205335c(&unit->obj84);
            sub_0205335c(&unit->obj128);
        }
        if (i == 0) {
            sub_02051bc4(&unit->obj0C[0]);
            sub_02051bc4(&unit->obj0C[1]);
            sub_02051bc4(&unit->obj0C[2]);
        }
    }
}

/* 0x0222D55C: like BattleUnit_SetByte1 (0x0222D58C) but for the unit embedded in g_Ov02State */
void BattleUnit0_SetByte1(s8 value) {
    data_02256B68.byte1 = value;
    data_02256B68.byte6 = 0xFF;
}

/* 0x0222D574 */
s32 BattleUnit_GetByte1(u8 idx) {
    TurnCard *unit = &data_02256D88[idx];
    return unit->byte1;
}

/* 0x0222D58C */
void func_ov02_0222D58C(u8 idx, s8 val)
{
    TurnCard *e = &data_02256D88[idx];
    e->byte1 = val;
    e->byte6 = 0xFF;
}

/* 0x0222D5AC: unit0 version of 0x0222D690 */
void func_ov02_0222D5AC(s32 keepPos) {
    TurnCard *unit = &data_02256B68;
    BattleSlotInfo *info = sub_02059750(data_02256B68.byte1);
    u8 v;
    if (keepPos == 0) {
        unit->obj84.unk8 = info->unk4;
        sub_0205353c(&unit->obj84);
        if (unit->byte1 <= 5) {
            unit->obj128.unk8 = info->unkA;
            sub_0205353c(&unit->obj128);
        }
        unit->flags |= 0x10;
    }
    if (unit->byte1 <= 5) {
        v = ((DigimonData *)sub_02032ae4(info->unk14))->unk1A;
    } else if (IsLocalBattle()) {
        v = ((EnemyData *)sub_02032c38(info->unk14))->unk3;
    } else {
        v = ((DigimonData *)sub_02053e6c(info->unk14))->unk1A;
    }
    if (info->unk10 == 0xFF || info->unk10 == 5) {
        sub_020590cc(unit->byte6, v);
    } else {
        sub_020590cc(unit->byte6, info->unk10 + 9);
    }
}

/* 0x0222D690 */
void func_ov02_0222D690(u8 idx, s32 keepPos) {
    TurnCard *unit = &data_02256D88[idx];
    BattleSlotInfo *info = sub_02059750(unit->byte1);
    u8 v;
    if (keepPos == 0) {
        unit->obj84.unk8 = info->unk4;
        sub_0205353c(&unit->obj84);
        if (unit->byte1 <= 5) {
            unit->obj128.unk8 = info->unkA;
            sub_0205353c(&unit->obj128);
        }
        unit->flags |= 0x10;
    }
    if (unit->byte1 <= 5) {
        v = ((DigimonData *)sub_02032ae4(info->unk14))->unk1A;
    } else if (IsLocalBattle()) {
        v = ((EnemyData *)sub_02032c38(info->unk14))->unk3;
    } else {
        v = ((DigimonData *)sub_02053e6c(info->unk14))->unk1A;
    }
    if (info->unk10 == 0xFF || info->unk10 == 5) {
        sub_020590cc(unit->byte6, v);
    } else {
        sub_020590cc(unit->byte6, info->unk10 + 9);
    }
}

/* 0x0222D774: initialise unit 0 (the active party member) sprites: name label, HP/MP numbers, icons */
void func_ov02_0222D774(s32 a, s32 b) {
    BOOL enemy;
    u16 nameId;
    s32 id;
    BattleSlotInfo *info;
    TurnCard *unit = &data_02256B68;
    u16 *names;
    u16 *p;
    u8 icon;
    u16 buf2[6];
    s32 i;
    u16 buf1[6];
    u8 *d;

    info = sub_02059750(data_02256B68.byte1);
    data_02256B68.state = 1;
    data_02256B68.flags = 0;
    sub_02059888(unit, a, b);
    data_02256B68.byte5 = 1;
    if (data_02256B68.byte5 != 0xFF) {
        sub_02058dcc(unit->byte5);
    }
    if (unit->byte1 <= 5) {
        id = 0x28;
        d = sub_02032ae4(info->unk14);
        names = sub_0203d76c(info->unk14);
        p = names;
        nameId = sub_020306ec(*(s32 *)(d + 4));
        icon = d[0x1A];
        enemy = 0;
    } else {
        BOOL f = (sub_0205487c() & 0x40) == 0;
        if (f) {
            id = 0x2A;
            enemy = 1;
            d = sub_02032c38(info->unk14);
            names = sub_0203d720(info->unk14);
            p = names;
            nameId = sub_020306ec(*(u16 *)d);
            icon = d[3];
        } else {
            id = 0x2A;
            enemy = 1;
            d = sub_02053e6c(info->unk14);
            names = (u16 *)(d + 8);
            p = names;
            nameId = sub_020306ec(*(s32 *)(d + 4));
            icon = d[0x1A];
        }
    }
    sub_02058b9c(id, unit->pt[0].x.h.hi, unit->pt[0].y.h.hi, 2, 0, unit->byte5);
    sub_02058eb8(unit->byte5);
    sub_02059074(unit->byte5, 10);
    if (unit->byte1 <= 5) {
        sub_0203d86c(info->unk4, 4, buf1, 0);
        buf1[5] = 0;
        buf1[4] = 0;
        sub_0203d86c(info->unk6, 4, buf2, 0);
        unit->pt[1].x.h.hi = unit->pt[0].x.h.hi + 0x35;
        unit->pt[1].y.h.hi = unit->pt[0].y.h.hi - 0x17;
        sub_02052e94(&unit->obj0C[0], buf1);
        sub_02052648(&unit->obj0C[0], unit->pt[1].x.h.hi, unit->pt[1].y.h.hi);
    }
    if (enemy == 1) {
        unit->flags |= 0x80;
    }
    sub_020597b8(unit, 4);
    if (unit->byte1 <= 5) {
        unit->pt[2].x.h.hi = unit->pt[0].x.h.hi + 0x40;
        unit->pt[2].y.h.hi = unit->pt[0].y.h.hi - 0x20;
    } else {
        unit->pt[2].x.h.hi = unit->pt[0].x.h.hi + 0x40;
        unit->pt[2].y.h.hi = unit->pt[0].y.h.hi - 0x18;
    }
    unit->obj84.unk8 = info->unk4;
    unit->obj84.unkC = info->unk6;
    unit->obj84.unk10 = info->unk6;
    unit->obj84.x = unit->pt[2].x.h.hi;
    unit->obj84.y = unit->pt[2].y.h.hi;
    sub_0205353c(&unit->obj84);
    if (unit->byte1 <= 5) {
        sub_0203d86c(info->unkA, 4, buf1, 0);
        buf1[5] = 0;
        buf1[4] = 0;
        sub_0203d86c(info->unkC, 4, buf2, 0);
        unit->pt[3].x.h.hi = unit->pt[0].x.h.hi + 0x35;
        unit->pt[3].y.h.hi = unit->pt[0].y.h.hi - 7;
        sub_02052e94(&unit->obj0C[1], buf1);
        sub_02052648(&unit->obj0C[1], unit->pt[3].x.h.hi, unit->pt[3].y.h.hi);
        unit->pt[4].x.h.hi = unit->pt[0].x.h.hi + 0x40;
        unit->pt[4].y.h.hi = unit->pt[0].y.h.hi - 0x10;
        unit->obj128.unk8 = info->unkA;
        unit->obj128.unkC = info->unkC;
        unit->obj128.unk10 = info->unkC;
        unit->obj128.x = unit->pt[4].x.h.hi;
        unit->obj128.y = unit->pt[4].y.h.hi;
        sub_0205353c(&unit->obj128);
    }
    unit->byte6 = 3;
    unit->pt[5].x.h.hi = unit->pt[0].x.h.hi;
    unit->pt[5].y.h.hi = unit->pt[0].y.h.hi - 0x10;
    sub_02058b9c(0x93, unit->pt[5].x.h.hi, unit->pt[5].y.h.hi, 4, 0, unit->byte6);
    sub_02058eb8(unit->byte6);
    if (info->unk10 == 0xFF || info->unk10 == 5) {
        sub_020590cc(unit->byte6, icon);
    } else {
        sub_020590cc(unit->byte6, info->unk10 + 9);
    }
    sub_02059074(unit->byte6, 10);
    unit->byte7 = 2;
    unit->pt[6].x.h.hi = unit->pt[0].x.h.hi + 0x10;
    unit->pt[6].y.h.hi = unit->pt[0].y.h.hi - 0x20;
    sub_02058b9c(nameId, unit->pt[6].x.h.hi, unit->pt[6].y.h.hi, 5, 0, unit->byte7);
    sub_02058eb8(unit->byte7);
    sub_02059074(unit->byte7, 10);
    sub_0203d86c(info->level, 2, buf1, 0);
    unit->pt[7].x.h.hi = unit->pt[0].x.h.hi + 8;
    unit->pt[7].y.h.hi = unit->pt[0].y.h.hi + 4;
    sub_02052e94(&unit->obj0C[2], buf1);
    sub_02052648(&unit->obj0C[2], unit->pt[7].x.h.hi, unit->pt[7].y.h.hi);
    sub_02058b9c(0x1EF, unit->pt[7].x.h.hi - 0x18, unit->pt[7].y.h.hi + 8, 4, 0, 4);
    sub_02058eb8(4);
    sub_02059074(4, 10);
    i = 0;
    do {
        u16 c = *p;
        p++;
        if (c == 0xFFFF) {
            break;
        }
        i++;
    } while (i < 8);
    unit->pt[8].x.h.hi = unit->pt[0].x.h.hi + 0x18;
    unit->pt[8].y.h.hi = unit->pt[0].y.h.hi;
    unit->unk8 = sub_0203c984(names, unit->pt[8].x.h.hi, unit->pt[8].y.h.hi, 0, 0, 0, 1, 0);
    unit->pt[8].x.h.hi = unit->pt[0].x.h.hi + 0x54 - sub_0203d20c(unit->unk8);
    sub_0203d14c(unit->unk8, unit->pt[8].x, unit->pt[8].y);
    unit->flags |= 0x11;
}

/* 0x0222DCE0: initialise a battle unit's HP/MP gauge sprites and name label */
void func_ov02_0222DCE0(u8 idx, s16 a, s16 b) {
    u16 nameId;
    s32 id;
    BattleSlotInfo *info;
    TurnCard *unit = &data_02256D88[idx];
    u16 *p;
    u8 icon;
    u16 *names;
    u8 *d;
    s32 i;
    s32 id5;

    info = sub_02059750(unit->byte1);
    unit->state = 1;
    unit->flags = 0;
    sub_02059888(unit, a, b);
    id5 = idx + 0x81;
    unit->byte5 = id5;
    if ((id5 & 0xFF) != 0xFF) {
        sub_02058dcc(id5 & 0xFF);
    }
    if (unit->byte1 <= 5) {
        id = 0x2C;
        d = sub_02032ae4(info->unk14);
        names = sub_0203d76c(info->unk14);
        p = names;
        nameId = sub_020306ec(*(s32 *)(d + 4));
        icon = d[0x1A];
    } else {
        BOOL f = (sub_0205487c() & 0x40) == 0;
        if (f) {
            id = 0x2E;
            d = sub_02032c38(info->unk14);
            names = sub_0203d720(info->unk14);
            p = names;
            nameId = sub_020306ec(*(u16 *)d);
            icon = d[3];
        } else {
            id = 0x2E;
            d = sub_02053e6c(info->unk14);
            names = (u16 *)(d + 8);
            p = names;
            nameId = sub_020306ec(*(s32 *)(d + 4));
            icon = d[0x1A];
        }
    }
    sub_02058c64(id, unit->pt[0].x.h.hi, unit->pt[0].y.h.hi, 7, 0, unit->byte5);
    sub_02058eb8(unit->byte5);
    sub_0207bbcc(unit->byte5 - 0x80, 8);
    if (unit->byte1 <= 5) {
        unit->pt[2].x.h.hi = unit->pt[0].x.h.hi + 0x40;
        unit->pt[2].y.h.hi = unit->pt[0].y.h.hi - 0x20;
    } else {
        unit->pt[2].x.h.hi = unit->pt[0].x.h.hi + 0x40;
        unit->pt[2].y.h.hi = unit->pt[0].y.h.hi - 0x18;
    }
    unit->obj84.unk8 = info->unk4;
    unit->obj84.unkC = info->unk6;
    unit->obj84.unk10 = info->unk6;
    unit->obj84.x = unit->pt[2].x.h.hi;
    unit->obj84.y = unit->pt[2].y.h.hi;
    sub_0205353c(&unit->obj84);
    if (unit->byte1 <= 5) {
        unit->pt[4].x.h.hi = unit->pt[0].x.h.hi + 0x40;
        unit->pt[4].y.h.hi = unit->pt[0].y.h.hi - 0x18;
        unit->obj128.unk8 = info->unkA;
        unit->obj128.unkC = info->unkC;
        unit->obj128.unk10 = info->unkC;
        unit->obj128.x = unit->pt[4].x.h.hi;
        unit->obj128.y = unit->pt[4].y.h.hi;
        sub_0205353c(&unit->obj128);
    }
    unit->byte6 = idx + 0x8B;
    unit->pt[5].x.h.hi = unit->pt[0].x.h.hi;
    unit->pt[5].y.h.hi = unit->pt[0].y.h.hi - 0x10;
    sub_02058c64(0x93, unit->pt[5].x.h.hi, unit->pt[5].y.h.hi, 9, 0, unit->byte6);
    sub_02058eb8(unit->byte6);
    if (info->unk10 == 0xFF || info->unk10 == 5) {
        sub_020590cc(unit->byte6, icon);
    } else {
        sub_020590cc(unit->byte6, info->unk10 + 9);
    }
    unit->byte7 = idx + 0x86;
    unit->pt[6].x.h.hi = unit->pt[0].x.h.hi + 0x10;
    unit->pt[6].y.h.hi = unit->pt[0].y.h.hi - 0x20;
    sub_02058c64(nameId, unit->pt[6].x.h.hi, unit->pt[6].y.h.hi, idx + 10, 0, unit->byte7);
    sub_02058eb8(unit->byte7);
    i = 0;
    do {
        u16 c = *p;
        p++;
        if (c == 0xFFFF) {
            break;
        }
        i++;
    } while (i < 8);
    unit->pt[8].x.h.hi = unit->pt[0].x.h.hi + 0x20;
    unit->pt[8].y.h.hi = unit->pt[0].y.h.hi - 0x10;
    unit->unk8 = sub_0203cc88(names, unit->pt[8].x.h.hi, unit->pt[8].y.h.hi, 0, 0, 0, 1, 1);
    unit->pt[8].x.h.hi = unit->pt[0].x.h.hi + 0x5E - sub_0203d20c(unit->unk8);
    sub_0203d14c(unit->unk8, unit->pt[8].x, unit->pt[8].y);
    unit->flags = 0x11;
}

/* 0x0222E09C: unit0 version of 0x0222E108 */
void func_ov02_0222E09C(void) {
    TurnCard *unit = &data_02256B68;
    if (!(data_02256B68.flags & 1)) {
        return;
    }
    sub_02058dcc(4);
    sub_02058dcc(unit->byte7);
    sub_02058dcc(unit->byte6);
    sub_02058dcc(unit->byte5);
    sub_0203d174(unit->unk8);
    sub_02059860(unit);
    unit->byte5 = 0xFF;
    unit->byte6 = 0xFF;
    unit->flags &= ~1;
}

/* 0x0222E108 */
void func_ov02_0222E108(u8 idx) {
    TurnCard *unit = &data_02256D88[idx];
    if (!(data_02256D88[idx].flags & 1)) {
        return;
    }
    sub_02058dcc(unit->byte7);
    sub_02058dcc(unit->byte6);
    sub_02058dcc(unit->byte5);
    sub_0203d1c0(unit->unk8);
    unit->flags &= ~1;
}

/* 0x0222E15C */
void func_ov02_0222E15C(s32 mode, Split32 x, Split32 y, u16 a, u16 b) {
    TurnCard *unit = &data_02256B68;
    data_02256B68.unk218 = x.w;
    data_02256B68.unk21C = y.w;
    data_02256B68.unk1CC = a;
    data_02256B68.unk1CE = b;
    data_02256B68.bits.b1 = 1;
    if (mode == 1) {
        unit->bits.b2 = 1;
    } else if (mode == 2) {
        unit->bits.b3 = 1;
    }
}

/* 0x0222E1E0 (function index splits it at 0x0222E1E4 because of the arg-spill push) */
void func_ov02_0222E1E0(s32 mode, u8 idx, Split32 x, Split32 y, u16 a, u16 b) {
    TurnCard *unit = &data_02256D88[idx];
    unit->unk218 = x.w;
    unit->unk21C = y.w;
    unit->unk1CC = a;
    unit->unk1CE = b;
    data_02256D88[idx].flags |= 2;
    if (mode == 1) {
        unit->flags |= 4;
    }
}

/* 0x0222E248 */
s32 func_ov02_0222E248(u8 idx)
{
    return (data_02256D88[idx].flags & 2) == 0;
}

/* 0x0222E26C */
void func_ov02_0222E26C(u8 idx, u16 x, u16 y) {
    TurnCard *unit = &data_02256D88[idx];
    sub_02058ffc(unit->byte5, x, y);
}

/* 0x0222E28C: refresh a fighter's HP/MP display slot (variant of 0x0222E4C0 that also handles KO) */
void func_ov02_0222E28C(s8 idx, u8 mode) {
    BattleUnit *f;
    UnitCore *core;
    BattleSlotInfo *info;
    SlotStat *st;
    s32 i;

    info = sub_02059750(idx);
    f = &g_Battle->units[idx];
    st = &data_02256AD8[idx];
    core = &f->core;

    if (sub_02055ca0(core->species) >= 2) {
        s32 sp = sub_02055d18(core->species);
        idx = 6;
        f = &g_Battle->units[6];
        for (i = 6; i <= 11; i++) {
            if (f->core.species == sp) {
                break;
            }
            f++;
            idx++;
        }
        if (i == 12) {
            return;
        }
        st = &data_02256AD8[idx];
        core = &f->core;
    }
    info->unk11 = info->unk10;
    info->unk10 = st->status;
    if (info->unk10 == 2) {
        info->unk10 = 0xFF;
        core->hp = st->hp = 0;
        info->unk2 = 0;
    }
    if (st->hp > 0 && mode == 2) {
        return;
    }
    if (st->hp < 0) {
        st->hp = 0;
    }
    if (st->hp > core->maxHp) {
        st->hp = core->maxHp;
    }
    if (st->mp < 0) {
        st->mp = 0;
    }
    if (st->mp > core->maxMp) {
        st->mp = core->maxMp;
    }
    if (st->hp != info->unk2) {
        info->unk0 = info->unk2;
        info->unk4 = info->unk2;
        info->unk2 = st->hp;
        info->unk6 = core->maxHp;
    }
    if (st->mp != info->unk8) {
        info->unkA = info->unk8;
        info->unk8 = st->mp;
        info->unkC = core->maxMp;
    }
    info->level = core->level;
    info->unk14 = f->unk4;
    if (info->unk4 == info->unk2) {
        info->hpFrames = 0;
    } else {
        info->hpFrames = 30;
        info->hpPos.w = 0;
        info->hpPos.h.hi = info->unk4;
        info->hpStep.h.hi = info->unk2 - info->unk4;
        info->hpStep.w = info->hpStep.w / info->hpFrames;
    }
    if (info->unkA == info->unk8) {
        info->mpFrames = 0;
    } else {
        info->mpFrames = 30;
        info->mpPos.w = 0;
        info->mpPos.h.hi = info->unkA;
        info->mpStep.h.hi = info->unk8 - info->unkA;
        info->mpStep.w = info->mpStep.w / info->mpFrames;
    }
}

/* 0x0222E4C0: push a fighter's new HP into its display slot and start the HP/MP bar animations. delta is not used, but
   the three calls in 0223DDC4 hand it over */
void func_ov02_0222E4C0(s8 idx, u8 keepStatus, s32 delta) {
    BattleUnit *f;
    UnitCore *core;
    BattleSlotInfo *info;
    SlotStat *st;
    s32 i;

    info = sub_02059750(idx);
    f = &g_Battle->units[idx];
    st = &data_02256AD8[idx];
    core = &f->core;

    if (sub_02055ca0(core->species) >= 2) {
        s32 sp = sub_02055d18(core->species);
        idx = 6;
        f = &g_Battle->units[6];
        for (i = 6; i <= 11; i++) {
            if (f->core.species == sp) {
                break;
            }
            f++;
            idx++;
        }
        if (i == 12) {
            return;
        }
        st = &data_02256AD8[idx];
        core = &f->core;
    }
    if (g_Battle->slotInit[idx] == 0) {
        info->unk0 = info->unk2;
        info->unk4 = st->hp;
        g_Battle->slotInit[idx] = 1;
    }
    info->unk2 = st->hp;
    info->unk6 = core->maxHp;
    if (info->unk2 < 0) {
        info->unk2 = 0;
    }
    if (core->maxHp < info->unk2) {
        info->unk2 = core->maxHp;
    }
    info->unkA = info->unk8;
    info->unk8 = st->mp;
    info->unkC = core->maxMp;
    if (keepStatus == 0) {
        info->unk11 = info->unk10;
        info->unk10 = st->status;
        if (info->unk10 == 2) {
            info->unk10 = 0xFF;
        }
    }
    info->level = core->level;
    info->unk14 = f->unk4;
    if (info->unk4 == info->unk2) {
        info->hpFrames = 0;
    } else {
        info->hpFrames = 30;
        info->hpPos.w = 0;
        info->hpPos.h.hi = info->unk4;
        info->hpStep.h.hi = info->unk2 - info->unk4;
        info->hpStep.w = info->hpStep.w / info->hpFrames;
    }
    if (info->unkA == info->unk8) {
        info->mpFrames = 0;
    } else {
        info->mpFrames = 30;
        info->mpPos.w = 0;
        info->mpPos.h.hi = info->unkA;
        info->mpStep.h.hi = info->unk8 - info->unkA;
        info->mpStep.w = info->mpStep.w / info->mpFrames;
    }
}

/* 0x0222E6D0: add delta to a fighter's displayed MP and start the HP/MP bar animations */
void func_ov02_0222E6D0(s8 idx, u8 keepStatus, s32 delta) {
    BattleUnit *f;
    UnitCore *core;
    BattleSlotInfo *info;
    SlotStat *st;
    s32 i;

    info = sub_02059750(idx);
    f = &g_Battle->units[idx];
    st = &data_02256AD8[idx];
    core = &f->core;

    if (sub_02055ca0(core->species) >= 2) {
        s32 sp = sub_02055d18(core->species);
        idx = 6;
        f = &g_Battle->units[6];
        for (i = 6; i <= 11; i++) {
            if (f->core.species == sp) {
                break;
            }
            f++;
            idx++;
        }
        if (i == 12) {
            return;
        }
        st = &data_02256AD8[idx];
        core = &f->core;
    }
    if (g_Battle->slotInit[idx] == 0) {
        info->unkA = info->unk8;
        g_Battle->slotInit[idx] = 1;
    }
    info->unk8 += delta;
    info->unkC = core->maxMp;
    if (info->unk8 < 0) {
        info->unk8 = 0;
    }
    if (core->maxMp < info->unk8) {
        info->unk8 = core->maxMp;
    }
    if (keepStatus == 0) {
        info->unk11 = info->unk10;
        info->unk10 = st->status;
        if (info->unk10 == 2) {
            info->unk10 = 0xFF;
        }
    }
    info->level = core->level;
    info->unk14 = f->unk4;
    if (info->unk4 == info->unk2) {
        info->hpFrames = 0;
    } else {
        info->hpFrames = 30;
        info->hpPos.w = 0;
        info->hpPos.h.hi = info->unk4;
        info->hpStep.h.hi = info->unk2 - info->unk4;
        info->hpStep.w = info->hpStep.w / info->hpFrames;
    }
    if (info->unkA == info->unk8) {
        info->mpFrames = 0;
    } else {
        info->mpFrames = 30;
        info->mpPos.w = 0;
        info->mpPos.h.hi = info->unkA;
        info->mpStep.h.hi = info->unk8 - info->unkA;
        info->mpStep.w = info->mpStep.w / info->mpFrames;
    }
}

/* 0x0222E8C8: create the status panels for the player side's front row */
void func_ov02_0222E8C8(void) {
    s32 i;
    for (i = 0; i < 3; i++) {
        BattlePanel *panel;
        u8 *info;
        if (g_Battle->formation[0][i] == -1) {
            return;
        }
        panel = &g_Battle->panels[i];
        info = sub_0204f2c8(4);
        panel->objs[1].unk4 = 3;
        panel->objs[1].unk6 = 0;
        panel->objs[1].unkA = 0xFFFF;
        panel->objs[1].unkC = 4;
        panel->objs[1].unk12 = (*(u16 *)(info + 0xE) * 9 + 8) / 8;
        panel->objs[1].unk14 = 1;
        panel->objs[1].unk20 = -1;
        panel->objs[1].unk1C = -1;
        panel->objs[1].unk24 = panel->objs[1].unk26 = 0;
        panel->objs[1].unk0 = 3;
        sub_02051330(&panel->objs[1]);
        panel->objs[2].unk4 = 3;
        panel->objs[2].unk6 = 0;
        panel->objs[2].unkA = 0xFFFF;
        panel->objs[2].unkC = 4;
        panel->objs[2].unk12 = (*(u16 *)(info + 0xE) * 9 + 8) / 8;
        panel->objs[2].unk14 = 1;
        panel->objs[2].unk20 = -1;
        panel->objs[2].unk1C = -1;
        panel->objs[2].unk24 = panel->objs[2].unk26 = 0;
        panel->objs[2].unk0 = 3;
        sub_02051330(&panel->objs[2]);
        info = sub_0204f2c8(5);
        panel->objs[3].unk4 = 3;
        panel->objs[3].unk6 = 0;
        panel->objs[3].unkA = 0xFFFF;
        panel->objs[3].unkC = 5;
        panel->objs[3].unk12 = (*(u16 *)(info + 0xE) * 2 + 8) / 8;
        panel->objs[3].unk14 = 1;
        panel->objs[3].unk20 = -1;
        panel->objs[3].unk1C = -1;
        panel->objs[3].unk24 = panel->objs[3].unk26 = 0;
        panel->objs[3].unk0 = 3;
        sub_02051330(&panel->objs[3]);
        func_ov02_0222EC78(panel);
        panel->flags |= 1;
    }
}

/* 0x0222EA80 */
void func_ov02_0222EA80(void) {
    s32 i;
    for (i = 0; i < 3; i++) {
        BattlePanel *panel = &g_Battle->panels[i];
        if (panel->flags & 1) {
            sub_02051bc4(&panel->objs[1]);
            sub_02051bc4(&panel->objs[2]);
            sub_02051bc4(&panel->objs[3]);
            sub_0205335c(&panel->obj150);
            sub_0205335c(&panel->objAC);
        }
    }
}

/* 0x0222EAEC: refresh the three status panels (HP/MP numbers or slide-in position) */
void func_ov02_0222EAEC(void) {
    s32 i;
    BattlePanel *panel = g_Battle->panels;
    for (i = 0; i < 3; i++) {
        if (panel->flags & 2) {
            BattleSlotInfo *info = sub_02059750(panel->slot);
            u8 *party = sub_02032ae4(info->unk14);
            if (info->unk10 == 0xFF || info->unk10 == 5 || info->unk10 == 2) {
                sub_020590cc(panel->unk8, party[0x1A]);
            } else {
                sub_020590cc(panel->unk8, info->unk10 + 9);
            }
            if (sub_02059778(panel->slot) == 1) {
                panel->objAC.unk8 = info->unk4;
                sub_0205353c(&panel->objAC);
                panel->obj150.unk8 = info->unkA;
                sub_0205353c(&panel->obj150);
                func_ov02_0222ED10(&panel->objs[1], info->unk4, info->unk6);
                sub_02052474((panel->x + 8) / 8, (panel->y + 0x20) / 8, &panel->objs[1]);
                func_ov02_0222ED10(&panel->objs[2], info->unkA, info->unkC);
                sub_02052474((panel->x + 0x40) / 8, (panel->y + 0x20) / 8, &panel->objs[2]);
            } else {
                sub_02053444(&panel->objAC, panel->x + 0x10, panel->y + 0x18);
                sub_02053444(&panel->obj150, panel->x + 0x48, panel->y + 0x18);
            }
        }
        panel++;
    }
}

/* 0x0222EC78: init the two ObjA4 sprites of a panel. */
void func_ov02_0222EC78(BattlePanel *panel) {
    ObjA4 *obj;
    panel->objAC.unk0 = 0;
    panel->objAC.unk1 = 4;
    panel->objAC.unk2 = 0xFFFF;
    panel->objAC.unk4 = 1;
    panel->objAC.unk6 = 4;
    panel->objAC.unk8 = panel->objAC.unkC = 0;
    panel->objAC.unk5 = 0;
    panel->objAC.unk10 = 1;
    panel->objAC.unk14 = panel->objAC.unk16 = 0;
    sub_02052f98(&panel->objAC);
    obj = &panel->obj150;
    obj->unk0 = 1;
    obj->unk1 = 4;
    obj->unk2 = 0xFFFF;
    obj->unk4 = 1;
    obj->unk6 = 4;
    obj->unk8 = obj->unkC = 0;
    obj->unk5 = 0;
    obj->unk10 = 1;
    obj->unk14 = obj->unk16 = 0;
    sub_02052f98(obj);
}

/* 0x0222ED10: build "a/b" as two up-to-4-digit numbers (leading zeros blanked as tile 0) and show it */
void func_ov02_0222ED10(void *obj, u16 a, u16 b) {
    u16 buf[10];
    s32 i;
    u16 div;
    u16 val;
    u16 div2;
    u16 val2;

    val = a;
    div = 1000;
    for (i = 0; i < 4; i++) {
        if (val / div > 0) {
            break;
        }
        val = (u32)val % div;
        div = div / 10;
        buf[i] = 0;
    }
    if (i == 4) {
        i = 3;
    }
    sub_0203d86c(a, 4 - i, &buf[i], 0);
    buf[4] = 0xB;
    val2 = b;
    div2 = 1000;
    for (i = 0; i < 4; i++) {
        if (val2 / div2 > 0) {
            break;
        }
        val2 = (u32)val2 % div2;
        div2 = div2 / 10;
        buf[5 + i] = 0;
    }
    if (i == 4) {
        i = 3;
    }
    sub_0203d86c(b, 4 - i, &buf[5 + i], 0);
    sub_02052e94(obj, buf);
}

/* 0x0222EE58: build the (up to three) player status panels from the front formation row */
void func_ov02_0222EE58(void) {
    s8 slot;
    BattlePanel *panel;
    BattleUnit *fighter;
    BattleSlotInfo *info;
    u16 buf[10];
    s32 i;

    if (g_Battle->unk4E8C == 1) {
        for (i = 2; i >= 0; i--) {
            panel = &g_Battle->panels[i];
            if (panel->flags & 2) {
                panel->flags &= ~2;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        slot = g_Battle->formation[0][i];
        if (slot == -1) {
            break;
        }
        panel = &g_Battle->panels[i];
        if ((panel->flags & 2) == 0) {
            fighter = &g_Battle->units[slot];
            info = sub_02059750(slot);
            panel->slot = slot;
            panel->x = 0x80;
            panel->y = i * 0x20 + 8;
            if (g_Battle->unk4E8C == 0) {
                panel->unk4 = i + 0x95;
                sub_02058b9c(0x1ED, panel->x, panel->y, 9, 0, panel->unk4);
                sub_02059024(panel->unk4, 1);
                sub_02058eb8(panel->unk4);
                func_ov02_0222CB8C(data_02254710, &panel->objs[0]);
                sub_02051330(&panel->objs[0]);
                sub_02052a0c(&panel->objs[0], sub_0203d76c(fighter->unk4), 0, 0x270F);
                sub_02052474(panel->x / 8, (panel->y + 8) / 8, &panel->objs[0]);
                panel->unk8 = i + 0x98;
                sub_02058b9c(0x93, panel->x + 0x48, panel->y + 0x18, 9, 0, panel->unk8);
                sub_02059024(panel->unk8, 1);
                sub_02058eb8(panel->unk8);
                {
                    u8 *d = sub_02032ae4(info->unk14);
                    if (info->unk10 == 0xFF || info->unk10 == 5) {
                        sub_020590cc(panel->unk8, d[0x1A]);
                    } else {
                        sub_020590cc(panel->unk8, info->unk10 + 9);
                    }
                }
                sub_02051330(&panel->objs[3]);
                sub_0203d86c(info->level, 2, buf, 0);
                sub_02052e94(&panel->objs[3], buf);
                sub_02052474((panel->x + 0x60) / 8, (panel->y + 0x10) / 8, &panel->objs[3]);
            }
            panel->objAC.unk8 = info->unk4;
            panel->objAC.unkC = info->unk6;
            panel->objAC.unk10 = info->unk6;
            panel->objAC.x = panel->x + 0x10;
            panel->objAC.y = panel->y + 0x18;
            sub_0205353c(&panel->objAC);
            sub_02051330(&panel->objs[1]);
            func_ov02_0222ED10(&panel->objs[1], info->unk4, info->unk6);
            sub_02052474((panel->x + 8) / 8, (panel->y + 0x20) / 8, &panel->objs[1]);
            panel->obj150.unk8 = info->unkA;
            panel->obj150.unkC = info->unkC;
            panel->obj150.unk10 = info->unkC;
            panel->obj150.x = panel->x + 0x48;
            panel->obj150.y = panel->y + 0x18;
            sub_0205353c(&panel->obj150);
            sub_02051330(&panel->objs[2]);
            func_ov02_0222ED10(&panel->objs[2], info->unkA, info->unkC);
            sub_02052474((panel->x + 0x40) / 8, (panel->y + 0x20) / 8, &panel->objs[2]);
            panel->flags = 2;
        }
    }
    g_Battle->unk4E8C = 1;
}

/* 0x0222F240 */
void func_ov02_0222F240(void) {
    s32 i;
    for (i = 2; i >= 0; i--) {
        BattlePanel *panel = &g_Battle->panels[i];
        if (panel->flags & 2) {
            sub_02058dcc(panel->unk4);
            sub_02058dcc(panel->unk8);
            sub_02051bc4(&panel->objs[0]);
            panel->flags &= ~2;
        }
    }
    sub_0204a984(3, 0xF, 2, 0x11, 0xC, 0);
    g_Battle->unk4E8C = 0;
}

/* 0x0222F2E4: handle the pending link-battle request in data_02256AC4, then clear it */
void func_ov02_0222F2E4(BattleTask *task) {
    switch (data_02256AC4) {
    case 0:
        break;
    case 1:
        sub_020075bc(sub_020d9aa8(), g_Battle->randTbl, 0x3C);
        task->unk2B = 1;
        break;
    case 2:
        sub_020075bc(sub_020d9aa8(), &g_Battle->cmd, 0xE);
        task->unk2B = 2;
        break;
    case 4:
        task->unk2B = 4;
        break;
    case 3:
        sub_020075bc(sub_020d9aa8(), &g_Battle->unk74C7, 1);
        task->unk2B = 3;
        break;
    case 5:
        task->unk2B = 5;
        break;
    case 6:
        task->unk2B = 6;
        break;
    case 7:
        task->unk2B = 7;
        break;
    case 8:
        task->unk2F = 1;
        break;
    }
    data_02256AC4 = 0;
}

/* 0x0222F3EC: send the pending link-battle block selected by task->unk2A, then clear it.
   Compiles only with a corrected line of arm9_game.h: 020D9A84 (const void *a), because 02251710 is in .rodata */
void func_ov02_0222F3EC(BattleTask *task) {
    if (sub_020d9a90() == 1) {
        return;
    }
    switch (task->unk2A) {
    case 1:
        sub_020d9a84(g_Battle->randTbl, 0x3C, 1);
        task->unk2A = 0;
        return;
    case 2:
        sub_020d9a84(&g_Battle->cmd, 0xE, 2);
        task->unk2A = 0;
        return;
    case 4:
        sub_020d9a84(data_02251710, 4, 4);
        task->unk2A = 0;
        return;
    case 3:
        sub_020d9a84(&g_Battle->unk74C6, 1, 3);
        task->unk2A = 0;
        return;
    case 6:
        sub_020d9a84(data_02251710, 4, 5);
        task->unk2A = 0;
        return;
    case 7:
        sub_020d9a84(data_02251710, 4, 6);
        task->unk2A = 0;
        return;
    case 8:
        sub_020d9a84(data_02251710, 4, 7);
        task->unk2A = 0;
        return;
    case 5:
        sub_020d9a84(data_02251710, 4, 8);
        task->unk2A = 0;
        return;
    }
}

/* 0x0222F540: the first state of the task: clears the battle, fills the units and the formation, loads the pictures */
void func_ov02_0222F540(BattleTask *task) {
    s32 i;
    s32 j;
    s32 n;
    s32 m;
    BattleUnit *f;
    BattlePair *pp;
    BagStack *src;
    BattleCounter *ip;
    s32 lc;
    LinkRole v;
    s32 *srcw;
    s8 buf[5];
    u16 k;

    switch (task->unk1D) {
    case 0: {
        sub_0202a610(2);
        sub_0201a154(g_Battle, 0, 0x74D4);
        sub_02054fa4();
        f = g_Battle->units;
        for (i = 0; i < 12; i++, f++) {
            f->unk0 = -1;
        }
        ip = g_Battle->counters;
        for (i = 0; i < 0x39; i++, ip++) {
            ip->id = 0xFFFF;
        }
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 6; j++) {
                g_Battle->formation[i][j] = -1;
            }
        }
        sub_02058b74();
        for (i = 0; i < 6; i++) {
            for (j = 0; j < 3; j++) {
                g_Battle->unk47E6[i][j] = 0;
            }
            g_Battle->unk47F8[i].a = -1;
        }
        for (i = 0; i < 10; i++) {
            g_Battle->pairs[i].a = -1;
        }
        g_Battle->unk485E = 3;
        g_Battle->unk486E = 0;
        g_Battle->unk48A1 = 0;
        g_Battle->unk48A3 = 0;
        for (i = 0; i < 12; i++) {
            g_Battle->guard[i] = 0;
            g_Battle->guardUnit[i] = 0xFF;
        }
        if (BFlag(0x40)) {
            lc = sub_020d9ab4();
            if (lc == 1) {
                v = LC_HOST;
            } else {
                v = LC_CHILD;
            }
            g_Battle->linkChild = v;
        }
        if (sub_02054844() == 0) {
            sub_02054864(4);
        }
        sub_0203d354(0);
        if (task->unk44 == 1) {
            task->unk1C = 0x14;
        } else {
            g_Battle->unk5755 = 0;
            if (BNot(0x40)) {
                srcw = sub_02054908();
                for (i = 0; i < 5; i++) {
                    g_Battle->unk4[i] = *srcw++;
                }
                for (i = 0; i < 5; i++) {
                    if (g_Battle->unk4[i] != -1 && sub_02055ca0(g_Battle->unk4[i]) >= 2) {
                        g_Battle->unk5755 = 1;
                        break;
                    }
                }
            }
            for (i = 0; i < 12; i++) {
                if (func_ov02_02229A48(i) == 1) {
                    func_ov02_02229C90(i);
                }
            }
            if (BNot(0x40)) {
                f = &g_Battle->units[6];
                for (i = 6; i <= 11; i++, f++) {
                    if (f->unk0 != -1) {
                        func_ov02_0222E28C(i, 0);
                        func_ov02_0222E28C(i, 0);
                    }
                }
            }
            n = 0;
            f = g_Battle->units;
            for (i = 0; i <= 5; i++, f++) {
                if (f->unk0 != -1) {
                    g_Battle->formation[0][n] = i;
                    n++;
                }
            }
            g_Battle->unk5754 = n;
            n = 0;
            f = &g_Battle->units[6];
            for (i = 6; i <= 11; i++, f++) {
                if (f->unk0 != -1) {
                    g_Battle->formation[1][n] = i;
                    n++;
                }
            }
            if (BNot(0x40) && BNot(0x10)) {
                m = 0;
                src = g_021357C8.stacks;
                for (i = 0; i < 0x39; i++, src++) {
                    if (src->id != 0x83 && src->id != 0x84 && src->count > 0) {
                        g_Battle->counters[m].id = src->id;
                        g_Battle->counters2[m].id = g_Battle->counters[m].id;
                        g_Battle->counters[m].count = src->count;
                        g_Battle->counters2[m].count = g_Battle->counters[m].count;
                        m++;
                    }
                }
            }
            sub_0204becc(sub_020548bc());
            func_ov02_022291E8(0, buf);
            func_ov02_02228F10(buf);
            func_ov02_0222907C(0);
            if (BFlag(0x40)) {
                func_ov02_022291E8(1, buf);
                func_ov02_02228F10(buf);
                func_ov02_0222907C(1);
            }
            Battle_ComputeActionWait(1);
            for (i = 0; i < 200; i++) {
                func_ov02_0222AA58(&g_Battle->turns[i]);
            }
            f = g_Battle->units;
            for (k = 0; k < 12; k++, f++) {
                data_02256AD8[k].hp = g_Battle->units[k].core.hp;
                data_02256AD8[k].mp = g_Battle->units[k].core.mp;
                data_02256AD8[k].status = g_Battle->units[k].core.ailment;
                if (f->unk0 != -1) {
                    func_ov02_0222E28C(k, 0);
                }
            }
        }
        task->unk1D++;
        sub_02053d9c(0);
        return;
    }
    case 1:
        func_ov02_02229310(task);
        task->unk1D++;
        return;
    case 2:
        func_ov02_02229488(task);
        task->unk1D++;
        return;
    case 3:
        func_ov02_022295D0(task);
        task->unk1C = 1;
        task->unk1D = 0;
    default:
        return;
    }
}

/* 0x0222FBAC: the battle opens: the task state shows the enemies one after the other, unk1E brings in the pictures.
   Matches only with two corrected shared lines of ov01.h: 021FC26C (s16 a, s16 b) and 021FE990 (u16 a) */
void func_ov02_0222FBAC(BattleTask *o)
{
    static s16 data_022544BC[6] = {
        224, 176, 128, 96, 64, 32,
    };
    BgLayerParam p;
    u16 buf[10];
    Split32 s44;
    Split32 s40;
    Split32 y5;
    Split32 y4;
    Split32 y3;
    Split32 y2;
    Split32 y1;
    Split32 x5;
    Split32 x4;
    Split32 x3;
    Split32 x2;
    Split32 x1;
    s16 ax;
    s16 ay;
    s16 bx;
    s16 by;
    Battle *b;
    BattleLayer *res;
    BattleTurn *t;
    u16 *q;
    s32 i;
    BattleUnit *f;
    s32 j;
    s32 k;
    s32 col;
    u8 cnt;
    s32 n;
    s32 m;
    u16 v;
    u16 pct;
    u16 rest;
    u16 step;
    u16 wait;
    u8 row;
    s8 fi;
    s8 fs;

    switch (o->unk1D) {
    case 0:
        sub_0204c1cc();
        sub_0204c1e4();
        sub_0204cca4(0, 0x100, 0x7FFF, 0, 2);
        sub_0204cca4(0x900, 0x100, 0x7FFF, 0, 2);
        sub_0204cca4(0xA00, 0x800, 0x7FFF, 0, 2);
        sub_0204cd00(0, 0x100, 0x7FFF, 0, 2);
        sub_0204cd00(0x900, 0x100, 0x7FFF, 0, 2);
        sub_0204cd00(0xA00, 0x800, 0x7FFF, 0, 2);
        o->unk48 = 0x3C;
        func_ov02_02251444();
        g_Battle->unk575B = 0;
        o->unk1D = 1;
        o->unk1E = 0;
        break;
    case 1:
        if (--o->unk48 == 0) {
            o->unk1D = 0xC;
            Battle_AddPair(0x24, 0);
        }
        break;
    case 2:
        g_Battle->unk5758 = 1;
        g_Battle->unk5756 = 0;
        b = g_Battle;
        if (b->unk5755 == 1) {
            f = &b->units[6];
            for (i = 6; i <= 0xB; i++, f++) {
                if (f->unk0 != -1) {
                    if (sub_02055d18(f->unk4) == f->unk4) {
                        break;
                    }
                    g_Battle->unk5756++;
                }
            }
        }
        o->unk1D = 3;
    case 3:
        b = g_Battle;
        if (b->unk5758 < 0xD) {
            res = &b->layers[4];
            if (b->unk5758 == 0xC) {
                Battle_AddPair(0x27, 0);
                sub_02058b9c(0xA0, 0xC0, 0x30, 3, 0, 0x31);
                sub_020590cc(0x31, 5);
                sub_02059024(0x31, 1);
                sub_02059074(0x31, 0x80);
                sub_02058eb8(0x31);
                sub_02058b9c(0xA0, 0xB8, 0x40, 3, 0, 0x32);
                sub_020590cc(0x32, 6);
                sub_02059024(0x32, 1);
                sub_02059074(0x32, 0x80);
                sub_02058eb8(0x32);
            }
            sub_0204a8e0(1, 0, 0, 0x20, 0x20, 0);
            p.layer = 1;
            p.pal = res->unk218;
            p.unk4 = 0xF;
            p.x0 = 0;
            p.y0 = 0xC - g_Battle->unk5758;
            p.unkA = p.unkC = 0;
            p.x1 = 0x20;
            p.y1 = g_Battle->unk5758;
            p.data = &res->out[2]->unkC;
            p.w = p.h = 0x20;
            sub_0204a3a4(&p);
            p.layer = 1;
            p.pal = res->unk218;
            p.unk4 = 0xF;
            p.y0 = 0xC;
            p.x0 = p.unkA = 0;
            p.unkC = 0x18 - g_Battle->unk5758;
            p.x1 = 0x20;
            p.y1 = g_Battle->unk5758;
            p.data = &res->out[2]->unkC;
            p.w = p.h = 0x20;
            sub_0204a3a4(&p);
            g_Battle->unk5758 = g_Battle->unk5758 + 1;
            break;
        }
        func_ov01_021FABA0();
        func_ov01_021FC26C(0, 0);
        sub_0204a8e0(0, 0, 0, 0x20, 0x20, 0);
        Battle_ComputeScanRates(g_Battle);
        o->unk1D = 4;
        break;
    case 4:
        b = g_Battle;
        cnt = 0;
        for (i = 0, f = &b->units[6]; i < 6; i++, f++) {
            if (f->unk0 != -1) {
                if (b->unk5756 == cnt) {
                    for (col = 0; col < 5; col++) {
                        if (f->unk1 & (0x10 >> col)) {
                            break;
                        }
                    }
                    break;
                }
                cnt++;
            }
        }
        func_ov01_021FE990(col, &ax, &ay);
        ax -= data_ov02_0218A870.unk0.h.hi;
        ay -= data_ov02_0218A870.unk8.h.hi;
        ax /= 8;
        ay /= 8;
        func_ov01_021FC26C(ax - 0x10, ay - 0xC);
        func_ov01_021FF07C(0x3F0);
        o->unk48 = 0x1E;
        o->unk1D = 5;
        break;
    case 5:
        if (o->unk48 > 0) {
            o->unk48--;
            break;
        }
        sub_02058b9c(0xA0, 0x78, 0xB0, 3, 0, 0x33);
        sub_02058eb8(0x33);
        sub_021fd8f4(g_Battle->unk5756, 0x10, 0);
        q = func_021FD930(g_Battle->unk5756, 0);
        if (q == 0) {
            sub_02006fdc();
        }
        g_Battle->unk575A = sub_0204cca4((q[0x1C] << 8) + 0xA00, 0x100, 0x7FFF, 1, 1);
        b = g_Battle;
        cnt = 0;
        for (i = 0, f = &b->units[6]; i < 6; i++, f++) {
            if (f->unk0 != -1) {
                if (b->unk5756 == cnt) {
                    for (col = 0; col < 5; col++) {
                        if (f->unk1 & (0x10 >> col)) {
                            break;
                        }
                    }
                    break;
                }
                cnt++;
            }
        }
        if (IsLocalBattle()) {
            sub_0203d840(sub_0203d720(f->unk4), buf);
        } else {
            sub_0203d840((u16 *)((DigimonData *)sub_02053e6c(f->unk4))->name, buf);
        }
        g_Battle->unk575C = sub_0203c984(buf, 0x10, 0x1D, 0, 0, 0, 1, 0);
        n = sub_02082090(0xA);
        m = sub_02082090(9);
        func_ov02_0222C934((s16)(u16)(n + ((m + 1) * 100 + sub_02082090(0xA) * 10)), 0x30, 0xAB, 0);
        Battle_AddPair(0x29, 0);
        o->unk48 = 0x14;
        o->unk1D = 6;
        break;
    case 6:
        if (o->unk48 > 0) {
            if (o->unk48 == 0x14) {
                sub_0204d094(g_Battle->unk575A);
            }
            o->unk48--;
            v = sub_02082090(9) + 1;
            if (sub_020590bc(0x2C) == v) {
                v++;
            }
            if (v > 0xA) {
                v = 1;
            }
            sub_020590cc(0x2C, v);
            v = sub_02082090(0xA);
            if (sub_020590bc(0x2D) == v) {
                v++;
            }
            if (v > 0xA) {
                v = 0;
            }
            sub_020590cc(0x2D, v);
            v = sub_02082090(0xA);
            if (sub_020590bc(0x2E) == v) {
                v++;
            }
            if (v > 0xA) {
                v = 0;
            }
            sub_020590cc(0x2E, v);
            if (o->unk48 == 0) {
                sub_0204bfc4();
            }
            break;
        }
        sub_0204d108(g_Battle->unk575A);
        if (IsLocalBattle() && sub_02054844() == 1) {
            b = g_Battle;
            cnt = 0;
            for (i = 0, f = &b->units[6]; i < 6; i++, f++) {
                if (f->unk0 != -1) {
                    if (b->unk5756 == cnt) {
                        break;
                    }
                    cnt++;
                }
            }
            pct = sub_02033b88(f->unk4, (s16)b->scanRate[i]);
            rest = pct;
            if (pct < 100) {
                sub_02058b9c(0xA0, 0x98, 0xA8, 3, 0, 0x34);
                sub_020590cc(0x34, 1);
                sub_02058eb8(0x34);
                sub_020590cc(0x33, 2);
            } else {
                sub_02058b9c(0xA0, 0xD0, 0xA8, 3, 0, 0x34);
                sub_020590cc(0x34, 3);
                sub_02058eb8(0x34);
                sub_020590cc(0x33, 4);
            }
            if (pct >= 100) {
                sub_020590cc(0x2C, pct / 100);
                rest %= 100;
            } else {
                sub_02058dcc(0x2C);
            }
            if (rest >= 10 || pct >= 100) {
                sub_020590cc(0x2D, rest / 10);
                rest %= 10;
            } else {
                sub_02058dcc(0x2D);
            }
            sub_020590cc(0x2E, rest);
        } else {
            sub_020590cc(0x2C, 0xD);
            sub_020590cc(0x2D, 0xD);
            sub_020590cc(0x2E, 0xD);
            sub_02058b9c(0xA0, 0x98, 0xA8, 3, 0, 0x34);
            sub_020590cc(0x34, 1);
            sub_02058eb8(0x34);
            sub_020590cc(0x33, 2);
        }
        Battle_AddPair(0x2A, 0);
        o->unk1D = 7;
        break;
    case 7:
        if (sub_0204cf78(g_Battle->unk575A) != 0) {
            break;
        }
        sub_0204d030(g_Battle->unk575A);
        sub_0203d174(g_Battle->unk575C);
        for (i = 0; i < 3; i++) {
            sub_02058dcc(i + 0x2C);
        }
        sub_021fec18(g_Battle->unk5756, 3, 0);
        g_Battle->unk5756++;
        b = g_Battle;
        if (b->unk5757 <= b->unk5756) {
            func_ov01_021FAC14();
            for (i = 0x34; i >= 0x31; i--) {
                sub_02058dcc(i);
            }
            o->unk1D = 9;
            break;
        }
        cnt = 0;
        for (i = 0, f = &b->units[6]; i < 6; i++, f++) {
            if (f->unk0 != -1) {
                if (b->unk5756 == cnt) {
                    for (col = 0; col < 5; col++) {
                        if (f->unk1 & (0x10 >> col)) {
                            break;
                        }
                    }
                    break;
                }
                cnt++;
            }
        }
        b->unk4868.w = 0;
        g_Battle->unk4864.w = g_Battle->unk4868.w;
        g_Battle->unk4864.h.hi = data_02254462[col] - data_ov02_0218A870.unk0.h.hi;
        g_Battle->unk4864.w /= 5;
        g_Battle->unk4868.h.hi = 0x3C - data_ov02_0218A870.unk8.h.hi;
        g_Battle->unk4868.w /= 5;
        g_Battle->unk486C = 5;
        g_Battle->unk485E = 2;
        o->unk48 = 5;
        o->unk1D = 8;
        break;
    case 8:
        if (--o->unk48 > 0) {
            break;
        }
        b = g_Battle;
        cnt = 0;
        for (i = 0, f = &b->units[6]; i < 6; i++, f++) {
            if (f->unk0 != -1) {
                if (b->unk5756 == cnt) {
                    break;
                }
                cnt++;
            }
        }
        sub_02058dcc(0x34);
        sub_02058dcc(0x33);
        o->unk1D = 4;
        break;
    case 9:
        b = g_Battle;
        if (b->unk5758 < 0) {
            break;
        }
        res = &b->layers[4];
        sub_0204a8e0(1, 0, 0, 0x20, 0x20, 0);
        if (g_Battle->unk5758 >= 1) {
            p.layer = 1;
            p.pal = res->unk218;
            p.unk4 = 0xF;
            p.y0 = 0xC - g_Battle->unk5758;
            p.x0 = p.unkA = p.unkC = 0;
            p.x1 = 0x20;
            p.y1 = g_Battle->unk5758;
            p.data = &res->out[2]->unkC;
            p.w = p.h = 0x20;
            sub_0204a3a4(&p);
            p.layer = 1;
            p.pal = res->unk218;
            p.unk4 = 0xF;
            p.y0 = 0xC;
            p.x0 = p.unkA = 0;
            p.unkC = 0x18 - g_Battle->unk5758;
            p.x1 = 0x20;
            p.y1 = g_Battle->unk5758;
            p.data = &res->out[2]->unkC;
            p.w = p.h = 0x20;
            sub_0204a3a4(&p);
        } else {
            func_ov02_02228D14(res);
            sub_0204b934(1, res->unk218);
            sub_0204a8e0(0, 0, 0, 0x20, 0x20, 0);
            sub_02049d94(1, 2, 0, 3);
            func_ov01_021FECB8(2, 0);
            o->unk1D = 0xC;
            if (o->unk1D == 5) {
                o->unk1E = 6;
            }
        }
        g_Battle->unk5758 = g_Battle->unk5758 - 1;
        break;
    case 10:
        t = g_Battle->turns;
        o->turnHead = 0xC8;
        for (k = 0; k < 0xC8; k++, t++) {
            for (i = 0; i < 3; i++) {
                fs = g_Battle->formation[0][i];
                if (fs != -1 && t->unit == fs) {
                    o->turnHead = k;
                    break;
                }
            }
            if (o->turnHead != 0xC8) {
                break;
            }
            for (i = 0; i < 5; i++) {
                fs = g_Battle->formation[1][i];
                if (fs != -1 && t->unit == fs) {
                    o->turnHead = k;
                    break;
                }
            }
            if (o->turnHead != 0xC8) {
                break;
            }
        }
        fi = t->unit;
        if (fi <= 5) {
            g_Battle->unk485E = 0;
            g_Battle->unk485F = 1;
        } else if (fi >= 6) {
            b = g_Battle;
            f = &b->units[6];
            if (b->unk5755 == 1) {
                for (i = 6; i <= 0xB; i++, f++) {
                    if (f->unk0 != -1 && sub_02055d18(f->unk4) == f->unk4) {
                        for (col = 0; col < 5; col++) {
                            if (f->unk1 & (0x10 >> col)) {
                                func_ov01_021FE848(col, &bx, &by);
                                break;
                            }
                        }
                        break;
                    }
                }
            } else {
                for (i = 6; i <= 0xB; i++, f++) {
                    if (f->unk0 != -1 && f->unk0 == fi) {
                        for (col = 0; col < 5; col++) {
                            if (f->unk1 & (0x10 >> col)) {
                                func_ov01_021FE848(col, &bx, &by);
                                break;
                            }
                        }
                        break;
                    }
                }
            }
            g_Battle->unk4868.w = 0;
            g_Battle->unk4864.w = g_Battle->unk4868.w;
            g_Battle->unk4864.h.hi = bx - 0x80;
            g_Battle->unk4864.w -= data_ov02_0218A870.unk0.w;
            g_Battle->unk4864.w /= 0x16;
            g_Battle->unk4868.h.hi = by - 0x60;
            g_Battle->unk4868.w -= data_ov02_0218A870.unk8.w;
            g_Battle->unk4868.w /= 0x16;
            g_Battle->unk486C = 0x16;
            g_Battle->unk485E = 2;
        }
        o->unk1D = 0xB;
        o->unk48 = 0x14;
    case 11:
        if (o->unk48 > 0) {
            o->unk48--;
            break;
        }
        o->unk1C = 2;
        o->unk1D = 0;
        break;
    case 12:
        break;
    }

    switch (o->unk1E) {
    case 0:
        g_Battle->unk575B++;
        n = g_Battle->unk575B;
        sub_0205b238(0x500 - n * 0x20, n << 4);
        func_ov02_0222AE1C(g_Battle->unk575B / 2, 0);
        if (g_Battle->unk575B != 0x20) {
            return;
        }
        o->unk4C = 0x3C;
        o->unk1D = 2;
        o->unk1E = 1;
        sub_0205b238(0x100, 0);
        sub_02049d94(0, 1, 2, 3);
        func_ov01_021FECB8(1, 0);
        return;
    case 1:
        if (--o->unk4C > 0) {
            return;
        }
        b = g_Battle;
        res = &b->bgMain[2];
        func_ov02_02228D14(res);
        sub_0204b99c(2, res->unk218);
        g_Battle->unk5759 = 1;
        o->unk1E = 2;
        return;
    case 2:
        b = g_Battle;
        res = &b->bgMain[0];
        if (b->unk5759 <= 9) {
            sub_0204a984(0, 0, 0, 0x20, 0x20, 0);
            p.layer = 0;
            p.pal = res->unk218;
            p.unk4 = 0;
            p.x0 = 0x17 - g_Battle->unk5759;
            p.y0 = p.unkA = p.unkC = 0;
            p.x1 = g_Battle->unk5759;
            p.y1 = 0x20;
            p.data = &res->out[2]->unkC;
            p.w = res->out[2]->w / 8;
            p.h = res->out[2]->h / 8;
            sub_0204a3d0(&p);
            if (g_Battle->unk5759 > 1) {
                p.layer = 0;
                p.pal = res->unk218;
                p.unk4 = 0;
                p.x0 = 0x17;
                p.y0 = 0;
                p.unkA = 0x11 - (g_Battle->unk5759 - 1);
                p.unkC = 0;
                p.x1 = g_Battle->unk5759 - 1;
                p.y1 = 0x20;
                p.data = &res->out[2]->unkC;
                p.w = res->out[2]->w / 8;
                p.h = res->out[2]->h / 8;
                sub_0204a3d0(&p);
            }
            g_Battle->unk5759 = g_Battle->unk5759 + 1;
            return;
        }
        func_ov02_02228D14(res);
        sub_0204b99c(0, res->unk218);
        g_Battle->unk5759 = 1;
        o->unk1E = 3;
        return;
    case 3:
        b = g_Battle;
        res = &b->bgMain[1];
        if (b->unk5759 <= 4) {
            sub_0204a984(1, 0, 0, 0x20, 0x20, 0);
            p.layer = 1;
            p.pal = res->unk218;
            p.unk4 = 1;
            p.y0 = 0x14 - g_Battle->unk5759;
            p.x0 = p.unkA = p.unkC = 0;
            p.x1 = 0x20;
            p.y1 = g_Battle->unk5759;
            p.data = &res->out[2]->unkC;
            p.w = res->out[2]->w / 8;
            p.h = res->out[2]->h / 8;
            sub_0204a3d0(&p);
            p.layer = 1;
            p.pal = res->unk218;
            p.unk4 = 1;
            p.y0 = 0x14;
            p.x0 = p.unkA = 0;
            p.unkC = 8 - g_Battle->unk5759;
            p.x1 = 0x20;
            p.y1 = g_Battle->unk5759;
            p.data = &res->out[2]->unkC;
            p.w = res->out[2]->w / 8;
            p.h = res->out[2]->h / 8;
            sub_0204a3d0(&p);
            g_Battle->unk5759 = g_Battle->unk5759 + 1;
            return;
        }
        func_ov02_02228D14(res);
        sub_0204b99c(1, res->unk218);
        g_Battle->unk575B = 0;
        o->unk1E = 4;
        return;
    case 4:
        g_Battle->unk575B++;
        n = g_Battle->unk575B;
        sub_0205b238((n << 6) + 0x100, -(n << 4));
        b = g_Battle;
        if (b->unk575B == 0x40) {
            func_ov02_02228D14(&b->bgMain[3]);
            sub_0204a984(3, 0, 0, 0x20, 0x20, 0);
            sub_0205b238(0x100, 0);
            func_ov02_0222AD50(3, 0);
            func_ov02_0222AE64();
            if (o->unk1D == 0xC) {
                o->unk1E = 6;
            } else {
                o->unk1E = 5;
            }
            return;
        }
        func_ov02_0222AE1C(0x10 - (b->unk575B / 4), 0x10);
        return;
    case 5:
        if (o->unk1D == 0xC) {
            o->unk1E = 6;
        }
        return;
    case 6:
        sub_02058eb8(0x80);
        s44.w = 0;
        s44.h.hi = 8;
        s40.w = 0;
        sub_02058f78(0, 0x80, s44, s40, 0xE, 0);
        wait = 0;
        y1.w = 0;
        x1.w = 0;
        y1.h.hi = 4;
        for (i = 0; i < 5; i++) {
            step = sub_02028d40(data_022544BC[i + 1], y1.h.hi);
            func_ov02_0222DCE0(i, 0, 0);
            func_ov02_0222E1E0(0, i, x1, y1, step, wait);
            Battle_AddPair(0x2C, wait + step);
            wait += step / 2;
        }
        o->unk4C = wait;
        b = g_Battle;
        res = &b->bgMain[3];
        func_ov02_02228CD0(data_02254B0C[sub_0205489c()], res);
        res->unk218 = sub_0204a368(3, -1, res->out[1]);
        sub_0204cbb4(0x30, 0x30, res->out[0]->unkC);
        g_Battle->unk5759 = 1;
        o->unk1E = 7;
        return;
    case 7:
        if (--o->unk4C <= 0) {
            y2.w = 0;
            x2.w = 0;
            y2.h.hi = 4;
            v = sub_02028d40(data_022544BC[0] - data_022544BC[1], y2.h.hi);
            func_ov02_0222E1E0(0, 0, x2, y2, v, 0);
            o->unk4C = v;
            o->unk1E = 8;
        }
        b = g_Battle;
        res = &b->bgMain[3];
        if (b->unk5759 <= 9) {
            sub_0204a984(3, 0, 0, 0x20, 0x20, 0);
            p.layer = 3;
            p.pal = res->unk218;
            p.unk4 = 3;
            p.x0 = 0x17 - g_Battle->unk5759;
            p.y0 = p.unkA = p.unkC = 0;
            p.x1 = g_Battle->unk5759;
            p.y1 = 0x20;
            p.data = &res->out[2]->unkC;
            p.w = res->out[2]->w / 8;
            p.h = res->out[2]->h / 8;
            sub_0204a3d0(&p);
            if (g_Battle->unk5759 > 1) {
                p.layer = 3;
                p.pal = res->unk218;
                p.unk4 = 3;
                p.x0 = 0x17;
                p.unkA = 0x11 - (g_Battle->unk5759 - 1);
                p.y0 = p.unkC = 0;
                p.x1 = g_Battle->unk5759 - 1;
                p.y1 = 0x20;
                p.data = &res->out[2]->unkC;
                p.w = res->out[2]->w / 8;
                p.h = res->out[2]->h / 8;
                sub_0204a3d0(&p);
            }
            g_Battle->unk5759 = g_Battle->unk5759 + 1;
            return;
        }
        if (b->unk5759 != 10) {
            return;
        }
        func_ov02_02228D14(res);
        func_ov02_0222EE58();
        cnt = 0;
        for (i = 6, f = &g_Battle->units[6]; i < 12; i++, f++) {
            if (f->unk0 != -1) {
                sub_02058eb8(cnt + 0x90);
                cnt++;
            }
        }
        g_Battle->unk5759 = g_Battle->unk5759 + 1;
        return;
    case 8:
        if (--o->unk4C > 0) {
            return;
        }
        func_ov02_0222D774(0, -0x10);
        x3.w = 0;
        y3.w = 0x80000;
        func_ov02_0222E15C(2, x3, y3, 0x16, 0);
        sub_02058b9c(0x26, -0x60, 0xC0, 0xF, 0, 0x1D);
        sub_02058eb8(0x1D);
        x4.w = 0x80000;
        y4.w = 0;
        sub_02058f78(0, 0x1D, x4, y4, 0xC, 0);
        Battle_AddPair(0xE, 0);
        Battle_AddPair(0x2C, 0x14);
        for (i = 4; i >= 0; i--) {
            func_ov02_0222E108(i);
        }
        b = g_Battle;
        row = 0;
        wait = 1;
        for (k = 0; k < 0xC8; k++) {
            for (i = 3; i < 6; i++) {
                if (b->turns[k].unit == b->formation[0][i]) {
                    break;
                }
            }
            if (i == 6) {
                break;
            }
        }
        for (k++; k < 0xC8; k++) {
            for (i = 3; i < 6; i++) {
                if (g_Battle->turns[k].unit == g_Battle->formation[0][i]) {
                    break;
                }
            }
            if (i >= 6) {
                bx = data_022545DC[row].x;
                by = data_022545DC[row].y;
                func_ov02_0222D58C(row, g_Battle->turns[k].unit);
                func_ov02_0222DCE0(row, bx, by);
                y5.w = 0;
                x5.w = 0;
                y5.h.hi = 4;
                step = sub_02028d40(data_022544BC[row + 1] - by, y5.h.hi);
                func_ov02_0222E1E0(0, row, x5, y5, step, wait);
                Battle_AddPair(0x2C, wait + step);
                wait += step / 2;
                row++;
                if (row == 5) {
                    break;
                }
            }
        }
        o->unk1D = 0xA;
        o->unk1E = 9;
        break;
    case 9:
        break;
    }
}

/* 0x02231964: battle-start step that fills the 30-entry battle RNG table (and syncs it in link battles) */
void Battle_SeedRandTable(BattleTask *task) {
    s32 i;
    switch (task->unk1D) {
    case 0:
        g_Battle->randIdx = 0;
        if (IsLocalBattle() || g_Battle->linkChild == 0) {
            for (i = 0; i < 30; i++) {
                g_Battle->randTbl[i] = sub_02082090(0xFFFF);
            }
        }
        if (IsLocalBattle()) {
            task->unk1C = 3;
            return;
        }
        if (g_Battle->linkChild == 0) {
            task->unk2A = 1;
            task->unk1D++;
        } else {
            task->unk1D++;
        }
        break;
    case 1:
        if (g_Battle->linkChild == 0) {
            if (task->unk2B == 5) {
                task->unk2A = 0;
                task->unk2B = 0;
                task->unk1C = 3;
            }
        } else {
            if (task->unk2B == 1) {
                task->unk2A = 6;
                task->unk1D++;
            }
        }
        break;
    case 2:
        if (task->unk2A == 0 && sub_020d9a90() == 0) {
            task->unk2A = 0;
            task->unk2B = 0;
            task->unk1C = 3;
        }
        break;
    }
}

/* 0x02231AF4 (function index splits it at 0x02231AF8 because of the arg-spill push) */
void func_ov02_02231AF4(Split32 p, Split32 q, s32 sel, s16 y) {
    static XY data_022545B4[5] = {
        { 256, 40 }, { 256, 60 }, { 256, 80 }, { 256, 100 }, { 256, 120 },
    };
    /* no function reads it; it stands among the local tables. UNDECIDABLE: which function; here by the contents */
    static XY data_022545C8[5] = {
        { 256, 48 }, { 256, 68 }, { 256, 88 }, { 256, 108 }, { 256, 128 },
    };
    s32 n;
    sub_02058b9c(6, 0x100, 0x18, 0xD, 0, 0x1E);
    sub_02058eb8(0x1E);
    sub_02058f78(0, 0x1E, p, q, 10, y);
    n = 0;
    if (sel == 0) {
        n = 2;
    }
    sub_02058b9c(8, data_022545B4[0].x, data_022545B4[0].y, 0xD, 0, 0x1F);
    sub_02058eb8(0x1F);
    sub_02058f78(0, 0x1F, p, q, n + 6, y + 2);
    n = 0;
    if (sel == 1) {
        n = 2;
    }
    sub_02058b9c(0x14, data_022545B4[1].x, data_022545B4[1].y, 0xD, 0, 0x20);
    sub_02058eb8(0x20);
    sub_02058f78(0, 0x20, p, q, n + 6, y + 4);
    n = 0;
    if (sel == 2) {
        n = 2;
    }
    sub_02058b9c(0xC, data_022545B4[2].x, data_022545B4[2].y, 0xD, 0, 0x21);
    sub_02058eb8(0x21);
    sub_02058f78(0, 0x21, p, q, n + 6, y + 6);
    n = 0;
    if (sel == 3) {
        n = 2;
    }
    sub_02058b9c(0x18, data_022545B4[3].x, data_022545B4[3].y, 0xD, 0, 0x22);
    sub_02058eb8(0x22);
    sub_02058f78(0, 0x22, p, q, n + 6, y + 8);
    n = 0;
    if (sel == 4) {
        n = 2;
    }
    sub_02058b9c(0xE, data_022545B4[4].x, data_022545B4[4].y, 0xD, 0, 0x23);
    sub_02058eb8(0x23);
    sub_02058f78(0, 0x23, p, q, n + 6, y + 10);
}

/* 0x02231DD0 (function index splits it at 0x02231DD4 because of the arg-spill push) */
void func_ov02_02231DD0(Split32 p, Split32 q, s32 sel, s16 y, s16 step) {
    s32 n;
    sub_02058f78(1, 0x1E, p, q, 10, y + 12);
    n = 0;
    if (sel == 0) {
        n = 2;
    }
    sub_02058f78(1, 0x1F, p, q, n + 6, y + step);
    n = 0;
    if (sel == 1) {
        n = 2;
    }
    sub_02058f78(1, 0x20, p, q, n + 6, y + step * 2);
    n = 0;
    if (sel == 2) {
        n = 2;
    }
    sub_02058f78(1, 0x21, p, q, n + 6, y + step * 3);
    n = 0;
    if (sel == 3) {
        n = 2;
    }
    sub_02058f78(1, 0x22, p, q, n + 6, y + step * 4);
    n = 0;
    if (sel == 4) {
        n = 2;
    }
    sub_02058f78(1, 0x23, p, q, n + 6, y + step * 5);
}

#define TURN_FIGHTER (g_Battle->turns[t->turnHead].unit)
#define CORE_MV(c, i) ((c)->moves[i])
#define CORE_MOVE(c, i) (CORE_MV(c, i).id)
#define MENU(j) (MENUS->menu[j].txt)
#define MENUPTR(j) (MENUS->menuPtr[j])
#define MENUID(j) (MENUS->menuId[j])
/* p8C = battle + 0x8C: base of the ROM for the layer at 0x88C */
#define BG0(p) ((BattleLayer *)((u8 *)(p) + 0x800))
/* puts the cursor sprite (0) beside a row of the command menu */
static inline void ShowCursor(s32 x, s32 y)
{
    sub_02058b9c(0x1A, x, y, 0xF, 0, 0);
}

/* 0x02231F9C: the player gives the command of a unit: main menu, moves, targets, items, change, scan (48 steps in unk1D).
   After the switch: marks of the targets and the windows (unk6897) */
void func_ov02_02231F9C(BattleTask *t) {
    static XY data_022544B0[3] = {
        { 5, 17 }, { 5, 19 }, { 5, 21 },
    };
    static XY data_022544C8[3] = {
        { 102, 141 }, { 102, 157 }, { 102, 173 },
    };
    static XY data_022544D4[3] = {
        { 6, 149 }, { 6, 165 }, { 6, 181 },
    };
    static Quad16 data_022547A0[9] = {
        { 208, 28, 256, 43 }, { 208, 48, 256, 63 }, { 208, 68, 256, 83 }, { 208, 88, 256, 103 },
        { 208, 108, 256, 123 }, { 208, 44, 256, 47 }, { 208, 64, 256, 67 }, { 208, 84, 256, 87 },
        { 208, 104, 256, 107 },
    };
    static Quad16 data_02254768[7] = {
        { 192, 4, 256, 24 }, { 192, 28, 256, 48 }, { 192, 25, 256, 27 }, { 208, 52, 256, 72 },
        { 208, 76, 256, 96 }, { 208, 73, 256, 75 }, { 208, 28, 256, 48 },
    };
    static s16 data_0225446C[5] = {
        0, 16, 108, 200, 216,
    };
    static XY data_02254480[3] = {
        { 14, 16 }, { 14, 18 }, { 14, 20 },
    };
    static Quad16 data_022545F0[3] = {
        { 112, 128, 236, 143 }, { 112, 144, 236, 159 }, { 112, 160, 236, 175 },
    };
    static Quad16 data_02254608[3] = {
        { 16, 136, 176, 151 }, { 16, 152, 176, 166 }, { 16, 167, 176, 179 },
    };
    static Quad16 data_02254670[5] = {
        { 8, 136, 55, 184 }, { 56, 136, 103, 184 }, { 104, 136, 151, 184 }, { 152, 136, 199, 184 },
        { 200, 136, 247, 184 },
    };
    static XY data_02254620[6] = {
        { 24, 137 }, { 24, 153 }, { 24, 169 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
    };
    /* no function reads it; it stands among the local tables. UNDECIDABLE: which function; here by the contents */
    static s16 data_02254476[5] = {
        0, 62, 154, 216, 0,
    };
    s32 act2;
    u8 mv18;
    BattleUnit *f;
    BattleLayer *bg2;
    UnitCore *core;
    u8 bd;
    u8 rc;
    s32 touch;
    u8 aa;
    s32 prev;
    u8 cnt;
    s8 n8;
    u8 *p8C;
    s32 i;
    s32 j;
    s32 k;
    u8 fa;
    u8 res;
    BgLayerParam prm;
    FadeConfig c;
    ListParam l;
    Split32 s1e8, s1e4;
    s8 ids[5];
    s8 row[5];
    Split32 s1d4, s1d0, s1cc, s1c8, s1c4, s1c0;
    Split32 s1bc, s1b8, s1b4, s1b0, s1ac, s1a8, s1a4, s1a0;
    Split32 s19c, s198, s194, s190, s18c, s188, s184, s180;
    Split32 s17c, s178, s174, s170, s16c, s168, s164, s160;
    Split32 s15c, s158, s154, s150, s14c, s148, s144, s140;
    Split32 s13c, s138, s134, s130, s12c, s128, s124, s120;
    Split32 s11c, s118, s114, s110, s10c, s108, s104, s100;
    Split32 sfc, sf8, sf4, sf0, sec, se8, se4, se0;
    Split32 sdc, sd8, sd4, sd0, scc, sc8, sc4, sc0;
    Split32 sbc, sb8, sb4, sb0, sac, sa8, sa4, sa0;
    Split32 s9c, s98, s94, s90, s8c, s88, s84, s80;
    Split32 s7c, s78, s74, s70, s6c, s68, s64, s60;
    Split32 s5c, s58, s54, s50, s4c, s48, s44, s40;
    Split32 s3c, s38, s34, s30, s2c, s28, s24, s20;
    Split32 s1c, s18, s14;

    bg2 = &g_Battle->layers[2];
    f = GetUnit(TURN_FIGHTER);
    core = GetCore(f);
    p8C = (u8 *)g_Battle + 0x8C;

    switch (t->unk1D) {
    case 0: {
        s1e8.w = 0;
        s1e8.h.hi = -8;
        s1e4.w = 0;
        func_ov02_02231AF4(s1e8, s1e4, 0, 0);
        MENUS->unk688E = 0;
        for (i = 0; i < 3; i++) {
            if (g_Battle->formation[0][i] != -1) {
                MENUS->unk688E |= g_Battle->units[g_Battle->formation[0][i]].unk1;
            }
        }
        g_Battle->cmd.unk8[0] = 0;
        if (g_Battle->unk5754 >= 4) {
            sub_0204e89c(sub_0205adf0(3), 0, -1, 0xD);
        }
        MENUS->command = 0;
        MENUS->line = MENUS->blinkUp = MENUS->blinkDown = MENUS->row = MENUS->scroll = 0;
        g_Battle->unk686A = 2;
        g_Battle->unk6896 = 0;
        g_Battle->unk6874 = 0;
        func_ov02_02251458();
        g_Battle->unk6897 = 0;
        g_Battle->unk686C = 2;
        sub_02049d94(1, 2, 0, 3);
        func_ov02_0222EE58();
        t->unk1D++;
        break;
    }
    case 1:
        if (g_Battle->unk686C > 0) {
            g_Battle->unk686C = g_Battle->unk686C - 1;
            break;
        }
        sub_0207bb6c(0x1F, 0xE);
        g_Battle->unk686C = 0xD;
        t->unk1D++;
        /* fallthrough */
    case 2: {

        if (g_Battle->unk686C > 0) {
            g_Battle->unk686C = g_Battle->unk686C - 1;
            break;
        }
        prev = MENUS->command;
        act2 = 0;
        if (!(sub_02080abc() & 3)) {
            s32 hi;
            touch = sub_02055d70(data_022547A0, 9);
            hi = touch >> 8;
            if (hi != 0xFF) {
                if (hi < 5) {
                    s32 old = MENUS->command;
                    MENUS->command = hi;
                    if (old == MENUS->command) {
                        act2 = 1;
                    }
                }
                g_Battle->unk6897 = 1;
            } else if ((touch & 0xFF) != 0xFF) {
                if ((touch & 0xFF) < 5) {
                    MENUS->command = touch & 0xFF;
                    if (MENUS->command != prev) {
                        MENUS->line = MENUS->scroll = MENUS->row = act2;
                    }
                }
                g_Battle->unk6897 = 1;
            }
        }
        if (act2 != 1) {
            if (sub_02080abc() & 0x201) {
                act2 = 1;
            } else if (sub_02080abc() & 2) {
                act2 = 2;
            } else if ((touch >> 8) == 0xFF && (touch & 0xFF) == 0xFF) {
                if (sub_02080aec() & 0x80) {
                    MENUS->command = MENUS->command + 1;
                }
                if (sub_02080aec() & 0x40) {
                    MENUS->command = MENUS->command - 1;
                }
            }
        }
        for (;;) {
            if (act2 != 1) {
                break;
            }
            if ((data_0216C5AA & 1) && MENUS->command == 0) {
                act2 = 0;
                Battle_AddPair(4, act2);
            } else if ((data_0216C5AA & 2) && MENUS->command == 1) {
                act2 = 0;
                Battle_AddPair(4, act2);
            } else if ((data_0216C5AA & 4) && MENUS->command == 2) {
                act2 = 0;
                Battle_AddPair(4, act2);
            } else if ((data_0216C5AA & 8) && MENUS->command == 3) {
                act2 = 0;
                Battle_AddPair(4, act2);
            } else if ((data_0216C5AA & 0x10) && MENUS->command == 4) {
                act2 = 0;
                Battle_AddPair(4, act2);
            } else {
                if (MENUS->command == 0) {
                    MENUS->pick = 0;
                    core = &GetUnit(TURN_FIGHTER)->core;
                    for (j = MENUS->moveLines = 0; j < 7; j++) {
                        if (CORE_MV(core, j).id != -1) {
                            MoveRecord *md;
                            sub_0203d840(sub_0203d77c(CORE_MV(core, j).id), MENU(j) + 1);
                            md = sub_02032e4c((u16)CORE_MV(core, j).id);
                            if (md != NULL) {
                                if (md->mpCost <= core->mp) {
                                    CORE_MV(core, j).noMp = 0;
                                } else {
                                    CORE_MV(core, j).noMp = 1;
                                }
                            }
                            if (CORE_MV(core, j).noMp == 0) {
                                MENU(j)[0] = 0xFFE9;
                                for (k = 1; MENU(j)[k] != 0xFFFF; k++) {
                                }
                                MENU(j)[k] = 0xFFE9;
                                MENU(j)[k + 1] = 0xFFFF;
                            } else {
                                MENU(j)[0] = 0xFFEB;
                                for (k = 1; MENU(j)[k] != 0xFFFF; k++) {
                                }
                                MENU(j)[k] = 0xFFEB;
                                MENU(j)[k + 1] = 0xFFFF;
                            }
                            MENUPTR(j) = MENU(j);
                            MENUID(j) = j;
                            MENUS->moveLines++;
                        }
                    }
                    {
                        ShowCursor(data_022544C8[MENUS->row].x, data_022544C8[MENUS->row].y);
                        sub_02059074(0, 0);
                        sub_02058b9c(0x40, 0x6C, 0x100, 0xF, 0, 0x27);
                        sub_02058eb8(0x27);
                        sub_02058b9c(0x42, 0xC8, 0x100, 0xF, 0, 0x28);
                        sub_02058eb8(0x28);
                        sf0.w = 0;
                        sf0.h.hi = -8;
                        s14.w = 0;
                        sub_02058f78(0, 0x27, s14, sf0, 9, 3);
                        sub_02058f78(0, 0x28, s14, sf0, 9, 3);
                    }
                    sub_02059024(0x27, 1);
                    sub_02059024(0x28, 1);
                    g_Battle->unk686C = 1;
                    sub_02049d94(2, 0, 1, 3);
                    Battle_AddPair(1, 0);
                    g_Battle->unk6870 = 0x1F;
                    g_Battle->unk6875 = 0xC;
                    t->unk1F = 3;
                    t->unk1D = 0x2E;
                } else if (MENUS->command == 1) {
                    MENUS->unk6890 = 0x1F;
                    for (j = 0; j < 3; j++) {
                        k = g_Battle->formation[0][j];
                        if (k != -1) {
                            BattleUnit *u = &g_Battle->units[k];
                            if (u->unk0 != -1) {
                                MENUS->unk6890 &= ~u->unk1;
                            }
                        }
                    }
                    for (j = 0; j < 5; j++) {
                        if (MENUS->unk6890 & (0x10 >> j)) {
                            MENUS->unk688F = 0x10 >> j;
                            break;
                        }
                    }
                    {
                        s18.w = 0;
                        s18.h.hi = -8;
                        sf4.w = 0;
                        func_ov02_0222E15C(1, s18, sf4, 0x11, 0x22);
                        sub_02058f78(1, 0x1D, s18, sf4, 0x10, 0x22);
                    }
                    {
                        s1c.w = 0;
                        s1c.h.hi = 8;
                        sf8.w = 0;
                        func_ov02_02231DD0(s1c, sf8, 1, 0x18, -2);
                    }
                    sub_02049d94(2, 0, 1, 3);
                    func_ov02_0222AD84(2, 0x38, 0x10, 8);
                    Battle_AddPair(1, 0);
                    g_Battle->unk686C = 0x28;
                    g_Battle->unk48A2 = 1;
                    g_Battle->unk6870 = 0x20;
                    g_Battle->unk6875 = 0xC;
                    t->unk1F = 0xA;
                    t->unk1D = 0x2E;
                } else if (MENUS->command == 2) {
                    BattleMenus *b2;
                    BattleCounter *it;
                    MENUS->pick = 0;
                    b2 = MENUS;
                    b2->itemCount = 0;
                    it = ((Battle *)b2)->counters;
                    MENUS->itemLines = MENUS->itemCount;
                    if (((Battle *)b2)->counters[0].id != 0xFFFF) {
                        for (j = 0; j < 0x39; j++, it++) {
                            if (it->id == 0xFFFF) {
                                break;
                            }
                            sub_0203d840(sub_0203d528((s16)it->id), MENU(j));
                            for (k = 0; k < 0x20; k++) {
                                if (MENU(j)[k] == 0xFFFF) {
                                    break;
                                }
                            }
                            MENUS->itemCount++;
                            MENUS->itemLines++;
                            MENUPTR(j) = MENU(j);
                            MENUID(j) = j;
                        }
                        {
                            s20.w = 0;
                            s20.h.hi = -8;
                            sfc.w = 0;
                            func_ov02_0222E15C(1, s20, sfc, 0x11, 0);
                            sub_02058f78(1, 0x1D, s20, sfc, 0x10, 0);
                        }
                        g_Battle->unk686C = 0x11;
                        Battle_AddPair(1, 0);
                        sub_02049d94(2, 0, 1, 3);
                        g_Battle->unk6870 = 0x21;
                        g_Battle->unk6875 = 0xC;
                        t->unk1F = 0x22;
                        t->unk1D = 0x2E;
                    } else {
                        Battle_AddPair(4, 0);
                    }
                } else if (MENUS->command == 4) {
                    {
                        s24.w = 0;
                        s24.h.hi = 8;
                        s100.w = 0;
                        func_ov02_02231DD0(s24, s100, 4, 0xC, 2);
                    }
                    {
                        s28.w = 0;
                        s28.h.hi = -8;
                        s104.w = 0;
                        func_ov02_0222E15C(1, s28, s104, 0x11, 0xC);
                        sub_02058f78(1, 0x1D, s28, s104, 0x10, 0xC);
                    }
                    g_Battle->unk6870 = 0x23;
                    g_Battle->unk6875 = 0xC;
                    t->unk1F = 0x27;
                    t->unk1D = 0x2E;
                    Battle_AddPair(1, 0);
                    g_Battle->unk686C = 9;
                } else if (MENUS->command == 3) {
                    {
                        s2c.w = 0;
                        s2c.h.hi = 8;
                        s108.w = 0;
                        func_ov02_02231DD0(s2c, s108, 3, 0xC, 2);
                    }
                    {
                        s30.w = 0;
                        s30.h.hi = -8;
                        s10c.w = 0;
                        func_ov02_0222E15C(1, s30, s10c, 0x11, 0x22);
                        sub_02058f78(1, 0x1D, s30, s10c, 0x10, 0x22);
                    }
                    g_Battle->unk6870 = 0x22;
                    g_Battle->unk6875 = 0xC;
                    t->unk1F = 0x28;
                    t->unk1D = 0x2E;
                    g_Battle->unk686A = 2;
                    func_ov02_0223A9D8(0, t->turnHead);
                    MENUS->targets[0] = 0;
                    MENUS->pick = 0;
                    Battle_AddPair(1, 0);
                    g_Battle->unk686C = 0x28;
                }
                MENUS->blinkUp = MENUS->blinkDown = 0;
                goto tail;
            }
        }
        if (MENUS->command != prev) {
            Battle_AddPair(0, 0);
            if (MENUS->command < 0) {
                MENUS->command = 4;
            } else if (MENUS->command >= 5) {
                MENUS->command = 0;
            }
            MENUS->line = MENUS->scroll = MENUS->row = 0;
            s34.w = 0;
            s34.h.hi = -0x10;
            s110.w = 0;
            sub_02058f78(0, MENUS->command + 0x1F, s34, s110, 1, 0);
            s34.h.lo = 0;
            s34.h.hi = 0x10;
            sub_02058f78(0, prev + 0x1F, s34, s110, 1, 0);
        }
        break;
    }
    case 3: {
        s32 act;

        s32 cur;
        u8 tgm;
        s32 n3;
        if (g_Battle->unk686C > 0) {
            g_Battle->unk686C = g_Battle->unk686C - 1;
            if (g_Battle->unk686C == 0) {
                UnitCore *c;
                sub_0204b62c(1, 0, 0);
                sub_0204a8e0(1, 0, 0, 0x40, 0x20, 0);
                {
                    u8 *res = sub_0204f2c8(2);
                    l.lines = MENUS->menuPtr;
                    l.ids = MENUS->menuId;
                    l.unk8 = 1;
                    l.unk9 = 0xB;
                    l.unkA = 0x96;
                    l.unkC = *(u16 *)(res + 2);
                    l.unkE = -1;
                    l.rows = MENUS->moveLines >= 3 ? 3 : MENUS->moveLines;
                    l.count = MENUS->moveLines;
                    l.pos = data_02254480;
                    l.unk18 = 0;
                    l.first = MENUS->scroll;
                    l.text = &g_Battle->unk4E94[24];
                    l.unk24 = 0xFF;
                    for (n3 = 0; n3 < 8; n3++) {
                        l.unk25[n3] = 0;
                    }
                    MENUS->list = sub_0205fb14(&l);
                }
                sub_02058eb8(0);
                if (MENUS->moveLines > 3) {
                    sub_02058b9c(0x1C, 0x90, 0x87, 0xF, 0, 0x29);
                    sub_02058b9c(0x1E, 0x90, 0xBA, 0xF, 0, 0x2A);
                }
                if (MENUS->scroll != 0) {
                    sub_02058eb8(0x29);
                }
                {
                    n8 = MENUS->moveLines - 3;
                    if (n8 < 0) {
                        n8 = 0;
                    }
                    if (MENUS->scroll < n8) {
                        sub_02058eb8(0x2A);
                    }
                }
                c = &GetUnit(TURN_FIGHTER)->core;
                func_ov02_02239878(CORE_MV(c, MENUS->line).id);
                func_ov02_0223995C(CORE_MV(c, MENUS->line).id);
                func_ov02_0222F240();
                func_ov02_02239F80(CORE_MV(c, MENUS->line).id);
            }
            break;
        }
        act = 0;
        res = act;
        if (!(sub_02080abc() & 3)) {
            touch = sub_02055d70(data_022547A0, 9);
            cnt = touch & 0xFF;
            if (cnt != 0xFF) {
                if ((s32)cnt < 5) {
                    if (MENUS->command != cnt) {
                        act = 2;
                        Battle_AddPair(0, 0);
                        s1e8.h.hi = 0x10;
                        s114.w = 0;
                        s1e8.h.lo = res;
                        sub_02058f78(0, MENUS->command + 0x1F, s1e8, s114, 1, 0);
                        s1e8.h.hi = -0x10;
                        s1e8.h.lo = res;
                        sub_02058f78(0, cnt + 0x1F, s1e8, s114, 1, 0);
                        MENUS->command = cnt;
                        MENUS->line = MENUS->scroll = MENUS->row = res;
                    }
                }
                g_Battle->unk6897 = 1;
            }
        }
        cur = MENUS->line;
        if (!(sub_02080aac() & 0xC0)) {
            touch = sub_02055d70(data_022545F0, 3);
            if (act == 0) {
                if ((touch >> 8) != 0xFF) {
                    s32 hi = touch >> 8;
                    s32 idx = hi + MENUS->scroll;
                    if (CORE_MV(core, idx).noMp == 0) {
                        MENUS->line = idx;
                        act = 1;
                        MENUS->row = hi;
                    } else {
                        Battle_AddPair(4, 0);
                    }
                    g_Battle->unk6897 = 1;
                } else if ((touch & 0xFF) != 0xFF) {
                    s32 idx = (touch & 0xFF) + MENUS->scroll;
                    if (idx < MENUS->moveLines) {
                        MENUS->line = idx;
                        MENUS->row = touch;
                    }
                    g_Battle->unk6897 = 1;
                } else {
                    if (MENUS->scroll >= 1 && sub_02058e28(0x29) == 1 && sub_0202bfe0(0x29) == 1) {
                        MENUS->scroll = MENUS->scroll - 1;
                        MENUS->line = MENUS->line - 1;
                    }
                    if (MENUS->scroll < MENUS->moveLines - 3 && sub_02058e28(0x2A) == 1 &&
                        sub_0202bfe0(0x2A) == 1) {
                        MENUS->scroll = MENUS->scroll + 1;
                        MENUS->line = MENUS->line + 1;
                    }
                }
            }
        }
        if (act == 0) {
            if (sub_02080abc() & 0x201) {
                if (CORE_MV(core, MENUS->line).noMp == 0) {
                    act = 1;
                } else {
                    Battle_AddPair(4, 0);
                }
            } else if (sub_02080abc() & 2) {
                act = 2;
            } else if ((touch >> 8) == 0xFF && (touch & 0xFF) == 0xFF) {
                if (sub_02080aec() & 0x40) {
                    if (MENUS->line == 0) {
                        MENUS->line = MENUS->moveLines;
                    }
                    res = 0x40;
                    MENUS->line = MENUS->line - 1;
                } else if (sub_02080aec() & 0x80) {
                    res = 0x80;
                    MENUS->line = MENUS->line + 1;
                    if (MENUS->moveLines <= MENUS->line) {
                        MENUS->line = 0;
                    }
                }
            }
        }
        for (;;) {
            if (act != 1) {
                break;
            }
            if (MENUS->line != cur) {
                act = 0;
                continue;
            }
            Battle_AddPair(1, 0);
            {
                u16 tg = CORE_MV(core, MENUS->line).attr;
                MENUS->picks = (tg & 0x700) >> 8;
                tgm = tg & 0x1F;
            }
            MENUS->pick = 0;
            for (n3 = 0; n3 < 5; n3++) {
                MENUS->targets[n3] = 0;
            }
            cnt = 0;
            if (CORE_MV(core, MENUS->line).attr & 0x40) {
                g_Battle->unk6869 = 0;
                if (CORE_MV(core, MENUS->line).attr & 0x80) {
                    u8 best;
                    g_Battle->unk686A = 1;
                    for (n3 = 0; n3 < 3; n3++) {
                        k = g_Battle->formation[0][n3];
                        if (k != -1) {
                            BattleUnit *u = &g_Battle->units[k];
                            if (u->unk0 != -1 && (u->unk1 & tgm)) {
                                cnt++;
                            }
                        }
                    }
                    best = tgm;
                    for (;;) {
                        if (tgm & 0x10) {
                            break;
                        }
                        tgm <<= 1;
                    }
                    for (;;) {
                        aa = 0;
                        for (j = 0; j < 3; j++) {
                            k = g_Battle->formation[0][j];
                            if (k != -1) {
                                BattleUnit *u = &g_Battle->units[k];
                                if (u->unk0 != -1 && (u->unk1 & tgm)) {
                                    aa++;
                                }
                            }
                        }
                        if (cnt < aa) {
                            cnt = aa;
                            best = tgm;
                        }
                        if (tgm & 1) {
                            break;
                        }
                        tgm >>= 1;
                    }
                    MENUS->targets[MENUS->pick] = best;
                    g_Battle->unk686B = 0;
                } else {
                    MoveRecord *md;
                    g_Battle->unk686A = cnt;
                    md = sub_02032e4c((u16)CORE_MV(core, MENUS->line).id);
                    {
                        u16 kind = md->t.w.scope;
                        if (kind == 0) {
                            MENUS->targets[MENUS->pick] = tgm;
                        } else if (kind == 1) {
                            MENUS->targets[MENUS->pick] = f->unk1;
                        } else if (kind == 2) {
                            touch = f->unk1;
                            if (!(touch & 0x10)) {
                                touch = (u8)(touch | (touch << 1));
                            }
                            if (!(touch & 1)) {
                                touch = (u8)(touch | (touch >> 1));
                            }
                            MENUS->targets[MENUS->pick] = touch;
                        }
                    }
                }
            } else {
                g_Battle->unk6869 = 1;
                if (CORE_MV(core, MENUS->line).attr & 0x80) {
                    const Battle *gb; /* only read here */
                    s32 d;
                    s32 jj;
                    u8 a3;
                    const BattleUnit *u;
                    g_Battle->unk686A = 1;
                    gb = g_Battle;
                    touch = cnt;
                    for (d = 0; d < 5; d++) {
                        if (d & 1) {
                            for (k = 0; k < d; k++) {
                                if (tgm & 0x10) {
                                    break;
                                }
                                tgm <<= 1;
                            }
                        } else {
                            for (k = 0; k < d; k++) {
                                if (tgm & 1) {
                                    break;
                                }
                                tgm >>= 1;
                            }
                        }
                        a3 = 0;
                        for (jj = 6, u = &gb->units[6]; jj < 12; jj++, u++) {
                            if (u->unk0 != -1 && (u->unk1 & tgm) && u->core.hp > 0) {
                                a3++;
                            }
                        }
                        if (cnt < a3) {
                            cnt = a3;
                            touch = tgm;
                        }
                    }
                    MENUS->targets[MENUS->pick] = touch;
                    g_Battle->unk686B = 0;
                } else {
                    MENUS->targets[MENUS->pick] = tgm;
                    g_Battle->unk686A = cnt;
                }
                {
                    u8 n = 0;
                    s16 sum = 0;
                    s16 r;
                    BattleMenus *b = MENUS;
                    for (j = 0; j < 5; j++) {
                        if (b->targets[b->pick] & (0x10 >> j)) {
                            n++;
                            sum += data_0225446C[j];
                        }
                    }
                    r = sub_02028d40(sum, n);
                    ((Battle *)b)->unk4868.w = 0;
                    g_Battle->unk4864.w = g_Battle->unk4868.w;
                    g_Battle->unk4864.h.hi = (s16)r - data_ov02_0218A870.unk0.h.hi;
                    g_Battle->unk4864.w = g_Battle->unk4864.w / 5;
                    g_Battle->unk4868.h.hi = 0x3C - data_ov02_0218A870.unk8.h.hi;
                    g_Battle->unk4868.w = g_Battle->unk4868.w / 5;
                    g_Battle->unk486C = 5;
                    g_Battle->unk485E = 2;
                }
                {
                    BG0(p8C)->unk218 = sub_0204a32c(0, -1, BG0(p8C)->out[1]);
                    prm.layer = 0;
                    prm.pal = BG0(p8C)->unk218;
                    prm.unk4 = 0xF;
                    prm.x0 = prm.y0 = prm.unkA = prm.unkC = 0;
                    prm.x1 = prm.w = 0x40;
                    prm.y1 = prm.h = 0x20;
                    prm.data = &BG0(p8C)->out[2]->unkC;
                    sub_0204a3a4(&prm);
                }
                func_ov02_0222AD84(1, 0x38, 0x10, 8);
                g_Battle->unk486E = 1;
            }
            {
                s38.w = 0;
                s38.h.hi = 8;
                s118.w = 0;
                func_ov02_02231DD0(s38, s118, 0, 6, 2);
            }
            sub_02058dcc(0);
            {
                s11c.w = 0;
                s11c.h.hi = 8;
                s3c.w = 0;
                sub_02058f78(1, 0x27, s3c, s11c, 9, 0);
                sub_02058f78(1, 0x28, s3c, s11c, 9, 0);
            }
            if (MENUS->moveLines > 3) {
                sub_02058dcc(0x29);
                sub_02058dcc(0x2A);
            }
            sub_0205fc44(MENUS->list);
            sub_0204a8e0(1, 0, 0, 0x20, 0x20, 0);
            func_ov02_02239F3C();
            {
                s40.w = 0;
                s40.h.hi = -8;
                s120.w = 0;
                func_ov02_0222E15C(1, s40, s120, 0x11, 0);
                sub_02058f78(1, 0x1D, s40, s120, 0x10, 0);
            }
            g_Battle->unk686C = 0x11;
            t->unk1D = 4;
            goto c3_blink;
        }
        if (act == 2) {
            Battle_AddPair(3, 0);
            sub_02058dcc(0);
            {
                s124.w = 0;
                s124.h.hi = 8;
                s44.w = 0;
                sub_02058f78(1, 0x27, s44, s124, 9, 0);
                sub_02058f78(1, 0x28, s44, s124, 9, 0);
            }
            if (MENUS->moveLines > 3) {
                sub_02058dcc(0x29);
                sub_02058dcc(0x2A);
            }
            sub_0205fc44(MENUS->list);
            sub_0204a8e0(1, 0, 0, 0x40, 0x20, 0);
            func_ov02_0223A594();
            func_ov02_02239F3C();
            func_ov02_0222EE58();
            g_Battle->unk686C = 9;
            t->unk1D = 6;
            goto c3_blink;
        }
        if (MENUS->line != cur) {
            UnitCore *c;
            Battle_AddPair(0, 0);
            for (j = 0; j < 3; j++) {
                sub_02051bc4((u8 *)g_Battle->unk4E94 + (j + 0x18) * 0x28);
            }
            if (res == 0x40) {
                if (cur < MENUS->line) {
                    if (MENUS->moveLines < 3) {
                        MENUS->row = MENUS->moveLines - 1;
                    } else {
                        s32 s;
                        MENUS->row = 2;
                        s = MENUS->moveLines - 3;
                        if (s > 0) {
                            MENUS->scroll = s;
                        }
                    }
                } else if (MENUS->row == 0) {
                    MENUS->scroll = MENUS->scroll - 1;
                } else if (MENUS->row != 0) {
                    MENUS->row = MENUS->row - 1;
                }
            } else if (res == 0x80) {
                if (MENUS->line < cur) {
                    MENUS->row = MENUS->scroll = 0;
                } else if (MENUS->row == 2) {
                    MENUS->scroll = MENUS->scroll + 1;
                } else if (MENUS->row < 2) {
                    MENUS->row = MENUS->row + 1;
                }
            }
            k = MENUS->row;
            sub_02058f3c(0, data_022544C8[k].x, data_022544C8[k].y);
            MENUS->blinkUp = 0;
            sub_0205ffa0(MENUS->list, MENUS->scroll);
            sub_0205ffb8(MENUS->list);
            if (MENUS->scroll != 0) {
                sub_02058eb8(0x29);
            } else {
                sub_02058f10(0x29);
            }
            {
                n8 = MENUS->moveLines - 3;
                if (n8 < 0) {
                    n8 = 0;
                }
                if (MENUS->scroll < n8) {
                    sub_02058eb8(0x2A);
                } else {
                    sub_02058f10(0x2A);
                }
            }
            c = &GetUnit(TURN_FIGHTER)->core;
            func_ov02_02239878(CORE_MV(c, MENUS->line).id);
            func_ov02_0223995C(CORE_MV(c, MENUS->line).id);
            func_ov02_02239F80(CORE_MV(c, MENUS->line).id);
        }
        sub_02058eb8(0);
    c3_blink: {
            if (MENUS->blinkUp & 0x80) {
                MENUS->blinkUp = MENUS->blinkUp - 1;
                s48.w = -0x4000;
                if ((MENUS->blinkUp & ~0x80) == 0) {
                    MENUS->blinkUp = MENUS->blinkUp & ~0x80;
                }
            } else {
                MENUS->blinkUp = MENUS->blinkUp + 1;
                s48.w = 0x4000;
                if (MENUS->blinkUp > 0xF) {
                    MENUS->blinkUp = MENUS->blinkUp | 0x80;
                }
            }
            s128.w = 0;
            sub_02058f78(0, 0, s48, s128, 1, 0);
            if (MENUS->blinkDown & 0x80) {
                MENUS->blinkDown = MENUS->blinkDown - 1;
                s12c.w = 0x4000;
                if ((MENUS->blinkDown & ~0x80) == 0) {
                    MENUS->blinkDown = MENUS->blinkDown & ~0x80;
                }
            } else {
                MENUS->blinkDown = MENUS->blinkDown + 1;
                s12c.w = -0x4000;
                if (MENUS->blinkDown > 0xF) {
                    MENUS->blinkDown = MENUS->blinkDown | 0x80;
                }
            }
            s4c.w = 0;
            sub_02058f78(0, 0x29, s4c, s12c, 1, 0);
            s12c.w *= -1;
            sub_02058f78(0, 0x2A, s4c, s12c, 1, 0);
        }
        break;
    }
    case 4:
        if (g_Battle->unk686C > 0) {
            g_Battle->unk686C = g_Battle->unk686C - 1;
            if (g_Battle->unk686C == 0) {
                {
                    s50.w = 0;
                    s130.w = 0;
                    s50.h.hi = -8;
                    sub_02058b9c(0x10, 0x100, 0x18, 0xD, 0, 0x24);
                    sub_02058eb8(0x24);
                    sub_02058f78(0, 0x24, s50, s130, 8, 0);
                    sub_02058b9c(0x12, 0x100, 0x30, 0xD, 0, 0x25);
                    sub_02058eb8(0x25);
                    sub_02058f78(0, 0x25, s50, s130, 8, 2);
                }
                g_Battle->unk686C = 8;
                if (g_Battle->unk6869 == 0) {
                    sub_02049d94(0, 1, 2, 3);
                    func_ov01_021FECB8(3, 0);
                    func_ov02_0222AD84(1, 0x32, 0xA, 0xC);
                    g_Battle->unk48A1 = 1;
                    g_Battle->unk48A2 = 0;
                    g_Battle->unk48A3 = 1;
                    g_Battle->unk686C = 8;
                } else {
                    func_ov02_0223B0C0();
                }
                t->unk1D = 5;
            }
        }
        break;
    case 5: {
        u8 m;
        s32 moved;
        s32 act;
        s32 touch;
        if (MENUS->picks >= 2 && g_Battle->unk4E8D == 0) {
            func_ov02_0222CBD0(0x13 - MENUS->picks + MENUS->pick, 0);
            sub_02059024(0x2B, 1);
        }
        moved = 0;
        m = MENUS->targets[MENUS->pick];
        if (g_Battle->unk686C == 0 && g_Battle->unk686A == 1) {
            if (g_Battle->unk6869 == 0) {
                s32 sel;
                touch = sub_02055d70(data_02254670, 5);
                sel = touch & 0xFF;
                if (sel != 0xFF) {
                    if (!(m & (0x10 >> sel))) {
                        for (i = 0; i < 5; i++) {
                            if (m & (0x10 >> i)) {
                                fa = i;
                                break;
                            }
                        }
                        do {
                            if (sel < fa) {
                                m <<= 1;
                            } else if (fa < sel) {
                                m >>= 1;
                            }
                        } while (!(m & (0x10L >> sel)));
                        moved = 1;
                    }
                    g_Battle->unk6897 = 1;
                }
                if (sub_02080aec() & 0x20) {
                    if (!(m & 0x10)) {
                        m <<= 1;
                        moved = 1;
                    }
                } else if (sub_02080aec() & 0x10) {
                    if (!(m & 1)) {
                        m >>= 1;
                        moved = 1;
                    }
                }
            } else if ((sub_02080aec() & 0x20) ||
                       (sub_0208116c() != 0 && sub_0208118c() < 0x80 && sub_0208119c() > 0x30)) {
                if (sub_02080aec() & 0x20) {
                    g_Battle->unk686B = 0;
                }
                if (!(m & 0x10)) {
                    if (!(g_Battle->unk686B & 3)) {
                        m <<= 1;
                        moved = 1;
                    }
                }
                g_Battle->unk686B++;
            } else if ((sub_02080aec() & 0x10) ||
                       (sub_0208116c() != 0 && sub_0208118c() > 0x80 && sub_0208119c() > 0x30)) {
                if (sub_02080aec() & 0x10) {
                    g_Battle->unk686B = 0;
                }
                if (!(m & 1)) {
                    if (!(g_Battle->unk686B & 3)) {
                        m >>= 1;
                        moved = 1;
                    }
                }
                g_Battle->unk686B++;
            }
        }
        act = 0;
        if (g_Battle->unk686C == 0) {
            touch = sub_02055d70(data_02254768, 3);
            if ((touch >> 8) != 0xFF) {
                if ((touch >> 8) < 2) {
                    if ((touch >> 8) == 0) {
                        act = 1;
                    } else {
                        act = 2;
                    }
                }
                g_Battle->unk6897 = 1;
            }
            if ((touch & 0xFF) != 0xFF) {
                g_Battle->unk6897 = 1;
            }
            if (sub_02080abc() & 0x201) {
                act = 1;
            } else if (sub_02080abc() & 2) {
                act = 2;
            }
        }
        if (g_Battle->unk686C > 0) {
            g_Battle->unk686C = g_Battle->unk686C - 1;
            act = 0;
            if (g_Battle->unk686C == 0) {
                if (g_Battle->unk6869 == 0) {
                    func_ov02_0223A768(MENUS->targets[MENUS->pick], act);
                }
                if (g_Battle->unk686A == 0) {
                    g_Battle->unk485E = 3;
                }
            }
        }
        if (act == 1) {
            s32 n;
            moved = 0;
            prev = g_Battle->unk6869;
            cnt = MENUS->targets[MENUS->pick];
            j = 0;
            n = prev == 0 ? 3 : 6;
            for (; j < n; j++) {
                k = prev == 0 ? g_Battle->formation[0][j] : g_Battle->formation[1][j];
                if (k != -1) {
                    BattleUnit *u = &g_Battle->units[k];
                    if (u->unk0 != -1 && (u->unk1 & cnt)) {
                        if (prev == 1) {
                            if (u->core.hp > 0 || u->core.maxHp < 0) {
                                moved = 1;
                                break;
                            }
                        } else {
                            moved = 1;
                            break;
                        }
                    }
                }
            }
            if (moved != 1) {
                break;
            }
            MENUS->pick++;
            if (MENUS->picks <= MENUS->pick) {
                t->unk1F = 9;
                if (g_Battle->unk6869 == 0) {
                    func_ov02_0223A988();
                } else {
                    func_ov02_0223B220();
                }
            } else {
                t->unk1F = 5;
                s54.w = 0;
                s54.h.hi = 0x10;
                MENUS->targets[MENUS->pick] = cnt;
                s134.w = 0;
                sub_02058f78(0, 0x24, s54, s134, 1, 0xC);
                g_Battle->unk686C = 0xC;
            }
            Battle_AddPair(1, 0);
            func_ov02_0222CD38();
            {
                Sprite *s = sub_02058e64(0x24);
                sub_02058f3c(0x24, s->x.h.hi - 0x10, s->y.h.hi);
            }
            g_Battle->unk6870 = 0x24;
            g_Battle->unk6875 = 0xC;
            t->unk1D = 0x2E;
        } else if (act == 2 && moved == 0) {
            Battle_AddPair(3, 0);
            if (g_Battle->unk6869 != 1) {
                func_ov02_0223A988();
            }
            {
                Sprite *s = sub_02058e64(0x25);
                sub_02058f3c(0x25, s->x.h.hi - 0x10, s->y.h.hi);
            }
            if (MENUS->picks >= 2) {
                func_ov02_0222CD38();
            }
            if (MENUS->command == 0) {
                t->unk1F = 7;
            } else if (MENUS->command == 2) {
                t->unk1F = 0x24;
            }
            if (g_Battle->unk6869 == 1) {
                func_ov02_0223B220();
            }
            g_Battle->unk6870 = 0x25;
            g_Battle->unk6875 = 0xC;
            t->unk1D = 0x2E;
        } else if (moved == 1) {
            BattleMenus *b;
            Battle_AddPair(0xD, 0);
            MENUS->targets[MENUS->pick] = m;
            b = MENUS;
            if (((Battle *)b)->unk6869 == 1) {
                u8 cnt = 0;
                s16 sum = 0;
                s32 r;
                for (j = 0; j < 5; j++) {
                    if (b->targets[b->pick] & (0x10 >> j)) {
                        cnt++;
                        sum += data_0225446C[j];
                    }
                }
                r = sub_02028d40(sum, cnt);
                ((Battle *)b)->unk4868.w = 0;
                g_Battle->unk4864.w = g_Battle->unk4868.w;
                g_Battle->unk4864.h.hi = (s16)r - data_ov02_0218A870.unk0.h.hi;
                g_Battle->unk4864.w = g_Battle->unk4864.w / 5;
                g_Battle->unk486C = 5;
                g_Battle->unk485E = 2;
            } else if (g_Battle->unk6869 == 0) {
                func_ov02_0223A988();
                func_ov02_0223A768(MENUS->targets[MENUS->pick], 0);
            }
        } else if (!(sub_02080aac() & 0x30)) {
            if (sub_02080aac() & 0x40) {
                g_Battle->unk4864.w = g_Battle->unk4868.w = 0;
                g_Battle->unk4868.h.hi = -2;
                g_Battle->unk486C = 1;
                g_Battle->unk485E = 2;
            } else if (sub_02080aac() & 0x80) {
                g_Battle->unk4864.w = g_Battle->unk4868.w = 0;
                g_Battle->unk4868.h.hi = 2;
                g_Battle->unk486C = 1;
                g_Battle->unk485E = 2;
            }
        } else if (g_Battle->unk686A == 0 && g_Battle->unk6869 == 1) {
            if (sub_02080aac() & 0x20) {
                g_Battle->unk4864.w = g_Battle->unk4868.w = 0;
                g_Battle->unk4864.h.hi = -2;
                g_Battle->unk486C = 1;
                g_Battle->unk485E = 2;
            } else if (sub_02080aac() & 0x10) {
                g_Battle->unk4864.w = g_Battle->unk4868.w = 0;
                g_Battle->unk4864.h.hi = 2;
                g_Battle->unk486C = 1;
                g_Battle->unk485E = 2;
            }
        }
        break;
    }
    case 6:
        g_Battle->unk686C = g_Battle->unk686C - 1;
        if (g_Battle->unk686C <= 0) {
            g_Battle->unk686C = 0x29;
            t->unk1D = 2;
        }
        break;
    case 7:
        {
            s58.w = 0;
            s58.h.hi = 8;
            s138.w = 0;
            sub_02058f78(1, 0x24, s58, s138, 8, 0);
            sub_02058f78(1, 0x25, s58, s138, 0xA, 2);
        }
        g_Battle->unk485E = 0;
        g_Battle->unk486E = 0;
        if (g_Battle->unk6869 == 0) {
            sub_02049d94(2, 0, 1, 3);
            func_ov01_021FECB8(2, 0);
            func_ov02_0223A988();
            g_Battle->unk48A1 = 2;
            g_Battle->unk48A2 = 0;
            g_Battle->unk48A3 = 8;
        } else {
            sub_0204ba04(0);
            sub_0204a8e0(0, 0, 0, 0x40, 0x20, 0);
        }
        func_ov02_0223A9D8(0, t->turnHead);
        func_ov02_0222AE50();
        g_Battle->unk686A = 2;
        g_Battle->unk686C = 0xA;
        t->unk1D = 8;
        break;
    case 8:
        if (g_Battle->unk686C > 0) {
            g_Battle->unk686C = g_Battle->unk686C - 1;
            if (g_Battle->unk686C == 0) {
                {
                    s5c.w = 0;
                    s5c.h.hi = -8;
                    s13c.w = 0;
                    func_ov02_02231AF4(s5c, s13c, 0, 0);
                }
                ShowCursor(data_022544C8[MENUS->row].x, data_022544C8[MENUS->row].y);
                MENUS->blinkUp = MENUS->blinkDown = 0;
                func_ov02_0222D774(-0x88, 0xA0);
                {
                    s60.w = 0;
                    s60.h.hi = 8;
                    s140.w = 0;
                    func_ov02_0222E15C(0, s60, s140, 0x11, 0);
                    sub_02058b9c(0x26, -0x88, 0xC0, 0xF, 0, 0x1D);
                    sub_02058eb8(0x1D);
                    sub_02058f78(0, 0x1D, s60, s140, 0x11, 0);
                }
                sub_02058b9c(0x40, 0x6C, 0x100, 0xF, 0, 0x27);
                sub_02058eb8(0x27);
                sub_02058b9c(0x42, 0xC8, 0x100, 0xF, 0, 0x28);
                sub_02058eb8(0x28);
                {
                    s144.w = 0;
                    s144.h.hi = -8;
                    s64.w = 0;
                    sub_02058f78(0, 0x27, s64, s144, 9, 0);
                    sub_02058f78(0, 0x28, s64, s144, 9, 0);
                }
                sub_02059024(0x27, 1);
                sub_02059024(0x28, 1);
                g_Battle->unk686C = 0x11;
                t->unk1D = 3;
            }
        }
        break;
    case 9:
        if (g_Battle->unk6869 == 0) {
            func_ov02_0223A988();
        } else {
            sub_0204ba04(0);
            sub_0204a8e0(0, 0, 0, 0x40, 0x20, 0);
        }
        g_Battle->unk686A = 2;
        func_ov02_0223A9D8(0, t->turnHead);
        func_ov02_0222AE50();
        {
            s68.w = 0;
            s68.h.hi = 8;
            s148.w = 0;
            sub_02058f78(1, 0x24, s68, s148, 9, 0);
            sub_02058f78(1, 0x25, s68, s148, 8, 2);
        }
        g_Battle->unk686C = 0xA;
        t->unk1D = 0x2F;
        break;
    case 10:
        if (g_Battle->unk686C > 0) {
            g_Battle->unk686C = g_Battle->unk686C - 1;
            if (g_Battle->unk686C == 0) {
                if (g_Battle->unk48A2 != 4) {
                    g_Battle->unk48A1 = 1;
                    g_Battle->unk48A2 = 1;
                    g_Battle->unk48A3 = 1;
                    sub_02049d94(0, 1, 2, 3);
                    func_ov01_021FECB8(3, 0);
                    sub_02058b9c(0x12, 0x100, 0x48, 0xD, 0, 0x25);
                    sub_02058eb8(0x25);
                    s6c.w = 0;
                    s6c.h.hi = -8;
                    s14c.w = 0;
                    sub_02058f78(0, 0x25, s6c, s14c, 8, 0);
                    if (g_Battle->unk5754 >= 4) {
                        sub_02058b9c(0xA, 0x100, 0x60, 0xD, 0, 0x26);
                        sub_02058eb8(0x26);
                        sub_02058f78(0, 0x26, s6c, s14c, 8, 2);
                    }
                    g_Battle->unk686C = 8;
                } else {
                    g_Battle->unk686C = 1;
                }
                t->unk1D = 0xB;
            }
        }
        break;
    case 11: {
        s32 touch;
        s32 hi;
        s32 act;
        u8 m;
        s32 h1;
        if (g_Battle->unk686C > 0) {
            g_Battle->unk686C = g_Battle->unk686C - 1;
            if (g_Battle->unk686C > 0) {
                break;
            }
            {
                func_ov02_022291E8(0, row);
                func_ov02_02228F10(row);
            }
            func_ov02_0223A62C(g_Battle->formation[0][0]);
        }
        j = 0;
        act = j;
        m = MENUS->unk688F;
        h1 = sub_02055d70(&data_02254768[3], 3) >> 8;
        if (h1 != 0xFF) {
            if (h1 < 2) {
                if (h1 == 0) {
                    act = 2;
                } else if (g_Battle->unk5754 >= 4) {
                    act = 3;
                }
            }
            g_Battle->unk6897 = 1;
        }
        touch = sub_02055d70(data_02254670, 5);
        hi = touch >> 8;
        if (hi != 0xFF) {
            if (MENUS->unk6890 & (0x10 >> hi)) {
                MENUS->unk688F = 0x10 >> hi;
                act = 1;
            }
            g_Battle->unk6897 = 1;
        } else if ((touch & 0xFF) != 0xFF) {
            s32 lo = touch & 0xFF;
            if ((MENUS->unk6890 & (0x10 >> lo)) && (0x10 >> lo) != m) {
                m = 0x10 >> lo;
                j = 1;
            }
            g_Battle->unk6897 = 1;
        }
        if (sub_02080abc() & 0x201) {
            act = 1;
        } else if (sub_02080abc() & 2) {
            act = 2;
        } else if ((sub_02080abc() & 0x400) && g_Battle->unk5754 >= 4) {
            act = 3;
        } else if (hi == 0xFF && (touch & 0xFF) == 0xFF) {
            if (sub_02080aec() & 0x20) {
                if (!(m & 0x10)) {
                    s32 one = 1;
                    do {
                        m <<= 1;
                        if (MENUS->unk6890 & m) {
                            j = 1;
                            break;
                        }
                    } while (!(m & 0x10) && one);
                }
            } else if (sub_02080aec() & 0x10) {
                while (!(m & 1)) {
                    m >>= 1;
                    if (MENUS->unk6890 & m) {
                        j = 1;
                        break;
                    }
                }
            }
        }
        if (act == 1) {
            Battle_AddPair(1, 0);
            s70.w = 0;
            s1e4.h.hi = -3;
            s1e4.h.lo = 0;
            sub_0205a134(0, f->unk0, s70, s1e4, 0x10, 0);
            g_Battle->unk6896 = 0x1E;
            t->unk1D = 0xC;
            func_ov02_0223A738();
        } else if (act == 2) {
            Battle_AddPair(3, 0);
            {
                Sprite *s = sub_02058e64(0x25);
                sub_02058f3c(0x25, s->x.h.hi - 0x10, s->y.h.hi);
            }
            g_Battle->unk6870 = 0x25;
            g_Battle->unk6875 = 0xC;
            t->unk1F = 0x1D;
            t->unk1D = 0x2E;
        } else if (act == 3) {
            Battle_AddPair(1, 0);
            g_Battle->unk703E = f->unk0;
            g_Battle->unk703F = g_Battle->formation[0][3];
            {
                Sprite *s = sub_02058e64(0x26);
                sub_02058f3c(0x26, s->x.h.hi - 0x10, s->y.h.hi);
            }
            {
                Split32 p, q;
                s74.w = 0;
                s74.h.hi = 8;
                s150.w = 0;
                sub_02058f78(1, 0x26, s74, s150, 0xA, 0xC);
                sub_02058f78(1, 0x25, s74, s150, 8, 0xA);
            }
            g_Battle->unk686C = 9;
            g_Battle->unk6870 = 0x26;
            g_Battle->unk6875 = 0xC;
            t->unk1F = 0x10;
            t->unk1D = 0x2E;
            func_ov02_0223A738();
        } else if (j == 1) {
            Battle_AddPair(0, 0);
            MENUS->unk688F = m;
        }
        sub_0201a0e8(bg2->colors, bg2->out[0]->unkC, 0x20);
        if (act != 3) {
            for (i = 0; i < 5; i++) {
                if (m & (0x10 >> i)) {
                    u16 c = (bg2->colors + 3)[i].a;
                    u16 gg = (c & 0x3E0) >> 5;
                    u16 bb = (c & 0x7C00) >> 10;
                    (bg2->colors + 3)[i].a = (bb << 10) | (gg << 5) | 0x1E;
                    break;
                }
            }
        }
        sub_0204cba0(0xB0, 0x10, bg2->colors);
        if (g_Battle->unk6896 & 0x80) {
            g_Battle->unk6896 = g_Battle->unk6896 - 2;
            if ((g_Battle->unk6896 & ~0x80) == 0) {
                g_Battle->unk6896 = g_Battle->unk6896 & ~0x80;
            }
        } else {
            g_Battle->unk6896 = g_Battle->unk6896 + 2;
            if (g_Battle->unk6896 >= 0x20) {
                g_Battle->unk6896 = 0x9C;
            }
        }
        break;
    }
    case 12:
        if (sub_0205a1a8(f->unk0) == 1) {

            s32 d;
            for (i = 0; i < 5; i++) {
                if (f->unk1 & (0x10 >> i)) {
                    aa = i;
                    break;
                }
            }
            for (i = 0; i < 5; i++) {
                if (MENUS->unk688F & (0x10 >> i)) {
                    bd = i;
                    break;
                }
            }
            s1e8.h.hi = bd < aa ? -4 : 4;
            s1e8.h.lo = 0;
            s154.w = 0;
            d = data_022546E8[bd].x - data_022546E8[aa].x;
            if (d < 0) {
                d = -d;
            }
            sub_0205a134(0, f->unk0, s1e8, s154, d / 4, 0);
            t->unk1D = 0xD;
        }
        break;
    case 13:
        if (sub_0205a1a8(f->unk0) == 1) {
            s1e4.h.hi = 3;
            s1e4.h.lo = 0;
            s78.w = 0;
            sub_0205a134(0, f->unk0, s78, s1e4, 0x10, 0);
            t->unk1D = 0xE;
        }
        break;
    case 14:
        if (sub_0205a1a8(f->unk0) == 1) {
            f->unk1 = MENUS->unk688F;
            {
                func_ov02_022291E8(0, row);
                func_ov02_02228F10(row);
            }
            func_ov02_0222907C(0);
            func_ov02_0223A62C(g_Battle->formation[0][0]);
            MENUS->unk6890 = 0x1F;
            for (j = 0; j <= 2; j++) {
                k = g_Battle->formation[0][j];
                if (k != -1) {
                    BattleUnit *u = &g_Battle->units[k];
                    if (u->unk0 != -1) {
                        MENUS->unk6890 &= ~u->unk1;
                    }
                }
            }
            for (j = 0; j < 5; j++) {
                if (MENUS->unk6890 & (0x10 >> j)) {
                    MENUS->unk688F = 0x10 >> j;
                    break;
                }
            }
            for (k = 0; k < 5; k++) {
                ids[k] = g_Battle->turns[t->turnHead + k].unit;
            }
            func_ov02_0222AC3C(t);
            for (k = 0; k < 5; k++) {
                if (ids[k] != g_Battle->turns[t->turnHead + k].unit) {
                    break;
                }
            }
            if (k < 5) {
                g_Battle->unk7110 = 1;
                g_Battle->unk7111 = 0;
            }
            t->unk1D = 0xF;
        }
        break;
    case 15:
        if (g_Battle->unk7110 == 0) {
            t->unk1D = 0xB;
        }
        break;
    case 16:
        if (g_Battle->unk686C > 0) {
            g_Battle->unk686C = g_Battle->unk686C - 1;
            break;
        }
        g_Battle->unk48A1 = 2;
        g_Battle->unk48A2 = 4;
        g_Battle->unk48A3 = 8;
        g_Battle->unk686C = 9;
        sub_02058b9c(0x12, 0x100, 0x30, 0xD, 0, 0x25);
        sub_02058eb8(0x25);
        {
            s7c.w = 0;
            s7c.h.hi = -8;
            s158.w = 0;
            sub_02058f78(0, 0x25, s7c, s158, 8, 0);
        }
        t->unk1D = 0x11;
        /* fallthrough */
    case 17:
        if (g_Battle->unk686C > 0) {
            g_Battle->unk686C = g_Battle->unk686C - 1;
            break;
        }
        g_Battle->unk48A1 = 1;
        g_Battle->unk48A2 = 2;
        g_Battle->unk48A3 = 8;
        for (i = 0; i < 5; i++) {
            if (f->unk1 & (0x10 >> i)) {
                g_Battle->unk7040 = i;
                break;
            }
        }
        func_ov02_0222AD84(1, 0x32, 0xA, 0xC);
        g_Battle->unk686C = 9;
        t->unk1D = 0x12;
        break;
    case 18: {
        s32 tries;
        s32 act;

        s32 touch;

        s32 id;
        if (g_Battle->unk686C > 0) {
            BattleUnit *u;
            g_Battle->unk686C = g_Battle->unk686C - 1;
            if (g_Battle->unk686C != 0) {
                break;
            }
            u = &g_Battle->units[g_Battle->unk703E];
            func_ov02_0223A988();
            func_ov02_0223A768(0, u->unk1);
            for (k = 3; k < 6; k++) {
                id = g_Battle->formation[0][k];
                if (id != -1 && g_Battle->units[id].core.hp > 0) {
                    g_Battle->unk703F = id;
                    break;
                }
            }
            g_Battle->unk7041 = k < 6 ? 1 : 0;
            func_ov02_0223A62C(g_Battle->formation[0][0]);
            break;
        }
        rc = 0;
        act = rc;
        mv18 = g_Battle->unk7040;
        if (g_Battle->unk7041 == 1) {
            if ((sub_02055d70(&data_02254768[6], 1) >> 8) != 0xFF) {
                act = 2;
            }
            g_Battle->unk6897 = 1;
        }
        touch = sub_02055d70(data_02254698, 5);
        i = touch >> 8;
        if (i != 0xFF) {
            for (k = 0; k < 3; k++) {
                id = g_Battle->formation[0][k];
                if (id != -1) {
                    BattleUnit *u = &g_Battle->units[id];
                    if (u->unk0 != -1 && (u->unk1 & (0x10 >> i))) {
                        g_Battle->unk703E = id;
                        g_Battle->unk7040 = mv18 = i;
                        act = 1;
                        break;
                    }
                }
            }
            g_Battle->unk6897 = 1;
        } else if ((i = touch & 0xFF) != 0xFF) {
            for (j = 0; j < 3; j++) {
                id = g_Battle->formation[0][j];
                if (id != -1) {
                    BattleUnit *u = &g_Battle->units[id];
                    if (u->unk0 != -1 && (u->unk1 & (0x10 >> i))) {
                        if (g_Battle->unk703E != id) {
                            g_Battle->unk703E = id;
                            g_Battle->unk7040 = mv18 = i;
                            rc = 1;
                        }
                        break;
                    }
                }
            }
            g_Battle->unk6897 = 1;
        }
        if (sub_02080abc() & 0x201) {
            if (g_Battle->unk7041 == 1) {
                act = 1;
            }
        } else if (sub_02080abc() & 2) {
            act = 2;
        } else if ((sub_02080aec() & 0x20) || (sub_02080aec() & 0x10)) {
            for (tries = 0; tries < 5; tries++) {
                s32 n;
                if (sub_02080aec() & 0x20) {
                    if (mv18 == 0) {
                        mv18 = 5;
                    }
                    mv18 = mv18 - 1;
                } else if (sub_02080aec() & 0x10) {
                    mv18 = mv18 + 1;
                    if (mv18 >= 5) {
                        mv18 = 0;
                    }
                }
                for (j = 0; j < 5; j++) {
                    for (n = 0; n < 3; n++) {
                        id = g_Battle->formation[0][n];
                        if (id != -1) {
                            BattleUnit *u = &g_Battle->units[id];
                            if (u->unk0 != -1 && (u->unk1 & (0x10 >> mv18))) {
                                g_Battle->unk7040 = mv18;
                                rc = 1;
                                g_Battle->unk703E = id;
                                break;
                            }
                        }
                    }
                    if (rc == 1) {
                        break;
                    }
                }
                if (rc == 1) {
                    break;
                }
            }
        }
        if (act == 1) {
            Battle_AddPair(1, 0);
            func_ov02_0223A988();
            func_ov02_0223A768(0, g_Battle->units[g_Battle->unk703E].unk1);
            for (k = 3; k < 6; k++) {
                id = g_Battle->formation[0][k];
                if (id != -1 && (g_Battle->units[id].unk1 & 4)) {
                    g_Battle->unk703F = id;
                    break;
                }
            }
            t->unk1D = 0x13;
        } else if (act == 2) {
            Battle_AddPair(3, 0);
            for (i = 0; i < 5; i++) {
                if (MENUS->unk6890 & (0x10 >> i)) {
                    MENUS->unk688F = 0x10 >> i;
                    break;
                }
            }
            {
                Sprite *s = sub_02058e64(0x25);
                sub_02058f3c(0x25, s->x.h.hi - 0x10, s->y.h.hi);
            }
            func_ov02_0223A988();
            {
                s80.w = 0;
                s80.h.hi = 8;
                s15c.w = 0;
                sub_02058f78(1, 0x25, s80, s15c, 0xA, 0xC);
            }
            g_Battle->unk6870 = 0x25;
            g_Battle->unk6875 = 0xC;
            t->unk1F = 0x1F;
            t->unk1D = 0x2E;
            func_ov02_0223A738();
            g_Battle->unk686C = 9;
        } else if (rc == 1) {
            Battle_AddPair(0, 0);
            func_ov02_0223A988();
            func_ov02_0223A768(0, g_Battle->units[g_Battle->unk703E].unk1);
        }
        break;
    }
    case 19:
        func_ov02_0223A988();
        func_ov02_0223A768(g_Battle->units[g_Battle->unk703F].unk1, g_Battle->units[g_Battle->unk703E].unk1);
        t->unk1D = 0x14;
        /* fallthrough */
    case 20: {

        s32 touch;
        s32 hi;
        s32 id;
        for (k = 3; k < 6; k++) {
            id = g_Battle->formation[0][k];
            if (id == g_Battle->unk703F) {
                rc = k;
                break;
            }
        }
        cnt = 0;
        act2 = cnt;
        if ((sub_02055d70(&data_02254768[6], 1) >> 8) != 0xFF) {
            act2 = 2;
            g_Battle->unk6897 = 1;
        }
        touch = sub_02055d70(&data_022546C0[2], 3);
        hi = touch >> 8;
        if (hi != 0xFF) {
            id = g_Battle->formation[0][hi + 3];
            if (id != -1) {
                BattleUnit *u = &g_Battle->units[id];
                if (u->unk0 != -1 && u->core.hp > 0) {
                    g_Battle->unk703F = id;
                    act2 = 1;
                }
            }
            g_Battle->unk6897 = 1;
        } else if ((touch & 0xFF) != 0xFF) {
            s32 lo = touch & 0xFF;
            id = g_Battle->formation[0][lo + 3];
            if (id != -1) {
                BattleUnit *u = &g_Battle->units[id];
                if (u->unk0 != -1 && u->core.hp > 0 && g_Battle->unk703F != id) {
                    g_Battle->unk703F = id;
                    rc = lo + 2;
                    cnt = 1;
                }
            }
            g_Battle->unk6897 = 1;
        }
        if (sub_02080abc() & 0x201) {
            act2 = 1;
        } else if (sub_02080abc() & 2) {
            act2 = 2;
        } else if (hi == 0xFF && (touch & 0xFF) == 0xFF) {
            if (sub_02080aec() & 0x20) {
                for (k = 3; k < 6; k++) {
                    rc = rc - 1;
                    if (rc < 3) {
                        rc = 5;
                    }
                    id = g_Battle->formation[0][rc];
                    if (id != -1) {
                        BattleUnit *u = &g_Battle->units[id];
                        if (u->unk0 != -1 && u->core.hp > 0) {
                            g_Battle->unk703F = id;
                            cnt = 1;
                            break;
                        }
                    }
                }
            } else if (sub_02080aec() & 0x10) {
                for (k = 3; k < 6; k++) {
                    rc = rc + 1;
                    if (rc >= 6) {
                        rc = 3;
                    }
                    id = g_Battle->formation[0][rc];
                    if (id != -1) {
                        BattleUnit *u = &g_Battle->units[id];
                        if (u->unk0 != -1 && u->core.hp > 0) {
                            g_Battle->unk703F = id;
                            cnt = 1;
                            break;
                        }
                    }
                }
            }
        }
        if (act2 == 1) {
            if (g_Battle->units[g_Battle->unk703F].core.hp <= 0 && g_Battle->units[g_Battle->unk703E].core.hp <= 0) {
                Battle_AddPair(4, 0);
                act2 = 0;
            }
        }
        if (act2 == 1) {
            Battle_AddPair(1, 0);
            {
                s84.w = 0;
                s84.h.hi = 8;
                s160.w = 0;
                sub_02058f78(1, 0x25, s84, s160, 8, 0);
            }
            func_ov02_0223A988();
            func_ov02_0223A768(g_Battle->units[g_Battle->unk703F].unk1, g_Battle->units[g_Battle->unk703E].unk1);
            {
                s164.w = 0;
                s164.h.hi = 4;
                s88.w = 0;
                sub_0205a134(0, g_Battle->unk703E, s88, s164, 0x10, 0);
                s164.h.hi = -4;
                sub_0205a134(0, g_Battle->unk703F, s88, s164, 0x10, 0);
            }
            t->unk1D = 0x15;
            func_ov02_0223A738();
        } else if (act2 == 2) {
            Battle_AddPair(3, 0);
            {
                Sprite *s = sub_02058e64(0x25);
                sub_02058f3c(0x25, s->x.h.hi - 0x10, s->y.h.hi);
            }
            func_ov02_0223A988();
            func_ov02_0223A768(0, g_Battle->units[g_Battle->unk703E].unk1);
            {
                s8c.w = 0;
                s8c.h.hi = 0x10;
                s168.w = 0;
                sub_02058f78(0, 0x25, s8c, s168, 1, 0xC);
            }
            g_Battle->unk6870 = 0x25;
            g_Battle->unk6875 = 0xC;
            t->unk1F = 0x12;
            t->unk1D = 0x2E;
        } else if (cnt == 1) {
            Battle_AddPair(0, 0);
            func_ov02_0223A988();
            func_ov02_0223A768(g_Battle->units[g_Battle->unk703F].unk1, g_Battle->units[g_Battle->unk703E].unk1);
        }
        break;
    }
    case 21:
        if (sub_0205a1a8(g_Battle->unk703E) == 1) {
            s32 d;
            s8 e = g_Battle->unk703E;
            for (i = 0; i < 5; i++) {
                if (GetUnit(e)->unk1 & (0x10 >> i)) {
                    aa = i;
                    break;
                }
            }
            {
                Battle *battle = g_Battle;
                s32 idx = battle->unk703F;
                for (j = 0; j < 5; j++) {
                    if (battle->units[idx].unk1 & (0x10 >> j)) {
                        bd = j;
                        break;
                    }
                }
            }
            if (aa != bd) {
                s1e8.h.hi = bd < aa ? -4 : 4;
                s1e8.h.lo = 0;
                s16c.w = 0;
                d = data_022546E8[bd].x - data_022546E8[aa].x;
                if (d < 0) {
                    d = -d;
                }
                sub_0205a134(0, e, s1e8, s16c, d / 4, 0);
                s1e8.h.hi *= -1;
                d = data_022546E8[bd].x - data_022546E8[aa].x;
                if (d < 0) {
                    d = -d;
                }
                sub_0205a134(0, g_Battle->unk703F, s1e8, s16c, d / 4, 0);
            }
            t->unk1D = 0x16;
        }
        break;
    case 22:
        if (sub_0205a1a8(g_Battle->unk703E) == 1) {
            FadeSlot *fs = g_Battle->fades;
            FadeConfig *src = data_022549D0;
            for (j = 0; j < 2; j++) {
                u16 *h;
                c.f0 = src->f0;
                c.f4 = src->f4;
                c.f8 = src->f8;
                c.fc = src->fc;
                c.f10 = src->f10;
                c.f14 = src->f14;
                c.f18 = src->f18;
                c.f1c = src->f1c;
                c.f20 = src->f20;
                c.f22 = src->f22;
                c.f24 = src->f24;
                c.f26 = src->f26;
                c.f28 = src->f28;
                c.f2c = src->f2c;
                fs->id = sub_0204f510(&c);
                h = (u16 *)sub_0204fbdc(fs->id);
                fs++;
                *h &= ~0xC000;
                src++;
            }
            {
                func_ov02_022291E8(0, row);
                for (k = 0; k < 5; k++) {
                    if (row[k] == g_Battle->unk703E) {
                        row[k] = g_Battle->unk703F;
                        break;
                    }
                }
                func_ov02_02228F10(row);
            }
            func_ov02_0223A62C(g_Battle->unk703F);
            t->unk1D = 0x17;
        }
        break;
    case 23: {
        s32 n;
        FadeSlot *fs = (FadeSlot *)(p8C + 0x6C00);
        for (n = 0; n < 2; n++) {
            GfxObj *o;
            fs->mode = 1;
            fs->count = 0xA;
            o = sub_0204fbdc(fs->id);
            sub_0205045c(o->unk20, o->x, o->y, 0, 0);
            sub_0204ff40(fs++->id);
        }
        t->unk1D = 0x18;
        break;
    }
    case 24:
        if (func_ov02_0223AC8C() != 0) {
            g_Battle->unk6C88 = sub_0202a7c4(0, 1, func_ov02_0223ADE8);
            sub_0202b93c(data_022549D0[0].f4 << 3, data_022549D0[0].f8 << 3, data_022549D0[0].f18 << 3, data_022549D0[0].f1c << 3, 0,
                          g_Battle->unk6C88);
            sub_0202b93c(data_022549D0[1].f4 << 3, data_022549D0[1].f8 << 3, data_022549D0[1].f18 << 3, data_022549D0[1].f1c << 3, 0,
                          g_Battle->unk6C88);
            g_Battle->unk6C93 = 1;
            sub_0202b7fc(g_Battle->unk6C93, g_Battle->unk6C88);
            sub_0204ff5c(g_Battle->fades[1].id, 0, data_02254650[3], 0, 0);
            sub_0204ff40(g_Battle->fades[1].id);
            t->unk1D = 0x19;
            g_Battle->unk6C92 = 0;
        }
        break;
    case 25:
        if (g_Battle->unk6C92 != 0) {
            FadeSlot *fs;
            sub_0202b404(g_Battle->unk6C88);
            fs = g_Battle->fades;
            for (j = 0; j < 2; j++) {
                GfxObj *o;
                fs->mode = 2;
                fs->count = 0xA;
                o = sub_0204fbdc(fs->id);
                sub_0205045c(o->unk20, o->x, o->y, 0, 100);
                sub_0204ff40(fs++->id);
            }
            t->unk1D = 0x1A;
            if (g_Battle->unk6C92 == 1) {
                Battle_AddPair(1, 0);
            }
            if (g_Battle->unk6C92 == 2) {
                Battle_AddPair(3, 0);
            }
        }
        break;
    case 26: {
        if (func_ov02_0223AC8C() != 0) {
            u8 v;
            sub_0204f99c(g_Battle->fades[0].id);
            sub_0204f99c(g_Battle->fades[1].id);
            v = g_Battle->unk6C92;
            if (v == 1) {
                res = 1;
            }
            if (v == 2) {
                res = 2;
            }
            func_ov02_0223A738();
            if (res == 1) {
                s8 kk;
                for (k = 0; k < 3; k++) {
                    if (g_Battle->unk703E == g_Battle->formation[0][k]) {
                        kk = k;
                        break;
                    }
                }
                for (k = 3; k < 6; k++) {
                    if (g_Battle->unk703F == g_Battle->formation[0][k]) {
                        s8 tmp = g_Battle->formation[0][k];
                        u8 pm;
                        g_Battle->formation[0][k] = g_Battle->formation[0][kk];
                        g_Battle->formation[0][kk] = tmp;
                        pm = g_Battle->units[tmp].unk1;
                        g_Battle->units[tmp].unk1 = g_Battle->units[g_Battle->unk703E].unk1;
                        g_Battle->units[g_Battle->unk703E].unk1 = pm;
                        break;
                    }
                }
                t->unk1D = 0x21;
            } else if (res == 2) {

                s32 d;
                s8 e = g_Battle->unk703E;
                for (i = 0; i < 5; i++) {
                    if (GetUnit(e)->unk1 & (0x10 >> i)) {
                        aa = i;
                        break;
                    }
                }
                {
                    Battle *battle = g_Battle;
                    s32 idx = battle->unk703F;
                    for (j = 0; j < 5; j++) {
                        if (battle->units[idx].unk1 & (0x10 >> j)) {
                            bd = j;
                            break;
                        }
                    }
                }
                if (aa != bd) {
                    s1e8.h.hi = bd < aa ? -4 : 4;
                    s170.w = 0;
                    s1e8.h.lo = 0;
                    s1e8.h.hi *= -1;
                    d = data_022546E8[bd].x - data_022546E8[aa].x;
                    if (d < 0) {
                        d = -d;
                    }
                    sub_0205a134(0, e, s1e8, s170, d / 4, 0xC);
                    s1e8.h.hi *= -1;
                    d = data_022546E8[bd].x - data_022546E8[aa].x;
                    if (d < 0) {
                        d = -d;
                    }
                    sub_0205a134(0, g_Battle->unk703F, s1e8, s170, d / 4, 0xC);
                }
                t->unk1D = 0x1B;
            }
        }
        break;
    }
    case 27:
        if (sub_0205a1a8(g_Battle->unk703E) == 1) {
            s174.w = 0;
            s174.h.hi = -4;
            s90.w = 0;
            sub_0205a134(0, g_Battle->unk703E, s90, s174, 0x10, 0);
            s174.h.hi = 4;
            sub_0205a134(0, g_Battle->unk703F, s90, s174, 0x10, 0);
            t->unk1D = 0x1C;
        }
        break;
    case 28:
        if (sub_0205a1a8(g_Battle->unk703E) == 1) {
            func_ov02_0223A988();
            g_Battle->unk686C = 1;
            t->unk1D = 0x1F;
        }
        break;
    case 29: {
        g_Battle->unk48A1 = 2;
        s94.w = 0;
        g_Battle->unk48A2 = 1;
        s94.h.hi = 8;
        s178.w = 0;
        sub_02058f78(1, 0x25, s94, s178, 0xA, 0);
        if (g_Battle->unk5754 >= 4) {
            sub_02058f78(1, 0x26, s94, s178, 8, 2);
        }
        g_Battle->unk686C = 0xB;
        func_ov02_0223A738();
        t->unk1D = 0x1E;
        break;
    }
    case 30:
        if (g_Battle->unk686C-- > 0) {
            break;
        }
        func_ov02_0222AE50();
        {
            s98.w = 0;
            s98.h.hi = -8;
            s17c.w = 0;
            func_ov02_02231AF4(s98, s17c, 1, 0);
        }
        sub_02049d94(1, 2, 0, 3);
        func_ov01_021FECB8(2, 0);
        func_ov02_0222D774(-0x88, 0xA0);
        {
            s9c.w = 0;
            s9c.h.hi = 8;
            s180.w = 0;
            func_ov02_0222E15C(0, s9c, s180, 0x11, 0);
            sub_02058b9c(0x26, -0x88, 0xC0, 0xF, 0, 0x1D);
            sub_02058eb8(0x1D);
            sub_02058f78(0, 0x1D, s9c, s180, 0x11, 0);
        }
        {
            s184.w = 0;
            s184.h.hi = -8;
            sa0.w = 0;
            sub_02058f78(0, 0x27, sa0, s184, 9, 0);
        }
        g_Battle->unk686C = 0x29;
        t->unk1D = 2;
        break;
    case 31:
        if (g_Battle->unk686C > 0) {
            g_Battle->unk686C = g_Battle->unk686C - 1;
            break;
        }
        g_Battle->unk48A1 = 2;
        g_Battle->unk48A2 = 2;
        {
            sa4.w = 0;
            s188.w = 0;
            sa4.h.hi = -8;
            sub_02058b9c(0x12, 0x100, 0x48, 0xD, 0, 0x25);
            sub_02058eb8(0x25);
            sub_02058f78(0, 0x25, sa4, s188, 8, 0);
            sub_02058b9c(0xA, 0x100, 0x60, 0xD, 0, 0x26);
            sub_02058eb8(0x26);
            sub_02058f78(0, 0x26, sa4, s188, 8, 2);
        }
        func_ov02_0222AD84(2, 0x38, 0x10, 8);
        g_Battle->unk686C = 9;
        t->unk1D = 0x20;
        break;
    case 32:
        if (g_Battle->unk686C > 0) {
            g_Battle->unk686C = g_Battle->unk686C - 1;
            break;
        }
        g_Battle->unk48A1 = 1;
        g_Battle->unk48A2 = 4;
        g_Battle->unk48A3 = 0;
        g_Battle->unk686C = 7;
        t->unk1D = 0xA;
        break;
    case 33: {
        g_Battle->unk48A1 = 2;
        sa8.w = 0;
        g_Battle->unk48A2 = 3;
        sa8.h.hi = 8;
        s18c.w = 0;
        sub_02058f78(1, 0x24, sa8, s18c, 0xA, 0);
        sub_02058f78(1, 0x25, sa8, s18c, 8, 2);
        func_ov02_0222F240();
        func_ov02_0222EE58();
        func_ov02_0223A988();
        g_Battle->unk686C = 0x10;
        t->unk1D = 0x2F;
        break;
    }
    case 34:
        if (g_Battle->unk686C < 0) {
            break;
        }
        if (g_Battle->unk686C == 0) {
            ShowCursor(data_022544D4[MENUS->row].x, data_022544D4[MENUS->row].y);
            sub_02058b9c(0x44, 0, 0x107, 0xF, 0, 0x27);
            sub_02058eb8(0x27);
            sub_02058b9c(0x42, 0xC8, 0x107, 0xF, 0, 0x28);
            sub_02058eb8(0x28);
            {
                s190.w = 0;
                s190.h.hi = -8;
                sac.w = 0;
                sub_02058f78(0, 0x27, sac, s190, 9, 0);
                sub_02058f78(0, 0x28, sac, s190, 9, 0);
            }
            sub_02059024(0x27, 1);
            sub_02059024(0x28, 1);
            g_Battle->unk686C = 9;
            t->unk1D = 0x23;
        } else {
            g_Battle->unk686C = g_Battle->unk686C - 1;
        }
        break;
    case 35: {

        s32 cur;
        s32 sel;
        if (g_Battle->unk686C >= 0) {
            if (g_Battle->unk686C == 0) {
                sub_0204b62c(1, 0, 0);
                sub_02049d94(2, 0, 1, 3);
                sub_0204a8e0(1, 0, 0, 0x40, 0x20, 0);
                {
                    u8 *res = sub_0204f2c8(2);
                    l.lines = MENUS->menuPtr;
                    l.ids = MENUS->menuId;
                    l.unk8 = 1;
                    l.unk9 = 0x13;
                    l.unkA = 0x96;
                    l.unkC = *(u16 *)(res + 2);
                    l.unkE = -1;
                    l.rows = MENUS->itemLines >= 3 ? 3 : MENUS->itemLines;
                    l.count = MENUS->itemLines;
                    l.pos = data_022544B0;
                    l.unk18 = 0x80;
                    l.first = MENUS->scroll;
                    l.text = &g_Battle->unk4E94[24];
                    l.unk24 = 0xFF;
                    for (j = 0; j < 8; j++) {
                        l.unk25[j] = 0;
                    }
                    MENUS->list = sub_0205fb14(&l);
                }
                sub_02058eb8(0);
                if (MENUS->itemLines > 3) {
                    sub_02058b9c(0x1C, 0x58, 0x8F, 0xF, 0, 0x29);
                    sub_02058b9c(0x1E, 0x58, 0xC2, 0xF, 0, 0x2A);
                }
                if (MENUS->scroll != 0) {
                    sub_02058eb8(0x29);
                } else {
                    sub_02058f10(0x29);
                }
                {
                    n8 = MENUS->itemLines - 3;
                    if (n8 < 0) {
                        n8 = 0;
                    }
                    if (MENUS->scroll < n8) {
                        sub_02058eb8(0x2A);
                    } else {
                        sub_02058f10(0x2A);
                    }
                }
                for (i = 0; i < 3; i++) {
                    sub_02058b9c(0x201, data_02254620[i].x, data_02254620[i].y, 3, 0, i + 0x2C);
                    if (i + MENUS->scroll < MENUS->itemCount) {
                        sub_02058eb8(i + 0x2C);
                    }
                }
                {
                    BattleCounter *it = &g_Battle->counters[MENUS->line];
                    func_ov02_02239C28(it->id, f->unk1);
                    func_ov02_02239D0C(it->count);
                    func_ov02_0222F240();
                    func_ov02_0223A320(it->id);
                }
            }
            g_Battle->unk686C = g_Battle->unk686C - 1;
            break;
        }
        act2 = 0;
        if (!(sub_02080abc() & 3)) {
            touch = sub_02055d70(data_022547A0, 9);
            sel = touch & 0xFF;
            if (sel != 0xFF) {
                if (sel < 5 && MENUS->command != sel) {
                    act2 = 2;
                    Battle_AddPair(0, 0);
                    s1e8.h.hi = 0x10;
                    s194.w = 0;
                    s1e8.h.lo = 0;
                    sub_02058f78(0, MENUS->command + 0x1F, s1e8, s194, 1, 0);
                    s1e8.h.lo = 0;
                    s1e8.h.hi = -0x10;
                    sub_02058f78(0, sel + 0x1F, s1e8, s194, 1, 0);
                    MENUS->command = sel;
                    MENUS->line = MENUS->scroll = MENUS->row = 0;
                }
                g_Battle->unk6897 = 1;
            }
        }
        cur = MENUS->line;
        if (!(sub_02080aac() & 0xC3)) {
            touch = sub_02055d70(data_02254608, 3);
            if (act2 == 0) {
                if ((touch >> 8) != 0xFF) {
                    s32 hi = touch >> 8;
                    s32 idx = MENUS->scroll + hi;
                    if (g_Battle->counters[idx].id != 0xFFFF) {
                        MENUS->line = idx;
                        MENUS->row = hi;
                        if (cur == MENUS->line) {
                            act2 = 1;
                        }
                    }
                    g_Battle->unk6897 = 1;
                } else if ((touch & 0xFF) != 0xFF) {
                    s32 idx = MENUS->scroll + (touch & 0xFF);
                    if (g_Battle->counters[idx].id != 0xFFFF) {
                        MENUS->line = idx;
                        MENUS->row = touch;
                    }
                    g_Battle->unk6897 = 1;
                } else {
                    if (MENUS->scroll >= 1 && sub_02058e28(0x29) == 1 && sub_0202bfe0(0x29) == 1) {
                        MENUS->scroll = MENUS->scroll - 1;
                        MENUS->line = MENUS->line - 1;
                    }
                    if (MENUS->scroll < MENUS->itemLines - 3 && sub_02058e28(0x2A) == 1 && sub_0202bfe0(0x2A) == 1) {
                        MENUS->scroll = MENUS->scroll + 1;
                        if (MENUS->itemLines - 3 <= MENUS->scroll) {
                            MENUS->scroll = MENUS->itemLines - 3;
                        }
                        MENUS->line = MENUS->line + 1;
                    }
                }
            }
        }
        if (act2 == 0) {
            if (sub_02080abc() & 0x201) {
                act2 = 1;
            } else if (sub_02080abc() & 2) {
                act2 = 2;
            } else if ((touch >> 8) == 0xFF && (touch & 0xFF) == 0xFF) {
                res = 0;
                if (sub_02080aec() & 0x40) {
                    res = 0x40;
                    MENUS->line = MENUS->line - 1;
                } else if (sub_02080aec() & 0x80) {
                    res = 0x80;
                    MENUS->line = MENUS->line + 1;
                }
            }
        }
        for (;;) {
            if (act2 != 1) {
                break;
            }
            if (MENUS->line != cur) {
                act2 = 0;
                continue;
            }
            Battle_AddPair(1, 0);
            {
                MoveRecord *md = sub_02032d88(g_Battle->counters[MENUS->line].id);
                for (j = 0; j < 5; j++) {
                    MENUS->targets[j] = 0;
                }
                MENUS->targets[0] = md->t.w.range & 0x1F;
            }
            g_Battle->unk686A = 1;
            g_Battle->unk6869 = 0;
            t->unk1D = 4;
            MENUS->picks = 1;
            {
                sb0.w = 0;
                sb0.h.hi = 8;
                s198.w = 0;
                func_ov02_02231DD0(sb0, s198, 2, 6, 2);
            }
            sub_02058dcc(0);
            {
                s19c.w = 0;
                s19c.h.hi = 8;
                sb4.w = 0;
                sub_02058f78(1, 0x27, sb4, s19c, 9, 0);
                sub_02058f78(1, 0x28, sb4, s19c, 9, 0);
            }
            if (MENUS->itemLines > 3) {
                sub_02058dcc(0x29);
                sub_02058dcc(0x2A);
            }
            for (k = 2; k >= 0; k--) {
                sub_02058dcc(k + 0x2C);
            }
            sub_0205fc44(MENUS->list);
            sub_0204a8e0(1, 0, 0, 0x20, 0x20, 0);
            g_Battle->unk686C = 9;
            goto c35_blink;
        }
        if (act2 == 2) {
            Battle_AddPair(3, 0);
            sub_02058dcc(0);
            {
                s1a0.w = 0;
                s1a0.h.hi = 8;
                sb8.w = 0;
                sub_02058f78(1, 0x27, sb8, s1a0, 9, 0);
                sub_02058f78(1, 0x28, sb8, s1a0, 9, 0);
            }
            if (MENUS->itemLines > 3) {
                sub_02058dcc(0x29);
                sub_02058dcc(0x2A);
            }
            for (k = 2; k >= 0; k--) {
                sub_02058dcc(k + 0x2C);
            }
            sub_0205fc44(MENUS->list);
            sub_0204a8e0(1, 0, 0, 0x40, 0x20, 0);
            func_ov02_0223A594();
            func_ov02_02239F3C();
            func_ov02_0222EE58();
            g_Battle->unk686C = 9;
            t->unk1D = 0x26;
            goto c35_blink;
        }
        if (MENUS->line != cur) {
            for (j = 0; j < 3; j++) {
                sub_02051bc4((u8 *)g_Battle->unk4E94 + (j + 0x18) * 0x28);
            }
            if (MENUS->line < 0 || MENUS->itemCount <= MENUS->line) {
                MENUS->line = cur;
            }
            if (MENUS->line != cur) {
                Battle_AddPair(0, 0);
                if (res == 0x40) {
                    if (MENUS->row == 0) {
                        if (MENUS->scroll >= 1) {
                            MENUS->scroll = MENUS->scroll - 1;
                        }
                    } else if (MENUS->row >= 1) {
                        MENUS->row = MENUS->row - 1;
                    }
                } else if (res == 0x80) {
                    if (MENUS->row >= 2) {
                        MENUS->scroll = MENUS->scroll + 1;
                        if (MENUS->itemLines - 3 <= MENUS->scroll) {
                            MENUS->scroll = MENUS->itemLines - 3;
                        }
                    } else if (MENUS->row < 2) {
                        MENUS->row = MENUS->row + 1;
                    }
                }
                k = MENUS->row;
                sub_02058f3c(0, data_022544D4[k].x, data_022544D4[k].y);
                MENUS->blinkUp = 0;
                sub_0205ffa0(MENUS->list, MENUS->scroll);
                sub_0205ffb8(MENUS->list);
                if (MENUS->scroll != 0) {
                    sub_02058eb8(0x29);
                } else {
                    sub_02058f10(0x29);
                }
                {
                    n8 = MENUS->itemLines - 3;
                    if (n8 < 0) {
                        n8 = 0;
                    }
                    if (MENUS->scroll < n8) {
                        sub_02058eb8(0x2A);
                    } else {
                        sub_02058f10(0x2A);
                    }
                }
                for (k = 0; k < 3; k++) {
                    if (k + MENUS->scroll < MENUS->itemCount) {
                        sub_02058eb8(k + 0x2C);
                    } else {
                        sub_02058f10(k + 0x2C);
                    }
                }
                {
                    BattleCounter *it = &g_Battle->counters[MENUS->line];
                    func_ov02_02239C28(it->id, f->unk1);
                    func_ov02_02239D0C(it->count);
                    func_ov02_0223A320(it->id);
                }
            }
        }
        sub_02058eb8(0);
    c35_blink: {
            if (MENUS->blinkUp & 0x80) {
                MENUS->blinkUp = MENUS->blinkUp - 1;
                sbc.w = -0x4000;
                if ((MENUS->blinkUp & ~0x80) == 0) {
                    MENUS->blinkUp = MENUS->blinkUp & ~0x80;
                }
            } else {
                MENUS->blinkUp = MENUS->blinkUp + 1;
                sbc.w = 0x4000;
                if (MENUS->blinkUp > 0xF) {
                    MENUS->blinkUp = MENUS->blinkUp | 0x80;
                }
            }
            s1a4.w = 0;
            sub_02058f78(0, 0, sbc, s1a4, 1, 0);
            if (MENUS->blinkDown & 0x80) {
                MENUS->blinkDown = MENUS->blinkDown - 1;
                s1a8.w = 0x4000;
                if ((MENUS->blinkDown & ~0x80) == 0) {
                    MENUS->blinkDown = MENUS->blinkDown & ~0x80;
                }
            } else {
                MENUS->blinkDown = MENUS->blinkDown + 1;
                s1a8.w = -0x4000;
                if (MENUS->blinkDown > 0xF) {
                    MENUS->blinkDown = MENUS->blinkDown | 0x80;
                }
            }
            sc0.w = 0;
            sub_02058f78(0, 0x29, sc0, s1a8, 1, 0);
            s1a8.w *= -1;
            sub_02058f78(0, 0x2A, sc0, s1a8, 1, 0);
        }
        break;
    }
    case 36:
        {
            sc4.w = 0;
            sc4.h.hi = 8;
            s1ac.w = 0;
            sub_02058f78(1, 0x24, sc4, s1ac, 8, 0);
            sub_02058f78(1, 0x25, sc4, s1ac, 0xA, 2);
        }
        g_Battle->unk485E = 0;
        g_Battle->unk486E = 0;
        func_ov01_021FECB8(2, 0);
        func_ov02_0223A988();
        g_Battle->unk48A1 = 2;
        g_Battle->unk48A2 = 0;
        g_Battle->unk48A3 = 8;
        func_ov02_0223A9D8(0, t->turnHead);
        func_ov02_0222AE50();
        g_Battle->unk686A = 2;
        g_Battle->unk686C = 0xD;
        t->unk1D = 0x25;
        break;
    case 37:
        if (g_Battle->unk686C > 0) {
            g_Battle->unk686C = g_Battle->unk686C - 1;
            break;
        }
        {
            sc8.w = 0;
            sc8.h.hi = -8;
            s1b0.w = 0;
            func_ov02_02231AF4(sc8, s1b0, 2, 2);
        }
        ShowCursor(data_022544D4[MENUS->row].x, data_022544D4[MENUS->row].y);
        MENUS->blinkUp = MENUS->blinkDown = 0;
        sub_02058b9c(0x44, 0, 0x107, 0xF, 0, 0x27);
        sub_02058eb8(0x27);
        sub_02058b9c(0x42, 0xC8, 0x107, 0xF, 0, 0x28);
        sub_02058eb8(0x28);
        {
            s1b4.w = 0;
            s1b4.h.hi = -8;
            scc.w = 0;
            sub_02058f78(0, 0x27, scc, s1b4, 9, 8);
            sub_02058f78(0, 0x28, scc, s1b4, 9, 8);
        }
        sub_02059024(0x27, 1);
        sub_02059024(0x28, 1);
        g_Battle->unk686C = 0x13;
        t->unk1D = 0x23;
        break;
    case 38:
        if (g_Battle->unk686C < 0) {
            break;
        }
        if (g_Battle->unk686C == 0) {
            func_ov02_0222D774(-0x88, 0xA0);
            {
                sd0.w = 0;
                sd0.h.hi = 8;
                s1b8.w = 0;
                func_ov02_0222E15C(0, sd0, s1b8, 0x11, 0);
                sub_02058b9c(0x26, -0x88, 0xC0, 0xF, 0, 0x1D);
                sub_02058eb8(0x1D);
                sub_02058f78(0, 0x1D, sd0, s1b8, 0x11, 0);
            }
            g_Battle->unk686C = 0x11;
            t->unk1D = 6;
        } else {
            g_Battle->unk686C = g_Battle->unk686C - 1;
        }
        break;
    case 39:
        if (g_Battle->unk686C <= 0) {
            t->unk1D = 0x2F;
        } else {
            g_Battle->unk686C = g_Battle->unk686C - 1;
        }
        break;
    case 40:
        g_Battle->unk485E = 0;
        g_Battle->unk486E = 0;
        g_Battle->unk686A = 1;
        g_Battle->unk6869 = 0;
        if (g_Battle->unk686C > 0) {
            g_Battle->unk686C = g_Battle->unk686C - 1;
            if (g_Battle->unk686C == 0) {
                u8 m;
                {
                    sd4.w = 0;
                    s1bc.w = 0;
                    sd4.h.hi = -8;
                    sub_02058b9c(0x10, 0x100, 0x18, 0xD, 0, 0x24);
                    sub_02058eb8(0x24);
                    sub_02058f78(0, 0x24, sd4, s1bc, 8, 0);
                    sub_02058b9c(0x12, 0x100, 0x30, 0xD, 0, 0x25);
                    sub_02058eb8(0x25);
                    sub_02058f78(0, 0x25, sd4, s1bc, 8, 2);
                }
                g_Battle->unk686C = 8;
                sub_02049d94(0, 1, 2, 3);
                func_ov01_021FECB8(3, 0);
                func_ov02_0222AD84(1, 0x32, 0xA, 0xC);
                g_Battle->unk48A1 = 1;
                g_Battle->unk48A2 = 0;
                g_Battle->unk48A3 = 1;
                g_Battle->unk686C = 8;
                t->unk1D = 0x29;
                MENUS->targets[0] = m = g_Battle->units[f->unk0].unk1;
                if (m == 1) {
                    MENUS->targets[1] = 3;
                } else if (m == 2) {
                    MENUS->targets[1] = 7;
                } else if (m == 4) {
                    MENUS->targets[1] = 0xE;
                } else if (m == 8) {
                    MENUS->targets[1] = 0x1C;
                } else if (m == 0x10) {
                    MENUS->targets[1] = 0x18;
                }
                g_Battle->unk686C = 0xA;
            }
        }
        break;
    case 41: {
        u8 m;
        m = MENUS->targets[0];
        prev = 0;
        if (g_Battle->unk686C == 0) {
            s32 touch = sub_02055d70(data_02254670, 5);
            s32 sel = touch & 0xFF;
            cnt = prev;
            if (sel != 0xFF) {
                if (!(m & (0x10 >> sel))) {

                    for (k = 0; k < 5; k++) {
                        if (m & (0x10 >> k)) {
                            fa = k;
                            break;
                        }
                    }
                    do {
                        if (sel < fa) {
                            m <<= 1;
                        } else if (fa < sel) {
                            m >>= 1;
                        }
                    } while (!(m & (0x10L >> sel)));
                    prev = 1;
                    if (!(MENUS->targets[1] & (0x10 >> sel))) {
                        prev = 0;
                    }
                }
                g_Battle->unk6897 = 1;
                cnt++;
            }
            if (cnt == 0) {
                if (sub_02080aec() & 0x20) {
                    if (!(m & 0x10)) {
                        m <<= 1;
                        prev = 1;
                        if (!(MENUS->targets[1] & m)) {
                            m >>= 1;
                            prev = 0;
                        }
                    }
                    cnt++;
                } else if (sub_02080aec() & 0x10) {
                    if (!(m & 1)) {
                        m >>= 1;
                        prev = 1;
                        if (!(MENUS->targets[1] & m)) {
                            m <<= 1;
                            prev = 0;
                        }
                    }
                    cnt++;
                }
            }
            fa = 0;
            if (cnt == 0) {
                touch = sub_02055d70(data_02254768, 3);
                if ((touch >> 8) != 0xFF) {
                    if ((touch >> 8) < 2) {
                        fa = (touch >> 8) == 0 ? 1 : 2;
                    }
                    g_Battle->unk6897 = 1;
                }
                if ((touch & 0xFF) != 0xFF) {
                    g_Battle->unk6897 = 1;
                }
                if (sub_02080abc() & 0x201) {
                    fa = 1;
                } else if (sub_02080abc() & 2) {
                    fa = 2;
                }
            }
        }
        if (g_Battle->unk686C > 0) {
            g_Battle->unk686C = g_Battle->unk686C - 1;
            fa = 0;
            if (g_Battle->unk686C == 0) {
                func_ov02_0223A768(MENUS->targets[0], fa);
            }
        }
        if (fa == 1) {
            rc = 0;
            aa = MENUS->targets[0] & MENUS->targets[1];
            for (k = 0; k < 3; k++) {
                s32 id = g_Battle->formation[0][k];
                if (id != -1) {
                    BattleUnit *u = &g_Battle->units[id];
                    if (u->unk0 != -1 && (u->unk1 & aa) && u->core.hp != 0) {
                        rc = 1;
                        break;
                    }
                }
            }
            if (rc != 1) {
                break;
            }
            g_Battle->cmd.unkB = aa;
            t->unk1F = 0x2C;
            func_ov02_0223A988();
            Battle_AddPair(1, 0);
            func_ov02_0222CD38();
            {
                Sprite *s = sub_02058e64(0x24);
                sub_02058f3c(0x24, s->x.h.hi - 0x10, s->y.h.hi);
            }
            g_Battle->unk6870 = 0x24;
            g_Battle->unk6875 = 0xC;
            t->unk1D = 0x2E;
        } else if (fa == 2) {
            Battle_AddPair(3, 0);
            func_ov02_0223A988();
            {
                Sprite *s = sub_02058e64(0x25);
                sub_02058f3c(0x25, s->x.h.hi - 0x10, s->y.h.hi);
            }
            g_Battle->unk686A = 2;
            func_ov02_0223A9D8(0, t->turnHead);
            t->unk1F = 0x2A;
            g_Battle->unk6870 = 0x25;
            g_Battle->unk6875 = 0xC;
            t->unk1D = 0x2E;
        } else if (prev == 1) {
            Battle_AddPair(0xD, 0);
            MENUS->targets[0] = m;
            func_ov02_0223A988();
            func_ov02_0223A768(MENUS->targets[0], 0);
        }
        break;
    }
    case 42: {
        g_Battle->unk48A1 = 2;
        sd8.w = 0;
        g_Battle->unk48A2 = 0;
        g_Battle->unk48A3 = 8;
        sd8.h.hi = 8;
        s1c0.w = 0;
        sub_02058f78(1, 0x24, sd8, s1c0, 8, 0);
        sub_02058f78(1, 0x25, sd8, s1c0, 0xA, 2);
        g_Battle->unk686C = 0xB;
        t->unk1D = 0x2B;
        break;
    }
    case 43:
        if (g_Battle->unk686C-- > 0) {
            break;
        }
        func_ov02_0222AE50();
        {
            sdc.w = 0;
            sdc.h.hi = -8;
            s1c4.w = 0;
            func_ov02_02231AF4(sdc, s1c4, 3, 0);
        }
        sub_02049d94(1, 2, 0, 3);
        func_ov01_021FECB8(2, 0);
        func_ov02_0222D774(-0x88, 0xA0);
        {
            se0.w = 0;
            se0.h.hi = 8;
            s1c8.w = 0;
            func_ov02_0222E15C(0, se0, s1c8, 0x11, 0);
            sub_02058b9c(0x26, -0x88, 0xC0, 0xF, 0, 0x1D);
            sub_02058eb8(0x1D);
            sub_02058f78(0, 0x1D, se0, s1c8, 0x11, 0);
        }
        {
            s1cc.w = 0;
            s1cc.h.hi = -8;
            se4.w = 0;
            sub_02058f78(0, 0x27, se4, s1cc, 9, 0);
        }
        g_Battle->unk686C = 0x29;
        t->unk1D = 2;
        break;
    case 44: {
        g_Battle->unk48A1 = 2;
        se8.w = 0;
        g_Battle->unk48A2 = 0;
        g_Battle->unk48A3 = 8;
        se8.h.hi = 8;
        s1d0.w = 0;
        sub_02058f78(1, 0x24, se8, s1d0, 8, 0);
        sub_02058f78(1, 0x25, se8, s1d0, 0xA, 2);
        g_Battle->unk686C = 0xB;
        t->unk1D = 0x2D;
        break;
    }
    case 45:
        if (g_Battle->unk686C-- > 0) {
            break;
        }
        if (g_Battle->unk6869 == 0) {
            func_ov02_0223A988();
        } else {
            sub_0204ba04(0);
            sub_0204a8e0(0, 0, 0, 0x40, 0x20, 0);
        }
        g_Battle->unk686A = 2;
        func_ov02_0223A9D8(0, t->turnHead);
        func_ov02_0222AE50();
        {
            sec.w = 0;
            sec.h.hi = 8;
            s1d4.w = 0;
            sub_02058f78(1, 0x24, sec, s1d4, 9, 0);
            sub_02058f78(1, 0x25, sec, s1d4, 8, 2);
        }
        func_ov02_0222E09C();
        g_Battle->unk686C = 0xA;
        t->unk1D = 0x2F;
        break;
    case 46:
        if (g_Battle->unk6875 != 0) {
            g_Battle->unk6875--;
            if (g_Battle->unk6875 % 3 == 0) {
                g_Battle->unk6874++;
                sub_02058ffc(g_Battle->unk6870, 0xE, 0);
                if (g_Battle->unk6874 & 1) {
                    sub_0204c8ac(0x9E0, 0x10, 0xF);
                } else {
                    sub_0204c8ac(0x9E0, 0x10, 0);
                }
                sub_0204c1fc();
            }
            if (g_Battle->unk6875 == 0) {
                sub_02058ffc(g_Battle->unk6870, 0xD, 0);
                t->unk1D = t->unk1F;
            }
        }
        break;
    case 47: {
        BattleCmd *cmd;
        s32 r;
        s32 v;
        g_Battle->unk686C = g_Battle->unk686C - 1;
        if (g_Battle->unk686C > 0) {
            break;
        }
        if (g_Battle->unk5754 >= 4) {
            sub_0204f384(0);
        }
        cmd = &g_Battle->cmd;
        switch (MENUS->command) {
        case 0:
        case 2:
            cmd->unit = TURN_FIGHTER;
            r = func_ov02_022485D4(g_Battle, TURN_FIGHTER);
            if (r == 0xFFFE) {
                cmd->unit = TURN_FIGHTER;
                cmd->move = r;
            } else if ((r = Battle_CheckDisobey(g_Battle, TURN_FIGHTER)) == 0) {
                if (MENUS->command == 0) {
                    v = CORE_MOVE(core, MENUS->line);
                } else {
                    v = g_Battle->counters[MENUS->line].id | 0x8000;
                }
                cmd->move = v;
                for (i = 0; i < 5; i++) {
                    if ((cmd->targets[i] = MENUS->targets[i]) != 0) {
                        if (g_Battle->unk6869 == 0) {
                            cmd->targets[i] = cmd->targets[i] | 0x40;
                        }
                    }
                }
            } else {
                cmd->unit = TURN_FIGHTER;
                cmd->move = r;
            }
            func_ov02_0223A594();
            break;
        case 4: {
            BOOL ok;
            cmd->unit = TURN_FIGHTER;
            ok = !(sub_0205487c() & 0x40);
            if (ok) {
                cmd->move = 0xFFFF;
            } else {
                cmd->move = 0xFFF9;
            }
            break;
        }
        case 3:
            cmd->unit = TURN_FIGHTER;
            cmd->move = 0xFFF7;
            break;
        }
        for (i = 0x1E; i <= 0x25; i++) {
            sub_02058dcc(i);
        }
        g_Battle->unk486E = 0;
        g_Battle->unk686A = 2;
        if (MENUS->command != 1) {
            BOOL ok = !(sub_0205487c() & 0x40);
            if (ok) {
                t->unk1C = 0xB;
            } else {
                Battle *b = g_Battle;
                u8 mask = 0;
                for (i = 0; i < 3; i++) {
                    if (g_Battle->formation[0][i] != -1) {
                        mask |= g_Battle->units[g_Battle->formation[0][i]].unk1;
                    }
                }
                if (mask != b->unk688E[0]) {
                    cmd->unk8[0] = ~b->unk688E[0] & mask;
                }
                t->unk2A = 2;
                t->unk1C = 6;
            }
        } else {
            t->unk1C = 0xF;
            t->unk1D = 0;
            sub_02049d94(1, 2, 0, 3);
            func_ov01_021FECB8(2, 0);
        }
        func_ov02_0222EE58();
        break;
    }
    }

tail:
    if (t->unk1D == 4 || t->unk1D == 5 || t->unk1D == 0x28 || t->unk1D == 0x29) {
        func_ov02_0223A9D8(MENUS->targets[MENUS->pick], t->turnHead);
    }
    if (g_Battle->unk6897 == 1) {
        func_ov02_02251444();
        g_Battle->unk6897 = 2;
    } else if (g_Battle->unk6897 == 2) {
        func_ov02_02251458();
        g_Battle->unk6897 = 0;
    }
}

/* 0x02239878: colour the five target slots of a move in both palette buffers. Callee-saved registers
   follow the declaration order of the locals (i, dst, src, mask). */
void func_ov02_02239878(u16 id) {
    s32 i;
    MoveRecord *move;
    BattleLayer *dst;
    BattleLayer *src;
    s32 mask;
    move = sub_02032e4c(id);
    mask = move->t.w.range & 0x1F;
    dst = &g_Battle->layers[7];
    src = &g_Battle->layers[8];
    for (i = 0; i < 5; i++) {
        if (mask & (0x10 >> i)) {
            if (!move->t.b.fixed) {
                dst->colors[i].a = src->colors[i].a = 0x31F;
                dst->colors[i].b = src->colors[i].b = 0x115F;
            } else {
                dst->colors[i].a = src->colors[i].a = 0x7F46;
                dst->colors[i].b = src->colors[i].b = 0x7D00;
            }
        } else {
            dst->colors[i].a = src->colors[i].a = 0x1CE7;
            dst->colors[i].b = src->colors[i].b = 0x4E73;
        }
    }
}

/* 0x0223995C: draw the move-info labels (unk4E94[22], [23]) and the BG 7 strip */
void func_ov02_0223995C(u16 id) {
    static TextTemplate data_022548C8[2] = {
        { 27, 20, 136, 1, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 4, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 27, 18, 136, 1, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 4, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
    };
    BgLayerParam p;
    u16 text[10];
    PalCopy pal;
    MoveRecord *info;
    BattleLayer *bg;
    TextObj *o;
    TextTemplate *q;
    s32 i;

    sub_0204a8e0(1, 0x1A, 0x10, 5, 6, 0);
    for (i = 0x16; i <= 0x17; i++) {
        sub_02051bc4(&g_Battle->unk4E94[i]);
    }
    info = sub_02032e4c(id);
    sub_0203d354(0);
    sub_02058b9c(0x8E, 0xCA, 0xB1, 3, 0, 0x2C);
    sub_02058eb8(0x2C);
    o = &g_Battle->unk4E94[22];
    func_ov02_0222CB8C(data_022548C8, o);
    sub_02051330(o);
    sub_0203d86c(info->mpCost, 3, text, 0);
    sub_02052a0c(o, text, 0, 0x270F);
    sub_02052474(data_022548C8[0].x, data_022548C8[0].y, o);
    sub_02058b9c(0x90, 0xCA, 0xA0, 3, 0, 0x2D);
    sub_02058eb8(0x2D);
    o = &g_Battle->unk4E94[23];
    q = &data_022548C8[1];
    func_ov02_0222CB8C(q, o);
    sub_02051330(o);
    if (info->unk6 != 0 && info->unk6 <= 4) {
        sub_0203d86c(info->unk8, 3, text, 0);
        sub_02052a0c(o, text, 0, 0x270F);
    } else {
        sub_02052a0c(o, sub_0203d40c(0x38), 0, 0x270F);
    }
    sub_02052474(q->x, q->y, o);
    bg = &g_Battle->layers[7];
    { u32 k; u8 *b; u8 *a; a = (u8 *)&pal.a; b = (u8 *)bg->out[0]->unkC; k = 6;
      do { u8 t0 = b[0], t1 = b[1]; b += 2; a[0] = t0; a[1] = t1; a += 2; } while (--k); }
    { u32 k; u8 *b; u8 *a; a = (u8 *)&pal.b; b = (u8 *)&bg->colors[0]; k = 10;
      do { u8 t0 = b[0], t1 = b[1]; b += 2; a[0] = t0; a[1] = t1; a += 2; } while (--k); }
    sub_0204cba0(0xF0, 0x10, &pal);
    p.layer = 1;
    p.pal = bg->unk218;
    p.unk4 = 0xF;
    p.x0 = 0x1A;
    p.y0 = 0x10;
    p.unkA = p.unkC = 0;
    p.x1 = 4;
    p.y1 = 2;
    p.data = &bg->out[2]->unkC;
    p.w = bg->out[2]->w / 8;
    p.h = bg->out[2]->h / 8;
    sub_0204a3a4(&p);
}

/* 0x02239C28: same as 0x02239878 but for the record from 0x02032D88; buffers taken before the call */
void func_ov02_02239C28(u16 id, u8 column) {
    BattleLayer *dst = &g_Battle->layers[7];
    BattleLayer *src = &g_Battle->layers[8];
    s32 i;
    MoveRecord *move = sub_02032d88(id);
    s32 mask = move->t.w.range & 0x1F;
    for (i = 0; i < 5; i++) {
        if (mask & (0x10 >> i)) {
            if (!move->t.b.fixed) {
                dst->colors[i].a = src->colors[i].a = 0x31F;
                dst->colors[i].b = src->colors[i].b = 0x115F;
            } else {
                dst->colors[i].a = src->colors[i].a = 0x7F46;
                dst->colors[i].b = src->colors[i].b = 0x7D00;
            }
        } else {
            dst->colors[i].a = src->colors[i].a = 0x1CE7;
            dst->colors[i].b = src->colors[i].b = 0x4E73;
        }
    }
}

/* 0x02239D0C: draw the two numeric labels (unk4E94[22], [23]) and the BG 7 strip */
void func_ov02_02239D0C(u16 value) {
    static TextTemplate data_02254920[2] = {
        { 27, 19, 128, 1, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 5, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 28, 21, 128, 1, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 4, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
    };
    BgLayerParam p;
    u16 text[10];
    PalCopy pal;
    Battle *battle;
    BattleLayer *bg;
    TextObj *o;
    TextTemplate *q;
    s32 i;

    sub_0204a8e0(1, 0x1B, 0x10, 4, 6, 0);
    for (i = 0x16; i <= 0x17; i++) {
        sub_02051bc4(&g_Battle->unk4E94[i]);
    }
    sub_0203d354(0);
    o = &g_Battle->unk4E94[22];
    func_ov02_0222CB8C(data_02254920, o);
    sub_02051330(o);
    sub_02052a0c(o, sub_0203d40c(0x37), 0, 0x270F);
    sub_02052474(data_02254920[0].x, data_02254920[0].y, o);
    o = &g_Battle->unk4E94[23];
    q = &data_02254920[1];
    func_ov02_0222CB8C(q, o);
    sub_02051330(o);
    text[0] = 0x51;
    sub_0203d86c(value, 2, &text[1], 0);
    sub_02052a0c(o, text, 0, 0x270F);
    sub_02052474(q->x, q->y, o);
    bg = &g_Battle->layers[7];
    { u32 k; u8 *b; u8 *a; a = (u8 *)&pal.a; b = (u8 *)bg->out[0]->unkC; k = 6;
      do { u8 t0 = b[0], t1 = b[1]; b += 2; a[0] = t0; a[1] = t1; a += 2; } while (--k); }
    { u32 k; u8 *b; u8 *a; a = (u8 *)&pal.b; b = (u8 *)&bg->colors[0]; k = 10;
      do { u8 t0 = b[0], t1 = b[1]; b += 2; a[0] = t0; a[1] = t1; a += 2; } while (--k); }
    sub_0204cba0(0xF0, 0x10, &pal);
    p.layer = 1;
    p.pal = bg->unk218;
    p.unk4 = 0xF;
    p.x0 = 0x1A;
    p.y0 = 0x11;
    p.unkA = p.unkC = 0;
    p.x1 = 4;
    p.y1 = 2;
    p.data = &bg->out[2]->unkC;
    p.w = bg->out[2]->w / 8;
    p.h = bg->out[2]->h / 8;
    sub_0204a3a4(&p);
}

/* 0x02239F3C */
void func_ov02_02239F3C(void) {
    sub_0204a8e0(1, 0x1B, 0x15, 4, 2, 0);
    sub_02058dcc(0x2C);
    sub_02058dcc(0x2D);
}

/* 0x02239F80: set up the move-info panel labels (unk4E94[1..3], [5]) and the BG strip */
void func_ov02_02239F80(u16 value) {
    static TextTemplate data_02254A30[5] = {
        { 15, 2, 1, 3, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 16, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 26, 4, 1, 3, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 4, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 19, 6, 1, 3, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 4, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 23, 6, 1, 3, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 5, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 15, 8, 1, 3, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 14, 6, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
    };
    BgLayerParam p;
    u16 buf[10];
    PalCopy pal;
    MoveRecord *m;
    BattleLayer *bg;
    TextObj *o;
    s32 i;
    s16 id;
    TextTemplate *q;

    sub_0204a984(3, 0xF, 2, 0x11, 0xC, 0);
    for (i = 0x9B; i <= 0xA6; i++) {
        sub_02058f10(i);
    }
    for (i = 1; i <= 0x15; i++) {
        sub_02051bc4(&g_Battle->unk4E94[i]);
    }
    m = sub_02032e4c(value);
    o = &g_Battle->unk4E94[1];
    func_ov02_0222CB8C(data_02254A30, o);
    sub_02051330(o);
    id = value;
    sub_02052a0c(o, sub_0203d77c(id), 0, 0x270F);
    sub_02052474(data_02254A30[0].x, data_02254A30[0].y, o);
    sub_0203d354(0);
    sub_02058eb8(0x9B);
    sub_02058eb8(0x9C);
    o = &g_Battle->unk4E94[2];
    q = &data_02254A30[1];
    func_ov02_0222CB8C(q, o);
    sub_02051330(o);
    sub_0203d86c(m->mpCost, 3, buf, 0);
    sub_02052a0c(o, buf, 0, 0x270F);
    sub_02052474(q->x, q->y, o);
    sub_02058eb8(0x9D);
    o = &g_Battle->unk4E94[3];
    q = &data_02254A30[2];
    func_ov02_0222CB8C(q, o);
    sub_02051330(o);
    if (m->unk6 != 0 && m->unk6 <= 4) {
        sub_0203d86c(m->unk8, 3, buf, 0);
        sub_02052a0c(o, buf, 0, 0x270F);
    } else {
        sub_02052a0c(o, sub_0203d40c(0x38), 0, 0x270F);
    }
    sub_02052474(q->x, q->y, o);
    sub_02058eb8(0x9E);
    if (m->unk4 < 8) {
        sub_02058eb8(m->unk4 + 0x9F);
    }
    o = &g_Battle->unk4E94[5];
    q = &data_02254A30[4];
    func_ov02_0222CB8C(q, o);
    sub_02051330(o);
    sub_02052a0c(o, sub_0203d794(id), 0, 0x270F);
    sub_02052474(q->x, q->y, o);
    bg = &g_Battle->layers[8];
    bg->unk218 = sub_0204a368(3, -1, g_Battle->layers[7].out[1]);
    { u32 k; u8 *b; u8 *a; a = (u8 *)&pal.a; b = (u8 *)g_Battle->layers[7].out[0]->unkC; k = 6;
      do { u8 t0 = b[0], t1 = b[1]; b += 2; a[0] = t0; a[1] = t1; a += 2; } while (--k); }
    { u32 k; u8 *b; u8 *a; a = (u8 *)&pal.b; b = (u8 *)&bg->colors[0]; k = 10;
      do { u8 t0 = b[0], t1 = b[1]; b += 2; a[0] = t0; a[1] = t1; a += 2; } while (--k); }
    sub_0204cbb4(0xF0, 0x10, &pal);
    p.layer = 3;
    p.pal = bg->unk218;
    p.unk4 = 0xF;
    p.x0 = 0x13;
    p.y0 = 4;
    p.unkA = p.unkC = 0;
    p.x1 = 4;
    p.y1 = 2;
    p.data = &g_Battle->layers[7].out[2]->unkC;
    p.w = g_Battle->layers[7].out[2]->w / 8;
    p.h = g_Battle->layers[7].out[2]->h / 8;
    sub_0204a3d0(&p);
}

/* 0x0223A320: set up the two text labels (unk4E94[1], [2]) and the strip drawn from BG 7/8 resources */
void func_ov02_0223A320(u16 value) {
    static TextTemplate data_02254978[2] = {
        { 17, 2, 1, 3, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 12, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 15, 6, 1, 3, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 14, 8, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
    };
    BgLayerParam p;
    PalCopy pal;
    BattleLayer *bg;
    TextObj *o;
    s32 i;
    TextTemplate *q;

    sub_0204a984(3, 0xF, 2, 0x11, 0xC, 0);
    for (i = 0x9B; i <= 0xA7; i++) {
        sub_02058f10(i);
    }
    for (i = 1; i <= 0x15; i++) {
        sub_02051bc4(&g_Battle->unk4E94[i]);
    }
    sub_02058eb8(0xA7);
    o = &g_Battle->unk4E94[1];
    func_ov02_0222CB8C(data_02254978, o);
    sub_02051330(o);
    sub_02052a0c(o, sub_0203d528((s16)value), 0, 0x270F);
    sub_02052474(data_02254978[0].x, data_02254978[0].y, o);
    sub_02058eb8(0x9B);
    o = &g_Battle->unk4E94[2];
    q = &data_02254978[1];
    func_ov02_0222CB8C(q, o);
    sub_02051330(o);
    sub_02052a0c(o, sub_0203d5d0((s16)value), 0, 0x270F);
    sub_02052474(q->x, q->y, o);
    bg = &g_Battle->layers[8];
    bg->unk218 = sub_0204a368(3, -1, g_Battle->layers[7].out[1]);
    { u32 k; u8 *b; u8 *a; a = (u8 *)&pal.a; b = (u8 *)g_Battle->layers[7].out[0]->unkC; k = 6;
      do { u8 t0 = b[0], t1 = b[1]; b += 2; a[0] = t0; a[1] = t1; a += 2; } while (--k); }
    { u32 k; u8 *b; u8 *a; a = (u8 *)&pal.b; b = (u8 *)&bg->colors[0]; k = 10;
      do { u8 t0 = b[0], t1 = b[1]; b += 2; a[0] = t0; a[1] = t1; a += 2; } while (--k); }
    sub_0204cbb4(0xF0, 0x10, &pal);
    p.layer = 3;
    p.pal = bg->unk218;
    p.unk4 = 0xF;
    p.x0 = 0x13;
    p.y0 = 4;
    p.unkA = p.unkC = 0;
    p.x1 = 4;
    p.y1 = 2;
    p.data = &g_Battle->layers[7].out[2]->unkC;
    p.w = g_Battle->layers[7].out[2]->w / 8;
    p.h = g_Battle->layers[7].out[2]->h / 8;
    sub_0204a3d0(&p);
}

/* 0x0223A594 */
void func_ov02_0223A594(void) {
    s32 i;
    sub_0204a984(3, 0xF, 2, 0x11, 0xC, 0);
    for (i = 0x9B; i <= 0xA7; i++) {
        sub_02058f10(i);
    }
    for (i = 1; i <= 0x15; i++) {
        sub_02051bc4(&g_Battle->unk4E94[i]);
    }
    sub_0204b99c(3, g_Battle->layers[8].unk218);
}

/* 0x0223A62C: draw the command icons of both sides around the sprite of a unit */
void func_ov02_0223A62C(s8 unit) {
    static u16 data_02254452[4] = {
        169, 170, 171, 172,
    };
    Sprite *anchor;
    u16 pal;
    s32 side;
    s32 i;
    u8 n;
    s16 y;
    s32 base;

    anchor = sub_02058e64(sub_0205a34c(unit));
    if (anchor == NULL) {
        return;
    }
    for (side = 0; side < 2; side++) {
        if (side == 0) {
            base = 0x2C;
            y = anchor->y.h.hi - 0x30;
        } else {
            base = 0x2E;
            y = anchor->y.h.hi + 0x10;
        }
        n = 0;
        pal = side;
        for (i = 0; i < 5; i++) {
            u8 id = g_Battle->icons[i][side].id;
            if (id != 0) {
                sub_02058b9c(data_02254452[id - 1], (s16)((i + side) * 0x30 + 8), y, 3, 0, base + n);
                sub_020590cc(base + n, pal);
                sub_02058eb8(base + n);
                n++;
            }
        }
    }
}

/* 0x0223A738 */
void func_ov02_0223A738(void) {
    s32 i;
    for (i = 0x2F; i >= 0x2C; i--) {
        if (sub_02058e64(i)) {
            sub_02058dcc(i);
        }
    }
}

/* 0x0223A768: load the target-cursor BG (bg[1]) and draw the cursors for both sides' column masks */
void func_ov02_0223A768(u32 maskA, u32 maskB) {
    static u16 data_02254444[3] = {
        32448, 32764, 10336,
    };
    BgLayerParam p;
    u16 pal[16];
    Battle *battle = g_Battle;
    BattleLayer *bg = &battle->layers[1];
    u32 w;
    s32 i;
    s32 x;
    s32 x2;

    sub_0204a8e0(0, 0, 0, 0x20, 0x18, 0);
    bg->unk218 = sub_0204a32c(0, -1, bg->out[1]);
    w = sub_0207e2e4(battle->layers[1].res[0], bg->out[0]) >> 1;
    sub_0201a0e8(&pal, bg->out[0]->unkC, 0x20);
    if (g_Battle->unk686A == 0) {
        __memcpy(&pal[1], &data_02254444, sizeof(data_02254444));
    }
    sub_0204cba0(0xF0, w, &pal);
    if (maskA != 0) {
        for (i = 0, x = 1; i < 5; i++, x += 6) {
            if (maskA & (0x10 >> i)) {
                p.layer = 0;
                p.pal = bg->unk218;
                p.unk4 = 0xF;
                p.x0 = x;
                p.y0 = 0x10;
                p.unkA = p.unkC = 0;
                p.x1 = 6;
                p.y1 = 8;
                p.data = &bg->out[2]->unkC;
                p.w = bg->out[2]->w / 8;
                p.h = bg->out[2]->h / 8;
                sub_0204a3a4(&p);
            }
        }
    }
    if (maskB != 0) {
        for (i = 0, x2 = 1; i < 5; i++, x2 += 6) {
            if (maskB & (0x10 >> i)) {
                p.layer = 0;
                p.pal = bg->unk218;
                p.unk4 = 0xF;
                p.x0 = x2;
                p.y0 = 8;
                p.unkA = p.unkC = 0;
                p.x1 = 6;
                p.y1 = 8;
                p.data = &bg->out[2]->unkC;
                p.w = bg->out[2]->w / 8;
                p.h = bg->out[2]->h / 8;
                sub_0204a3a4(&p);
            }
        }
    }
    sub_0204b62c(0, 0, 0);
}

/* 0x0223A988 */
void func_ov02_0223A988(void) {
    BattleLayer *bg = &g_Battle->layers[1];
    sub_0204a8e0(0, 0, 0, 0x20, 0x18, 0);
    sub_0204b934(0, bg->unk218);
}

/* 0x0223A9D8: refresh the target-cursor highlight for column mask `mask` and animate the cursor fade */
void func_ov02_0223A9D8(u32 mask, s32 turn)
{
    Battle *battle = g_Battle;
    u32 all;
    s32 found;
    BattleUnit *f;
    long i;
    u16 color;
    u16 r;
    u16 g;
    u16 b;
    BattleLayer *bg = &battle->layers[0];

    if (battle->unk6869 != 0) {
        sub_0201a0e8(&bg->colors[0], bg->out[0]->unkC, 0x20);
        for (i = 0; i < 5; i++) {
            if (mask & (0x10 >> i)) {
                color = bg->colors[3 + i].a;
                r = color & 0x1F;
                g = (color & 0x3E0) >> 5;
                b = (color & 0x7C00) >> 10;
                if (g_Battle->unk686A == 0) {
                    b = g_Battle->unk6896 & ~0x80;
                } else {
                    r = g_Battle->unk6896 & ~0x80;
                }
                bg->colors[3 + i].a = r | ((b << 10) | (g << 5));
            }
        }
        sub_0204cba0(0xF0, 0x10, &bg->colors[0]);
    }
    battle = g_Battle;
    if (battle->unk5755 == 1 && battle->turns[turn].unit <= 5 && battle->unk6869 == 1) {
        all = 0;
        found = 0;
        f = &battle->units[6];
        for (i = 6; i <= 11; i++, f++) {
            if (f->unk0 != -1) {
                all |= f->unk1;
                if (f->unk1 & mask) {
                    found = 1;
                }
            }
        }
        if (found == 1) {
            mask = all;
        }
    }
    for (i = 0; i < 5; i++) {
        battle = g_Battle;
        f = &battle->units[BattleUnit_GetByte1(i)];
        if ((battle->unk6869 == 0 && f->unk0 >= 6) || (battle->unk6869 == 1 && f->unk0 <= 5)) {
            func_ov02_0222E26C(i, 7, 0);
        } else if (f->unk0 != -1) {
            if (f->unk1 & mask) {
                func_ov02_0222E26C(i, 8, 0);
                sub_0204c98c(0x980, 0x10, 0xE - (g_Battle->unk6896 & ~0x80) / 2);
                sub_0204c214();
            } else {
                func_ov02_0222E26C(i, 7, 0);
            }
        }
    }
    if (g_Battle->unk6896 & 0x80) {
        g_Battle->unk6896 -= 2;
        if ((g_Battle->unk6896 & ~0x80) == 0) {
            g_Battle->unk6896 &= ~0x80;
        }
    } else {
        g_Battle->unk6896 += 2;
        if (g_Battle->unk6896 >= 0x20) {
            g_Battle->unk6896 = 0x9C;
        }
    }
}

/* 0x0223AC8C: step both fade slots; TRUE once they are idle. The final check never advances slot, so it
   tests slot 0 twice (original bug; the ROM loads the byte once and loops on the register). */
BOOL func_ov02_0223AC8C(void) {
    s32 i;
    s16 level;
    FadeSlot *slot = g_Battle->fades;
    for (i = 0; i < 2; i++) {
        GfxObj *obj = sub_0204fbdc(slot->id);
        GfxInfo *info = sub_0204f4fc(obj->infoId);
        if (info->data == NULL) {
            slot++;
            continue;
        }
        sub_0204add4(obj->unk2A, obj->unk2C, obj->x, obj->y, 0x20, info->data + 0xC, obj->unk20, 0,
                      info->unk6 | (info->unkA << 12));
        slot->count--;
        if (slot->mode == 1) {
            level = (10 - slot->count) * 10;
        } else if (slot->mode == 2) {
            level = slot->count * 10;
        }
        sub_0205045c(obj->unk20, obj->x, obj->y, 0, level);
        sub_0204ff40(slot->id);
        if (slot->count == 0) {
            slot->mode = 0;
        }
        slot++;
    }
    slot = g_Battle->fades;
    for (i = 0; i < 2; i++) {
        if (slot->mode != 0) {
            return FALSE;
        }
    }
    return TRUE;
}

/* 0x0223ADE8: switch the two fade sprites to the rect set for `mode` (0 or 1) and poll the buttons */
void func_ov02_0223ADE8(s32 mode) {
    Battle *battle;
    u8 v;

    switch (mode) {
    case 0:
        if (mode != g_Battle->unk6C93) {
            sub_0204ff5c(g_Battle->fades[0].id, 0, data_02254650[1], 0, 0);
            sub_0204ff5c(g_Battle->fades[1].id, 0, data_02254650[2], 0, 0);
            sub_0204ff40(g_Battle->fades[0].id);
            sub_0204ff40(g_Battle->fades[1].id);
            g_Battle->unk6C93 = mode;
        }
        break;
    case 1:
        if (mode != g_Battle->unk6C93) {
            sub_0204ff5c(g_Battle->fades[0].id, 0, data_02254650[0], 0, 0);
            sub_0204ff5c(g_Battle->fades[1].id, 0, data_02254650[3], 0, 0);
            sub_0204ff40(g_Battle->fades[0].id);
            sub_0204ff40(g_Battle->fades[1].id);
            g_Battle->unk6C93 = mode;
        }
        break;
    }
    if (sub_02080abc() & 2) {
        g_Battle->unk6C92 = 2;
    }
    if ((sub_02080abc() & 0x201) == 0 && sub_0202b828(g_Battle->unk6C88) == 0) {
        return;
    }
    battle = g_Battle;
    if (battle->unk6C93 == 0) {
        v = 1;
    } else {
        v = 2;
    }
    battle->unk6C92 = v;
}

/* 0x0223B048 */
void func_ov02_0223B048(void) {
    s32 i;
    BattleObjFx *fx = g_Battle->objFx;
    for (i = 6; i <= 11; i++) {
        if (fx->active == 1) {
            func_ov02_0223B278(fx);
            sub_02053444(&fx->obj, fx->obj.x, fx->obj.y);
            sub_02058f3c(fx->id + 0x2C, fx->obj.x, fx->obj.y);
        } else if (fx->active == 2) {
            fx->active = 1;
        }
        fx++;
    }
}

/* 0x0223B0C0: create the effect sprite for every living enemy (fighters 6-11) */
void func_ov02_0223B0C0(void) {
    static u8 data_02255374[5] = {
        4, 10, 16, 22, 28,
    };
    s32 i;
    u8 n = 0;
    BattleUnit *f = &g_Battle->units[6];
    BattleObjFx *fx = g_Battle->objFx;
    for (i = 6; i <= 11; i++) {
        fx->active = 0;
        if (f->unk0 != -1) {
            if (f->core.hp > 0) {
                BattleSlotInfo *info = sub_02059750(f->unk0);
                s32 k;
                if (!(sub_0205487c() & 0x40)) {
                    k = sub_02055ca0(info->unk14);
                    if (k == -1) {
                        k = 1;
                    }
                } else {
                    k = 1;
                }
                fx->active = 2;
                fx->id = n;
                fx->kind = data_02255374[k - 1];
                fx->obj.unk0 = 0;
                fx->obj.unk1 = 4;
                fx->obj.unk2 = 0xFFFF;
                fx->obj.unk4 = 1;
                fx->obj.unk5 = 0;
                fx->obj.unk6 = fx->kind;
                fx->obj.unk8 = info->unk4;
                fx->obj.unkC = fx->obj.unk10 = info->unk6;
                fx->obj.unk14 = fx->obj.unk16 = 0;
                func_ov02_0223B278(fx);
                sub_02052ec8(&fx->obj);
                sub_0205353c(&fx->obj);
                sub_02058b9c(0x24, fx->obj.x, fx->obj.y, 2, 0, fx->id + 0x2C);
                sub_02058eb8(fx->id + 0x2C);
            }
            n++;
        }
        f++;
        fx++;
    }
}

/* 0x0223B220 */
void func_ov02_0223B220(void) {
    s32 i;
    BattleObjFx *fx = g_Battle->objFx;
    for (i = 11; i >= 6; i--) {
        if (fx->active) {
            sub_02058dcc(fx->id + 0x2C);
            sub_0205335c(&fx->obj);
            fx->active = 0;
        }
        fx++;
    }
}

/* 0x0223B278: place an effect sprite relative to its anchor and the camera */
void func_ov02_0223B278(BattleObjFx *fx) {
    s16 *pos = func_021FD930(fx->id, 0);
    if (fx->kind == 4 || fx->kind == 0x10 || fx->kind == 0x1C) {
        fx->obj.x = pos[1] - (fx->kind / 2) * 8 - data_ov02_0218A870.unk0.h.hi;
    } else {
        fx->obj.x = pos[1] - data_ov02_0218A870.unk0.h.hi;
    }
    fx->obj.y = pos[3] + 0x60 - data_ov02_0218A870.unk8.h.hi;
}

/* 0x0223B2EC */
BOOL func_ov02_0223B2EC(BattleTask *obj) {
    Split32 a;
    Split32 b;
    s8 saved[5];
    s8 buf[5];
    Split32 f3;
    Split32 d3;
    Split32 c4;
    Split32 e3;
    Split32 c2;
    s8 me;
    s32 i;
    BattleUnit *u;
    s32 k;
    s32 j;
    u8 m;
    u8 n;
    u8 dur;

    me = g_Battle->turns[obj->turnHead].unit;
    switch (obj->unk1D) {
    case 0:
        a.w = 0;
        a.h.hi = -8;
        b.w = 0;
        func_ov02_0222E15C(1, a, b, 0x11, 0x22);
        sub_02058f78(1, 0x1D, a, b, 0x10, 0x22);
        g_Battle->unk686C = 0x2D;
        obj->unk1D = 1;
        break;
    case 1:
        if (g_Battle->unk686C > 0) {
            g_Battle->unk686C--;
        } else {
            g_Battle->unk48A1 = 1;
            g_Battle->unk48A2 = 4;
            g_Battle->unk48A3 = 1;
            g_Battle->unk686C = 8;
            obj->unk1D = 2;
        }
        break;
    case 2:
        if (g_Battle->unk686C > 0) {
            g_Battle->unk686C--;
        } else {
            u = &g_Battle->units[6];
            for (i = 6; i <= 11; i++, u++) {
                if (u->unk0 != -1 && u->unk0 == me) {
                    b.h.hi = 3;
                    b.h.lo = 0;
                    c2.w = 0;
                    sub_0205a134(0, me, c2, b, 0x10, 0);
                    break;
                }
            }
            obj->unk1D = 3;
        }
        break;
    case 3:
        u = &g_Battle->units[6];
        j = 0;
        for (i = 6; i <= 11; i++, u++) {
            if (u->unk0 != -1) {
                if (u->unk0 == me && sub_0205a1a8(me) == 1) {
                    for (k = 0; k < 5; k++) {
                        if (u->unk1 & (0x10 >> k)) {
                            m = k;
                            break;
                        }
                    }
                    for (k = 0; k < 5; k++) {
                        if (g_Battle->cmd.unk8[0] & (0x10 >> k)) {
                            n = k;
                            break;
                        }
                    }
                    a.h.hi = (n < m) ? -4 : 4;
                    m = m + 5;
                    n = n + 5;
                    a.h.lo = 0;
                    d3.w = 0;
                    k = data_022546E8[n].x - data_022546E8[m].x;
                    if (k < 0) {
                        k = -k;
                    }
                    dur = k / 4;
                    sub_0205a134(0, me, a, d3, dur, 0);
                    m = m - 5;
                    n = n - 5;
                    e3.w = 0;
                    f3.w = 0;
                    e3.h.hi = data_022545A0[n].x - data_022545A0[m].x;
                    f3.h.hi = data_022545A0[n].y - data_022545A0[m].y;
                    e3.w = e3.w / dur;
                    f3.w = f3.w / dur;
                    sub_02058f78(0, j + 0x90, e3, f3, dur, 0);
                    obj->unk1D = 4;
                    break;
                }
                j = (u8)(j + 1);
            }
        }
        break;
    case 4:
        u = &g_Battle->units[6];
        i = 0;
        for (j = 6; j <= 11; j++, u++) {
            if (u->unk0 != -1) {
                if (u->unk0 == me && sub_0205a1a8(me) == 1) {
                    b.h.lo = 0;
                    b.h.hi = -3;
                    c4.w = 0;
                    sub_0205a134(0, me, c4, b, 0x10, 0);
                    obj->unk1D = 5;
                    break;
                }
                i = (u8)(i + 1);
            }
        }
        break;
    case 5:
        u = &g_Battle->units[6];
        i = 0;
        for (j = 6; j <= 11; j++, u++) {
            if (u->unk0 != -1) {
                if (u->unk0 == me && sub_0205a1a8(me) == 1) {
                    u->unk1 = g_Battle->cmd.unk8[0];
                    for (k = 0; k < 5; k++) {
                        if (u->unk1 & (0x10 >> k)) {
                            m = k;
                            break;
                        }
                    }
                    sub_021fd258(i, 0);
                    sub_021fc7d0(sub_020306dc(u->core.species), -1, -1, i, i, m, 0, 1, 0);
                    func_021FD994(i, 0, -1, 0);
                    sub_021fd8f4(i, 0x10, 0);
                    func_ov02_022291E8(1, buf);
                    func_ov02_02228F10(buf);
                    func_ov02_0222907C(1);
                    for (k = 0; k < 5; k++) {
                        saved[k] = g_Battle->turns[obj->turnHead + k].unit;
                    }
                    func_ov02_0222AC3C(obj);
                    for (k = 0; k < 5; k++) {
                        if (saved[k] != (&g_Battle->turns[obj->turnHead])[k].unit) {
                            break;
                        }
                    }
                    if (k < 5) {
                        g_Battle->unk7110 = 1;
                        g_Battle->unk7111 = 0;
                    }
                    obj->unk1D = 6;
                    break;
                }
                i = (u8)(i + 1);
            }
        }
        break;
    case 6:
        if (g_Battle->unk7110 == 0) {
            g_Battle->unk48A1 = 2;
            g_Battle->unk48A2 = 4;
            g_Battle->unk48A3 = 7;
            g_Battle->unk686C = 7;
            obj->unk1D = 7;
        }
        break;
    case 7:
        if (g_Battle->unk686C > 0) {
            g_Battle->unk686C--;
        } else {
            obj->unk2A = 4;
            obj->unk1D = 8;
        }
        break;
    case 8:
        if (obj->unk2B == 7) {
            obj->unk2A = 0;
            obj->unk2B = 0;
            return TRUE;
        }
        break;
    }
    return FALSE;
}

/* 0x0223B980: turn the result of the action into the command list battle->script, which 0223DDC4 runs.
   Matches only with three corrected shared lines: ov01.h 021FE990 (u16 a: the ROM extends j, +324), ov02.h
   UnitCore.unk5A (s16: tested for < 0) and arm9_game_c.h 02033C64 (long v). */
void func_ov02_0223B980(void) {
    long i;
    u8 side;
    u8 hflag;
    u8 last44;
    u8 flags;
    u8 st3C;
    s16 cnt38;
    u16 val34;
    u8 kill30;
    u8 wait2C;
    s16 aAbs;
    u8 dead24;
    BattleHit *row;
    u8 pos;
    long sum4;
    long sum0;
    s16 x74;
    s16 y72;
    s16 x70;
    s16 y6E;
    s16 x6C;
    BattleResult *act;
    BattleSlotInfo *info;
    Battle *b;
    long j;
    long m;
    long n;
    u8 any;
    u8 any2;
    long found;
    long fnd;
    BattleHit *qr;
    BattleHit *q;
    s16 t;
    long hh;
    u16 id;
    long st;
    BattleHit *e;
    s16 v;
    s16 *p;
    BattleUnit *f;
    BattleUnit *f2;
    u8 msk;

    aAbs = dead24 = 0;
    b = g_Battle;
    b->unk6C94 = b->res.unit;
    p = b->script;
    wait2C = sum4 = dead24;
    act = &b->res;
    sum0 = dead24;
    side = act->unit > 5 ? 1 : 0;
    flags = 0;
    g_Battle->unk6C95 = flags - 1;
    cnt38 = flags;
    *p++ = flags;
    if (side == 0) {
        *p++ = flags;
    } else {
        *p++ = 1;
    }
    if (act->move < 0xFFF7) {
        if (side == 1) {
            *p++ = 2;
            *p++ = 0x47;
            *p++ = act->move;
            *p++ = 0x42;
            *p++ = 0xA;
        }
        for (i = 0, row = act->hits[0]; i < 5; row += 12, i++) {
            if (act->masks[i] == 0) {
                break;
            }
            if (flags != 0) {
                *p++ = 0xD;
                if ((flags & 1) && (flags & 2)) {
                    *p++ = 5;
                } else if (flags & 1) {
                    *p++ = 0;
                } else {
                    *p++ = 4;
                }
                *p++ = 0x42;
                *p++ = 0xA;
                flags = 0;
            }
            if (g_Battle->unk6C95 == -1) {
                if (act->masks[i] & 0x40) {
                    hflag = 0;
                } else {
                    hflag = 1;
                }
                if (!(flags & 1)) {
                    if (side == 0 && hflag == 0) {
                        flags |= 1;
                    } else if (side == 1 && hflag == 1) {
                        *p++ = 0xC;
                        *p++ = 0;
                        flags |= 1;
                    }
                }
                found = 0;
                if (side == 0 && hflag == 1) {
                    if (g_Battle->unk5755 == 1) {
                        for (m = 6, f = &g_Battle->units[6]; m <= 11; f++, m++) {
                            if (f->unk0 != -1 && sub_02055d18(f->unk4) == f->unk4) {
                                for (msk = f->unk1, j = 0; j < 5; j++) {
                                    if (msk & (0x10 >> j)) {
                                        pos = j;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                    any = 0;
                    y72 = 0;
                    x74 = 0;
                    for (j = 0; j < 5; j++) {
                        if (act->masks[i] & (0x10 >> j)) {
                            func_ov01_021FE990(j, &x70, &y6E);
                            if (g_Battle->unk5755 == 1) {
                                func_ov01_021FE990(pos, &x6C, &y6E);
                            }
                            x74 += x70;
                            y72 += y6E;
                            any++;
                        }
                    }
                    x74 = sub_02028d40(x74, any);
                    y72 = sub_02028d40(y72, any);
                    found = 1;
                } else if (side == 1) {
                    b = g_Battle;
                    f = &b->units[6];
                    if (b->unk5755 == 1) {
                        for (m = 6; m <= 11; f++, m++) {
                            if (f->unk0 != -1 && sub_02055d18(f->unk4) == f->unk4) {
                                for (msk = f->unk1, j = 0; j < 5; j++) {
                                    if (msk & (0x10 >> j)) {
                                        func_ov01_021FE848(j, &x74, &y72);
                                        break;
                                    }
                                }
                                break;
                            }
                        }
                    } else {
                        for (m = 6; m <= 11; f++, m++) {
                            if (f->unk0 != -1 && f->unk0 == act->unit) {
                                for (msk = f->unk1, j = 0; j < 5; j++) {
                                    if (msk & (0x10 >> j)) {
                                        func_ov01_021FE848(j, &x74, &y72);
                                        break;
                                    }
                                }
                                break;
                            }
                        }
                    }
                    found = 1;
                }
                if (found == 1) {
                    *p++ = 9;
                    *p++ = x74;
                    *p++ = y72;
                    *p++ = 0xA;
                    *p++ = 0x42;
                    *p++ = 0xA;
                }
                if (side == 1) {
                    *p++ = 8;
                    *p++ = act->unit;
                    *p++ = 1;
                    *p++ = 1;
                    *p++ = 0x42;
                    *p++ = 0xC;
                }
                *p++ = 3;
                st = act->masks[i] & 0x1F;
                if (act->move & 0x8000) {
                    id = ((ItemRecord *)sub_02032d88(act->move & ~0x8000))->unk8 * 2;
                } else {
                    id = act->move * 2;
                }
                if ((side == 0 && hflag == 0) || (side == 1 && hflag == 1)) {
                    id++;
                }
                *p++ = act->unit;
                *p++ = st;
                *p++ = hflag;
                *p++ = id;
                if (!(act->move & 0x8000) && i == 0) {
                    f = &g_Battle->units[act->unit];
                    info = sub_02059750(act->unit);
                    if (row->unkE != 0) {
                        *p++ = 0x46;
                        *p++ = act->unit;
                        *p++ = 0;
                        *p++ = -(row->mpDelta < 0 ? -row->mpDelta : row->mpDelta);
                        *p++ = 0x80;
                        *p++ = 0xE;
                        *p++ = act->unit;
                        *p++ = 0;
                    } else {
                        *p++ = 0x46;
                        *p++ = act->unit;
                        *p++ = 0;
                        *p++ = -(info->unk8 - f->core.mp);
                        *p++ = 0x80;
                        *p++ = 0x10;
                        *p++ = act->unit;
                        *p++ = 1;
                        *p++ = -(info->unk8 - f->core.mp);
                    }
                }
                *p++ = 0x44;
                if (((side == 0 && hflag == 1) || (side == 1 && hflag == 0)) && !(flags & 2)) {
                    *p++ = 0xC;
                    *p++ = 4;
                    flags |= 2;
                }
                *p++ = 0x42;
                *p++ = 8;
            }
                any2 = 0;
                if (hflag == 1) {
                    for (m = 0, e = row; m < 12; e++, m++) {
                        if (e->id != -1 && (e->result == 0 || e->result == 1 || e->result == 5)) {
                            if (e->id >= 6) {
                                *p++ = 8;
                                *p++ = e->id;
                                *p++ = 2;
                                *p++ = 1;
                            }
                            *p++ = 4;
                            *p++ = 0x12;
                            *p++ = 6;
                            *p++ = e->id;
                            *p++ = 7;
                            *p++ = e->id;
                            *p++ = 0x1F;
                            *p++ = 0x1F;
                            *p++ = 0x1F;
                            if (e->result == 1) {
                                *p++ = 5;
                                *p++ = e->id;
                                *p++ = 0x2711;
                            }
                            any2 = 1;
                            if (g_Battle->unk5755 == 1 && e->id >= 6) {
                                break;
                            }
                        }
                    }
                    if (any2 == 1) {
                        *p++ = 0x42;
                        *p++ = 0x1E;
                    }
                }
                any = 0;
                st3C = any;
                last44 = any;
                kill30 = any;
                for (j = any, e = row; j < 12; e++, j++) {
                    if (e->id == -1) {
                        continue;
                    }
                    v = 0;
                    switch (e->result) {
                    case 0:
                    case 1:
                        v = e->hpDelta < 0 ? -e->hpDelta : e->hpDelta;
                        if (e->id >= 6 && g_Battle->unk5755 == 1) {
                            sum4 = (s16)(sum4 + (v >= 0 ? v : -v));
                        } else {
                            *p++ = 0x46;
                            *p++ = e->id;
                            *p++ = -(v >= 0 ? v : -v);
                            *p++ = 0;
                            *p++ = 0x80;
                        }
                        if (last44 == 0) {
                            /* g_Battle direct */
                            f = &g_Battle->units[e->id];
                            if (e->id >= 6 && g_Battle->unk5755 == 1) {
                                for (f = &g_Battle->units[6], m = 6; m <= 11; f++, m++) {
                                    if (f->unk0 != -1 && sub_02055d18(f->core.species) == f->core.species) {
                                        break;
                                    }
                                }
                            }
                            if (e->hpDelta < 0 && f->core.hp == 0) {
                                fnd = 0;
                                m = i + 1; /* guard before the qr init */
                                if (m < 5) {
                                    qr = act->hits[m];
                                    do {
                                        for (n = 0, q = qr; n < 12; q++, n++) {
                                            if (e->id >= 6 && g_Battle->unk5755 == 1) {
                                                if (q->hpDelta < 0 && q->id >= 6) {
                                                    fnd = 1;
                                                    break;
                                                }
                                            } else {
                                                if (q->hpDelta < 0 && q->id == e->id) {
                                                    fnd = 1;
                                                    break;
                                                }
                                            }
                                        }
                                        if (fnd == 1) {
                                            break;
                                        }
                                        qr += 12;
                                        m++;
                                    } while (m < 5);
                                }
                                if (fnd == 0) {
                                    last44 = 1;
                                }
                            }
                        }
                        if (e->id >= 6 && e->hpDelta < 0) {
                            sub_02033c64(v);
                        }
                        break;
                    case 3:
                        if (e->mpDelta != 0 && e->hpDelta != 0) {
                            v = -(e->mpDelta + 1);
                            t = -(e->hpDelta + 1);
                            *p++ = 0x46;
                            *p++ = e->id;
                            *p++ = (t < 0 ? -t : t) - 1;
                            *p++ = (v >= 0 ? v : -v) - 1;
                            *p++ = 0x80;
                            cnt38++;
                        } else if (e->mpDelta != 0) {
                            v = -(e->mpDelta + 1);
                            if (e->unkE != 0) {
                                *p++ = 0x46;
                                *p++ = e->id;
                                *p++ = 0;
                                *p++ = e->unkE < 0 ? -e->unkE : e->unkE;
                                *p++ = 0x80;
                            } else {
                                *p++ = 0x46;
                                *p++ = e->id;
                                *p++ = 0;
                                *p++ = (v >= 0 ? v : -v) - 1;
                                *p++ = 0x80;
                            }
                        } else if (e->hpDelta != 0) {
                            v = -(e->hpDelta + 1);
                            *p++ = 0x46;
                            *p++ = e->id;
                            *p++ = (v >= 0 ? v : -v) - 1;
                            *p++ = 0;
                            *p++ = 0x80;
                            info = sub_02059750(e->id);
                            if (e->hpDelta > 0 && info->unk2 == 0) {
                                *p++ = 0x46;
                                *p++ = e->id;
                                *p++ = 0;
                                *p++ = 0;
                                *p++ = 0xFF;
                                if (st3C == 0) {
                                    st3C = 1;
                                }
                                if (e->id >= 6) {
                                    *p++ = 0xB;
                                    *p++ = e->id;
                                }
                            }
                        }
                        if (e->cured != 0xFF) {
                            *p++ = 0x46;
                            *p++ = e->id;
                            *p++ = 0;
                            *p++ = 0;
                            *p++ = 0xFF;
                        }
                        break;
                    case 5:
                        if (e->ailment != 0xFF && e->ailment != 5) {
                            v = e->ailment + 0x2730;
                            if (e->ailment == 2) {
                                *p++ = 0x46;
                                *p++ = e->id;
                                *p++ = -9999;
                                *p++ = 0;
                                *p++ = e->ailment;
                            } else {
                                *p++ = 0x46;
                                *p++ = e->id;
                                *p++ = 0;
                                *p++ = 0;
                                *p++ = e->ailment;
                            }
                        } else if (e->buff != 0xFF) {
                            v = e->buff + 0x2715;
                            if (e->buff == 6 || e->buff == 7) {
                                st3C = 1;
                            }
                        }
                        break;
                    case 2:
                    case 4:
                    case 6:
                        v = 10000;
                        break;
                    }
                    if (cnt38 == 0 && v != 0) {
                        if (e->unk10 != 0) {
                            *p++ = 5;
                            *p++ = e->id;
                            *p++ = -(e->unk10 < 0 ? -e->unk10 : e->unk10);
                            *p++ = 0x46;
                            *p++ = e->id;
                            *p++ = 0;
                            *p++ = -(e->unk10 < 0 ? -e->unk10 : e->unk10);
                            *p++ = 0x80;
                        } else if (e->unkE != 0) {
                            *p++ = 5;
                            *p++ = e->id;
                            *p++ = e->unkE < 0 ? -e->unkE : e->unkE;
                            e->mpDelta = e->unkE < 0 ? -e->unkE : e->unkE;
                        } else {
                            *p++ = 5;
                            *p++ = e->id;
                            *p++ = v;
                        }
                    }
                    if ((e->ailment != 0xFF && e->ailment != 5) || e->cured != 0xFF || e->mpDelta != 0 || e->hpDelta != 0) {
                        if (e->id < 6 || g_Battle->unk5755 != 1) {
                            *p++ = 0xE;
                            *p++ = e->id;
                            *p++ = 0;
                        }
                    }
                    if (v > 0x2712) {
                        any = 1;
                    }
                    if (last44 == 1) {
                        if (e->id != -1 && e->id >= 6) {
                            b = g_Battle;
                            f = &b->units[e->id];
                            if (b->unk5755 == 1) {
                                for (f = &b->units[6], m = 0; m <= 11; f++, m++) {
                                    if (f->unk0 != -1 && sub_02055d18(f->core.species) == f->core.species) {
                                        break;
                                    }
                                }
                            }
                        }
                        if (e->id >= 6) {
                            if (e->hpDelta < 0) {
                                f->core.startHp += e->hpDelta;
                                if (f->core.startHp < 0) {
                                    f->core.startHp = 0;
                                }
                            }
                            if (f->core.hp == 0 && e->hpDelta < 0 && f->core.startHp == 0) {
                                *p++ = 0xA;
                                *p++ = e->id;
                                kill30 = 1;
                            }
                        } else {
                            if (e->hpDelta < 0) {
                                f->core.startHp += e->hpDelta;
                                if (f->core.startHp < 0) {
                                    f->core.startHp = 0;
                                }
                            }
                            if (f->core.hp == 0 && e->hpDelta < 0 && f->core.startHp == 0) {
                                kill30 = 1;
                            }
                        }
                        last44 = 0;
                    }
                }
                if (sum4 != 0) {
                    *p++ = 0x46;
                    *p++ = 6;
                    sum4 = sum4 >= 0 ? sum4 : -sum4;
                    *p++ = -sum4;
                    sum4 = 0;
                    *p++ = 0;
                    *p++ = 0x80;
                    *p++ = 0xE;
                    *p++ = 6;
                    *p++ = sum4;
                }
                if (kill30 != 0) {
                    *p++ = 0x42;
                    *p++ = 0x78;
                    wait2C = 1;
                    last44 = 0;
                }
                if (st3C == 1) {
                    *p++ = 0x14;
                    *p++ = 0x42;
                    *p++ = 0x78;
                }
                *p++ = 0x42;
                if (any == 0) {
                    *p++ = 0x1E;
                } else {
                    *p++ = 0x3C;
                }
                if (act->hpDrain[i] > 0 || act->mpDrain[i] > 0) {
                    if (act->unit <= 5 && !(flags & 1)) {
                        *p++ = 0xC;
                        *p++ = 0;
                        flags |= 1;
                        *p++ = 0x42;
                        *p++ = 8;
                    } else if (act->unit >= 6 && !(flags & 2)) {
                        *p++ = 0xC;
                        *p++ = 4;
                        flags |= 2;
                        *p++ = 0x42;
                        *p++ = 8;
                    }
                    *p++ = 5;
                    *p++ = act->unit;
                    *p++ = 0x2713;
                    *p++ = 0x42;
                    *p++ = 0x3C;
                    *p++ = 5;
                    *p++ = act->unit;
                    if (act->hpDrain[i] > 0) {
                        if (act->hpDrain[i] >= 0x270E) {
                            act->hpDrain[i] = 0x270F;
                        }
                        *p++ = -(act->hpDrain[i] + 1);
                        *p++ = 0x11;
                        *p++ = act->unit;
                        *p++ = act->hpDrain[i];
                        *p++ = 0x46;
                        *p++ = act->unit;
                        *p++ = act->hpDrain[i] < 0 ? -act->hpDrain[i] : act->hpDrain[i];
                        *p++ = 0;
                        *p++ = 0x80;
                        aAbs = act->hpDrain[i] < 0 ? -act->hpDrain[i] : act->hpDrain[i];
                    }
                    if (act->mpDrain[i] > 0) {
                        if (act->mpDrain[i] >= 0x270E) {
                            act->mpDrain[i] = 0x270F;
                        }
                        *p++ = -(act->mpDrain[i] + 1);
                        *p++ = 0x12;
                        *p++ = act->unit;
                        *p++ = act->mpDrain[i];
                        *p++ = 0x46;
                        *p++ = act->unit;
                        *p++ = 0;
                        *p++ = act->mpDrain[i] < 0 ? -act->mpDrain[i] : act->mpDrain[i];
                        *p++ = 0x80;
                    }
                    *p++ = 0xE;
                    *p++ = act->unit;
                    *p++ = 1;
                    *p++ = 0x42;
                    *p++ = 0x1E;
                }
                if (last44 == 1) {
                    for (m = 0, e = row; m < 12; e++, m++) {
                        if (e->id != -1 && e->id >= 6) {
                            b = g_Battle;
                            f = &b->units[e->id];
                            if (b->unk5755 == 1) {
                                for (f = &b->units[6], n = 0; n <= 11; f++, n++) {
                                    if (f->unk0 != -1 && sub_02055d18(f->core.species) == f->core.species) {
                                        break;
                                    }
                                }
                            }
                            if (f->core.hp == 0 && e->hpDelta < 0) {
                                *p++ = 0xA;
                                *p++ = e->id;
                            }
                        }
                    }
                    *p++ = 0x42;
                    *p++ = 0x78;
                    wait2C = 1;
                }
                any = 0;
                if (act->counter[i] < 0) {
                    for (j = 0; j < 6; j++) {
                        if (act->counterUnits[i][j] == -1) {
                            break;
                        }
                        *p++ = 5;
                        *p++ = act->counterUnits[i][j];
                        *p++ = 0x2714;
                    }
                    *p++ = 0x42;
                    *p++ = 0x3C;
                    if (act->unit <= 5 && !(flags & 1)) {
                        *p++ = 0xC;
                        *p++ = 0;
                        *p++ = 0x42;
                        flags |= 1;
                        *p++ = 8;
                    } else if (act->unit >= 6 && !(flags & 2)) {
                        *p++ = 0xC;
                        *p++ = 4;
                        flags |= 2;
                        *p++ = 0x42;
                        *p++ = 8;
                    }
                    *p++ = 0x42;
                    *p++ = 8;
                    if (act->unit >= 6) {
                        *p++ = 8;
                        *p++ = act->unit;
                        *p++ = 2;
                        *p++ = 1;
                    }
                    *p++ = 4;
                    *p++ = 0x12;
                    *p++ = 6;
                    *p++ = act->unit;
                    *p++ = 7;
                    *p++ = act->unit;
                    *p++ = 0x1F;
                    *p++ = 0x1F;
                    *p++ = 0x1F;
                    *p++ = 0x42;
                    *p++ = 0x1E;
                    *p++ = 5;
                    *p++ = act->unit;
                    *p++ = act->counter[i] < 0 ? -act->counter[i] : act->counter[i];
                    *p++ = 0x46;
                    *p++ = act->unit;
                    *p++ = -(act->counter[i] < 0 ? -act->counter[i] : act->counter[i]);
                    *p++ = 0;
                    *p++ = 0x80;
                    *p++ = 0x11;
                    *p++ = act->unit;
                    *p++ = act->counter[i];
                    if (act->unit >= 6) {
                        b = g_Battle;
                        if (b->unk5755 == 1) {
                            for (f = &b->units[6], m = 0; m <= 11; f++, m++) {
                                if (f->unk0 != -1 && sub_02055d18(f->core.species) == f->core.species) {
                                    break;
                                }
                            }
                        } else {
                            f = &b->units[act->unit];
                        }
                    } else {
                        f = &g_Battle->units[act->unit];
                    }
                    *p++ = 0xE;
                    *p++ = act->unit;
                    *p++ = 1;
                    *p++ = 0x42;
                    *p++ = 0x1E;
                    sum0 = (s16)(sum0 + (act->counter[i] < 0 ? -act->counter[i] : act->counter[i]));
                    if (f->core.hp <= (sum0 >= 0 ? sum0 : -sum0)) {
                        if (act->masks[i + 1] != 0) {
                            act->masks[i + 1] = 0;
                        }
                        dead24 = any = 1;                    }
                }
                if (any == 1) {
                    if (act->unit >= 6) {
                        *p++ = 0xA;
                        *p++ = act->unit;
                        *p++ = 0x42;
                        *p++ = 0x78;
                        wait2C = 1;
                    } else {
                        *p++ = 0x42;
                        *p++ = 0x78;
                        wait2C = 1;
                    }
                }
                if (hflag == 1) {
                    for (n = 0, e = row; n < 12; e++, n++) {
                        if (e->id != -1 && e->result <= 1 && e->cured == 4) {
                            *p++ = 0x46;
                            *p++ = act->unit;
                            *p++ = 0;
                            *p++ = 0;
                            *p++ = 0xFF;
                            *p++ = 0xE;
                            *p++ = e->id;
                            *p++ = 0;
                            *p++ = 0x42;
                            *p++ = 0x2D;
                        }
                    }
                }
                st = 0;
                any2 = 0;
                for (j = 0, e = row; j < 12; e++, j++) {
                    if (e->id == -1) {
                        continue;
                    }
                    if (e->result > 1) {
                        continue;
                    }
                    if (e->ailment == 0xFF && e->buff == 0xFF) {
                        continue;
                    }
                    b = g_Battle;
                    f = &b->units[e->id];
                    if (b->unk5755 == 1) {
                        for (f = &b->units[6], n = 0; n <= 11; f++, n++) {
                            if (f->unk0 != -1 && sub_02055d18(f->core.species) == f->core.species) {
                                break;
                            }
                        }
                    }
                    if (f->core.hp == 0) {
                        continue;
                    }
                    if (e->id >= 6) {
                        *p++ = 8;
                        *p++ = e->id;
                        *p++ = 2;
                        *p++ = 1;
                    }
                    *p++ = 4;
                    *p++ = 0x12;
                    *p++ = 6;
                    *p++ = e->id;
                    *p++ = 7;
                    *p++ = e->id;
                    *p++ = 0x1F;
                    *p++ = 0x1F;
                    *p++ = 0x1F;
                    if (e->ailment != 0xFF) {
                        if (e->ailment == 5) {
                            val34 = 0x2712;
                            st = 2;
                            f = &g_Battle->units[e->id];
                            f->core.ailment = 0xFF;
                            f->core.unk5A = 0;
                            f->core.ailmentTurns = 0;
                        } else {
                            val34 = e->ailment + 0x2730;
                            if (e->ailment == 2) {
                                f = &g_Battle->units[e->id];
                                e->hpDelta = -f->core.hp;
                                *p++ = 0x11;
                                *p++ = e->id;
                                *p++ = e->hpDelta;
                                *p++ = 0x46;
                                *p++ = e->id;
                                *p++ = -9999;
                                *p++ = 0;
                                *p++ = 2;
                                any2 = 1;
                            } else {
                                *p++ = 0x46;
                                *p++ = e->id;
                                *p++ = 0;
                                *p++ = 0;
                                *p++ = e->ailment;
                                *p++ = 0xE;
                                *p++ = e->id;
                                *p++ = 0;
                            }
                        }
                    } else if (e->buff != 0xFF) {
                        val34 = e->buff + 0x2715;
                        if (e->buff == 6 || e->buff == 7) {
                            st = 2;
                        }
                    }
                    *p++ = 5;
                    if (st == 0) {
                        st = 1;
                    }
                    *p++ = e->id;
                    *p++ = val34;
                    *p++ = 0xE;
                    *p++ = e->id;
                    *p++ = 0;
                }
                if (st == 2) {
                    st = 1;
                    *p++ = 0x14;
                }
                if (st == 1) {
                    *p++ = 0x42;
                    *p++ = 0x3C;
                }
                if (any2 == 1) {
                    for (n = 0, e = row; n < 12; e++, n++) {
                        if (e->id != -1 && e->id >= 6) {
                            f = &g_Battle->units[e->id];
                            if (e->ailment == 2) {
                                *p++ = 0xA;
                                *p++ = e->id;
                            }
                        }
                    }
                    *p++ = 0x42;
                    *p++ = 0x78;
                    wait2C = 1;
                }
        }
        if (flags != 0) {
            *p++ = 0xD;
            if ((flags & 1) && (flags & 2)) {
                *p++ = 5;
            } else if (flags & 1) {
                *p++ = 0;
            } else {
                *p++ = 4;
            }
            *p++ = 0x42;
            *p++ = 0xA;
            flags = 0;
        }
    } else if (act->move >= 0xFFFA && act->move <= 0xFFFE) {
        *p++ = 2;
        if (act->move == 0xFFFA) {
            *p++ = 0xC;
        } else if (act->move == 0xFFFB) {
            *p++ = 0xB;
        } else if (act->move == 0xFFFC) {
            *p++ = 0xD;
        } else if (act->move == 0xFFFD) {
            *p++ = 0xA;
        } else {
            *p++ = 9;
        }
        *p++ = 0;
        *p++ = 0x42;
        *p++ = 0x4B;
        if (g_Battle->unk6869 == 0 && side == 0) {
            flags |= 1;
        }
    } else if (act->move == 0xFFF7) {
        *p++ = 2;
        *p++ = 0x44;
        *p++ = 0;
        *p++ = 0x42;
        *p++ = 0x4B;
    } else if (act->move == 0xFFF8) {
        *p++ = 2;
        *p++ = 0x45;
        *p++ = 0;
        *p++ = 0x42;
        *p++ = 0x4B;
        *p++ = 4;
        *p++ = 9;
        *p++ = 7;
        *p++ = act->unit;
        *p++ = 0x1F;
        *p++ = 0x1F;
        *p++ = 0x1F;
        *p++ = 0x42;
        *p++ = 0x1E;
    } else if (act->move == 0xFFF9) {
        *p++ = 2;
        *p++ = 0x46;
        *p++ = 0;
        *p++ = 0x42;
        *p++ = 0x4B;
    } else if (side == 0) {
        *p++ = 2;
        *p++ = 1;
        *p++ = 0;
        *p++ = 0x42;
        *p++ = 0x4B;
        *p++ = 2;
        *p++ = 2;
        *p++ = 0;
        *p++ = 0x42;
        *p++ = 0x1E;
        *p++ = 2;
        *p++ = 3;
        *p++ = 0;
        *p++ = 0x42;
        *p++ = 0x1E;
        *p++ = 2;
        *p++ = 4;
        *p++ = 0;
        *p++ = 0x42;
        *p++ = 0x1E;
        *p++ = 2;
        if (act->hits[0][0].result == 7) {
            *p++ = 6;
        } else {
            *p++ = 5;
        }
        *p++ = 0;
        if (act->hits[0][0].result == 7) {
            *p++ = 4;
            *p++ = 0x2F;
        }
        *p++ = 0x42;
        *p++ = 0x4B;
    } else {
        for (m = 6, f = &g_Battle->units[6]; m <= 11; f++, m++) {
            if (f->unk0 != -1 && f->unk0 == act->unit) {
                for (msk = f->unk1, j = 0; j < 5; j++) {
                    if (msk & (0x10 >> j)) {
                        func_ov01_021FE848(j, &x74, &y72);
                        break;
                    }
                }
                break;
            }
        }
        *p++ = 9;
        *p++ = x74;
        *p++ = y72;
        *p++ = 0xA;
        *p++ = 0x42;
        *p++ = 0xA;
        *p++ = 2;
        *p++ = 8;
        *p++ = 0;
        *p++ = 0x42;
        *p++ = 0xA;
        *p++ = 0xA;
        *p++ = act->unit;
        *p++ = 0x42;
        *p++ = 0x2D;
    }
    if (func_ov02_02241980(1) == 0) {
        f2 = &g_Battle->units[act->unit];
        if (f2->core.hp > 0 && f2->core.unk5A < 0 && dead24 == 0) {
            if (act->unit <= 5 && !(flags & 1)) {
                *p++ = 0xC;
                flags |= 1;
                *p++ = 0;
                *p++ = 0x42;
                *p++ = 8;
            } else if (act->unit >= 6 && !(flags & 2)) {
                *p++ = 0xC;
                *p++ = 4;
                flags |= 2;
                *p++ = 0x42;
                *p++ = 8;
            }
            *p++ = 0x11;
            *p++ = act->unit;
            *p++ = f2->core.unk5A;
            *p++ = 5;
            *p++ = act->unit;
            *p++ = 0x2730;
            *p++ = 4;
            *p++ = 0x12;
            *p++ = 6;
            *p++ = act->unit;
            *p++ = 0x42;
            *p++ = 0x1E;
            *p++ = 0x42;
            *p++ = 0x3C;
            found = 0;
            t = f2->core.unk5A < 0 ? -f2->core.unk5A : f2->core.unk5A;
            *p++ = 5;
            *p++ = act->unit;
            *p++ = t;
            *p++ = 0x46;
            *p++ = act->unit;
            *p++ = -(t < 0 ? -t : t);
            *p++ = 0;
            *p++ = 0x80;
            if (sum0 != 0) {
                hh = f2->core.unk5A < 0 ? -f2->core.unk5A : f2->core.unk5A;
                sum0 = sum0 < 0 ? -sum0 : sum0;
                if (f2->core.hp + aAbs - sum0 <= hh) {
                    found = 1;
                }
            } else {
                hh = f2->core.unk5A < 0 ? -f2->core.unk5A : f2->core.unk5A;
                if (f2->core.hp + aAbs <= hh) {
                    found = 1;
                }
            }
            *p++ = 0xE;
            *p++ = act->unit;
            *p++ = 0;
            *p++ = 0x42;
            *p++ = 0x1E;
            if (found == 1) {
                if (act->unit >= 6) {
                    *p++ = 0xA;
                    *p++ = act->unit;
                    *p++ = 0x42;
                    *p++ = 0x78;
                    wait2C = 1;
                } else {
                    *p++ = 0x42;
                    *p++ = 0x78;
                    wait2C = 1;
                }
            }
        }
    }
    if (wait2C != 0) {
        *p++ = 0x13;
        *p++ = 0x42;
        *p++ = 0x3C;
    }
    if (flags != 0) {
        *p++ = 0xD;
        if ((flags & 1) && (flags & 2)) {
            *p++ = 5;
        } else if (flags & 1) {
            *p++ = 0;
        } else {
            *p++ = 4;
        }
        *p++ = 0x42;
        *p++ = 0xA;
    }
    *p++ = 1;
    *p++ = side != 0 ? 1 : 0;
}

/* 0x0223DDC4: run the command list that 0223B980 has written. TRUE when the list says that the display is done.
   Compiles and matches only with corrected shared lines: arm9_game.h 0204CCA4, 0204CD00, 0204CD5C, 0204CDB4 (third
   parameter u16, all four return s32: the ROM stores r0), ov01.h 021FC26C (s16, s16), 021FEAD8 (u16 a), 021FF07C (u16 a),
   overlays.h 021FD994 (u32 idx, u16 a, s16 b, s32 sel). */
BOOL func_ov02_0223DDC4(BattleTask *o) {
    u8 ret;
    s16 x4c;
    s16 x48;
    s16 a2;
    s16 a3;
    u16 fl;
    u16 u;
    u16 pos;
    s16 s;
    s16 a1;
    s32 i;
    s32 j;
    s32 k;
    s16 mask;
    u8 cnt;
    s32 n;
    u8 m;
    s16 sx;
    s16 sy;
    s16 x70;
    s16 x6e;
    s16 y6c;
    s16 v;
    BattleUnit *f;
    s16 w;
    BattleFx *e10;
    BattleShake *e24;
    Sprite *spr;
    EnemyPic *pt;
    s32 all;
    BattleFlash *e4;
    s8 *s8p;
    s32 fx;
    s32 fy;
    BattleSlot4 *e4b;
    s32 id;
    s32 hid;
    SlotStat *hp;
    BattleLayer *bgs;
    BattleLayer *bg;
    BgLayerParam prm;
    BgScrollAnim *e12;
    u16 u2;
    Split32 p78;
    Split32 p74;
    u8 u8v;
    s32 t;
    u32 idx;
    u32 sz;
    u8 single;

    ret = 0;
    if (o->wait > 0) {
        o->wait--;
    } else {
    do {
    switch (*o->pc++) {
    case 0:
        o->pc++;
        g_Battle->unk6C96 = 0;
        for (i = 0; i < 12; i++) {
            g_Battle->fx[i].id = -1;
            g_Battle->shakes[i].id = -1;
            g_Battle->flash[i].id = -1;
        }
        for (i = 0; i < 6; i++) {
            g_Battle->unk6F48[i] = -1;
            g_Battle->unk6F4E[i].id = -1;
        }
        for (i = 0; i < 4; i++) {
            g_Battle->unk1B88[i] = g_Battle->unk23FC[i] = g_Battle->unk6FE0[i] = g_Battle->unk6FE8[i] = g_Battle->unk6FE4[i] = g_Battle->unk6FEC[i] = 0xFF;
            g_Battle->bgPosMain[i].x.w = g_Battle->bgPosMain[i].y.w = g_Battle->bgPosSub[i].x.w = g_Battle->bgPosSub[i].y.w =
                g_Battle->bgAnimMain[i].count = g_Battle->bgAnimSub[i].count = 0;
        }
        g_Battle->unk575A = 0xFF;
        g_Battle->unk6FF8 = 0;
        func_ov02_02251444();
        func_ov01_021FABA0();
        func_ov01_021FABDC();
        func_ov01_021FC26C(0, 0);
        sub_0204b62c(0, 0, 0);
        sub_02049d94(0, 1, 2, 3);
        sub_0207d2d0(1);
        func_ov01_021FECB8(3, 0);
        break;
    case 1:
        v = *o->pc++;
        func_ov01_021FAC14();
        func_ov01_021FAC30();
        if (v == 1) {
            g_Battle->unk48A1 = 2;
            g_Battle->unk48A2 = 5;
            sub_02049d94(1, 2, 0, 3);
            sub_0207d2d0(0);
        }
        sub_02049d94(1, 2, 0, 3);
        func_ov01_021FECB8(2, 0);
        func_ov02_02251458();
        ret = 2;
        o->unk1C++;
        break;
    case 2:
        v = *o->pc++;
        func_ov02_0222CBD0(v, *o->pc++);
        g_Battle->unk6C96 = 0x4B;
        break;
    case 3:
        o->pc++;
        mask = *o->pc++;
        o->pc++;
        fl = *o->pc++;
        cnt = 0;
        for (k = 0; k < 5; k++) {
            if (mask & (0x10 >> k)) {
                cnt++;
            }
        }
        if (cnt == 2) {
            if ((mask & 8) && (mask & 2)) {
                mask |= 4;
                cnt = 3;
            } else if ((mask & 0x10) && (mask & 4)) {
                mask |= 8;
                cnt = 3;
            } else if ((mask & 4) && (mask & 1)) {
                mask |= 2;
                cnt = 3;
            }
        } else if (cnt == 4) {
            if (!(mask & 4)) {
                mask |= 4;
                cnt = 5;
            }
        }
        if (fl & 1) {
            if (cnt == 2) {
                for (k = 0; k < 5; k++) {
                    if (mask & (0x10 >> k)) {
                        x4c = k * 0x30 - 0x60;
                        x48 = 0x28;
                        break;
                    }
                }
            } else if (cnt == 4) {
                m = 0;
                for (k = 0; k < 5; k++) {
                    if (mask & (0x10 >> k)) {
                        m++;
                        if (m == 2) {
                            x4c = k * 0x30 - 0x60;
                            x48 = 0x28;
                            break;
                        }
                    }
                }
            } else {
                sy = 0;
                sx = 0;
                for (k = 0; k < 5; k++) {
                    if (mask & (0x10 >> k)) {
                        sx += k * 0x30 + 0x20;
                        sy += 0x98;
                    }
                }
                x4c = sub_02028d40(sx, cnt) - 0x80;
                x48 = sub_02028d40(sy, cnt) - 0x70;
            }
            x4c = x4c / 8;
            x48 = x48 / 8;
            func_ov01_021FC26C(x4c, -1);
        } else {
            if (g_Battle->unk5755 == 1) {
                for (k = 6, f = &g_Battle->units[6]; k <= 11; f++, k++) {
                    if (f->unk0 != -1 && sub_02055d18(f->unk4) == f->unk4) {
                        for (j = 0; j < 5; j++) {
                            if (f->unk1 & (0x10 >> j)) {
                                pos = (u8)j;
                                break;
                            }
                        }
                    }
                }
            }
            if (cnt == 2) {
                m = 0;
                n = 0;
                sy = 0;
                for (k = 0; k < 5; k++) {
                    if (mask & (0x10 >> k)) {
                        m++;
                        if (func_ov01_021FEAD8(k, &x6e, &y6c) == 1) {
                            if (g_Battle->unk5755 == 1) {
                                func_ov01_021FEAD8(pos, &x70, &y6c);
                            }
                            sy += y6c;
                            n = (u8)(n + 1);
                        }
                        if (m == 1) {
                            x4c = x6e;
                        }
                    }
                }
                x48 = sub_02028d40(sy, n);
            } else if (cnt == 4) {
                m = 0;
                n = 0;
                sy = 0;
                for (k = 0; k < 5; k++) {
                    if (mask & (0x10 >> k)) {
                        m++;
                        if (func_ov01_021FEAD8(k, &x6e, &y6c) == 1) {
                            if (g_Battle->unk5755 == 1) {
                                func_ov01_021FEAD8(pos, &x70, &y6c);
                            }
                            sy += y6c;
                            n = (u8)(n + 1);
                        }
                        if (m == 2) {
                            x4c = x6e;
                        }
                    }
                }
                x48 = sub_02028d40(sy, n);
            } else {
                sy = 0;
                sx = 0;
                for (k = 0; k < 5; k++) {
                    if (mask & (0x10 >> k)) {
                        func_ov01_021FEAD8(k, &x6e, &y6c);
                        if (g_Battle->unk5755 == 1) {
                            func_ov01_021FEAD8(pos, &x70, &y6c);
                        }
                        sx += x6e;
                        sy += y6c;
                    }
                }
                x4c = sub_02028d40(sx, cnt);
                x48 = sub_02028d40(sy, cnt);
            }
            x4c = (s16)(x4c - data_ov02_0218A870.unk0.h.hi) / 8;
            x48 = (s16)(x48 - data_ov02_0218A870.unk8.h.hi) / 8;
            func_ov01_021FC26C(x4c - 0x10, x48 - 0xC);
        }
        func_ov01_021FF07C(fl);
        break;
    case 4:
        Battle_AddPair(*o->pc++, 0);
        break;
    case 5:
        v = *o->pc++;
        w = *o->pc++;
        for (i = 0, e10 = g_Battle->fx; i < 12; e10++, i++) {
            if (e10->id == -1) {
                e10->id = v;
                if (w < 0x2712) {
                    e10->dir = 0;
                    e10->timer = 0x1E;
                } else {
                    e10->dir = 1;
                    e10->timer = 0x3C;
                }
                e10->y.w = 0;
                e10->x.w = 0;
                if (v <= 5) {
                    for (j = 0; j < 3; j++) {
                        if (v == g_Battle->unk386C[j]) {
                            break;
                        }
                    }
                    spr = sub_02058e64(sub_0205a34c((s8)v));
                    e10->x.h.hi = spr->x.h.hi + 0x19;
                    e10->y.h.hi = spr->y.h.hi - 0x1C;
                } else if (v >= 6 && v <= 11) {
                    for (j = 6, f = &g_Battle->units[6]; j <= 11; f++, j++) {
                        if (f->unk0 != -1) {
                            if (f->unk0 == v) {
                                s32 k5;
                                for (k5 = 0; k5 < 5; k5++) {
                                    if (f->unk1 == (0x10 >> k5)) {
                                        cnt = k5;
                                        break;
                                    }
                                }
                                break;
                            }
                            n = (u8)(n + 1);
                        }
                    }
                    e10->x.h.hi = cnt * 0x30 + 0x21;
                    e10->y.h.hi = 0x30;
                }
                e10->obj = func_ov02_0222C934(w, e10->x.h.hi, e10->y.h.hi, 1);
                break;
            }
        }
        break;
    case 6:
        v = *o->pc++;
        all = 0;
        if (v >= 6 && v <= 11 && g_Battle->unk5755 == 1) {
            for (i = 0, e24 = g_Battle->shakes; i < 12; e24++, i++) {
                if ((s8)(e24->id & ~0x80) == (s8)v) {
                    break;
                }
            }
            if (i < 12) {
                break;
            }
            all = 1;
        }
        e24 = g_Battle->shakes;
        if (all == 0) {
            for (k = 0; k < 12; e24++, k++) {
                if (e24->id == -1) {
                    e24->id = v;
                    e24->timer = 0x1E;
                    if (v <= 5) {
                        spr = sub_02058e64(sub_0205a34c((s8)v));
                        if (spr != NULL) {
                            e24->x.w = spr->x.w;
                            e24->y.w = spr->y.w;
                        } else {
                            e24->x.w = 0;
                            e24->y.w = 0;
                        }
                    } else if (v >= 6 && v <= 11) {
                        spr = sub_02058e64(sub_0205a34c((s8)v));
                        if (spr != NULL) {
                            e24->x.w = spr->x.w;
                            e24->y.w = spr->y.w;
                        } else {
                            e24->x.w = 0;
                            e24->y.w = 0;
                        }
                        spr = sub_02058e64(v + 0x8A);
                        e24->objX.w = spr->x.w;
                        e24->objY.w = spr->y.w;
                        pt = func_021FD930(v - 6, 0);
                        if (pt != NULL) {
                            e24->unk1C = pt->x.w;
                            e24->unk20 = pt->y.w;
                        } else {
                            e24->unk1C = 0x100;
                            e24->unk20 = 0xC0;
                        }
                    }
                    break;
                }
            }
        } else {
            for (n = 0, k = 6, f = &g_Battle->units[6]; k < 12; f++, k++) {
                if (f->unk0 != -1) {
                    for (j = 0, e24 = g_Battle->shakes; j < 12; e24++, j++) {
                        if (e24->id == -1) {
                            e24->id = k;
                            e24->timer = 0x1E;
                            if (sub_02055d18(f->unk4) == f->unk4) {
                                spr = sub_02058e64(sub_0205a34c((s8)k));
                                e24->x.w = spr->x.w;
                                e24->y.w = spr->y.w;
                                spr = sub_02058e64(k + 0x8A);
                                e24->objX.w = spr->x.w;
                                e24->objY.w = spr->y.w;
                            } else {
                                e24->id |= 0x80;
                            }
                            pt = func_021FD930(n, 0);
                            if (pt != NULL) {
                                e24->unk1C = pt->x.w;
                                e24->unk20 = pt->y.w;
                            }
                            n = (u8)(n + 1);
                            break;
                        }
                    }
                }
            }
        }
        break;
    case 7:
        v = *o->pc++;
        a1 = *o->pc++;
        a2 = *o->pc++;
        a3 = *o->pc++;
        all = 0;
        if (v >= 6 && v <= 11 && g_Battle->unk5755 == 1) {
            for (k = 6, f = &g_Battle->units[6]; k <= 11; f++, k++) {
                if (f->unk0 != -1 && sub_02055d18(f->unk4) == f->unk4) {
                    for (j = 0, e4 = g_Battle->flash; j < 12; e4++, j++) {
                        if (e4->id == j) {
                            break;
                        }
                    }
                    break;
                }
            }
            if (j < 12) {
                break;
            }
            all = 1;
        }
        if (all == 0) {
            for (k = 0, e4 = g_Battle->flash; k < 12; e4++, k++) {
                if (e4->id == -1) {
                    e4->id = v;
                    e4->timer = 0x1E;
                    e4->unk2 = a3 + ((a1 << 10) + (a2 << 5));
                    break;
                }
            }
        } else {
            for (k = 6, f = &g_Battle->units[6]; k < 12; f++, k++) {
                if (f->unk0 != -1 && sub_02055d18(f->core.species) == f->core.species) {
                    for (j = 0, e4 = g_Battle->flash; j < 12; e4++, j++) {
                        if (e4->id == -1) {
                            e4->id = k;
                            e4->timer = 0x1E;
                            e4->unk2 = a3 + ((a1 << 10) + (a2 << 5));
                            break;
                        }
                    }
                    break;
                }
            }
        }
        break;
    case 8:
    {
        Battle *gb8;
        v = *o->pc++;
        a1 = *o->pc++;
        a2 = *o->pc++;
        all = 0;
        if (v >= 6 && v <= 11 && (gb8 = g_Battle)->unk5755 == 1) {
            for (k = 6, s8p = &gb8->units[6].unk0, n = 0; k <= 11; s8p += sizeof(BattleUnit), k++) {
                if (*s8p != -1) {
                    if (*s8p == v) {
                        for (j = 0, s8p = gb8->unk6F48; j < 6; s8p++, j++) {
                            if (*s8p == n) {
                                break;
                            }
                        }
                        break;
                    }
                    n = (u8)(n + 1);
                }
            }
            if (j < 6) {
                break;
            }
            all = 1;
        }
        if (all == 0) {
            for (k = 0, s8p = g_Battle->unk6F48; k < 6; s8p++, k++) {
                if (*s8p == -1) {
                    for (j = 6, f = &g_Battle->units[6], n = 0; j <= 11; f++, j++) {
                        if (f->unk0 != -1) {
                            if (f->unk0 == v) {
                                break;
                            }
                            n = (u8)(n + 1);
                        }
                    }
                    *s8p = n;
                    func_021FD994(*s8p, a1, a2, 0);
                    break;
                }
            }
        } else {
            u = a1;
            for (k = 6, f = &g_Battle->units[6], n = 0; k < 12; f++, k++) {
                if (f->unk0 != -1) {
                    for (j = 0, s8p = g_Battle->unk6F48; j < 6; s8p++, j++) {
                        if (*s8p == -1) {
                            *s8p = n;
                            func_021FD994(*s8p, u, a2, 0);
                            break;
                        }
                    }
                    n = (u8)(n + 1);
                }
            }
        }
        break;
    }
    case 9:
        v = *o->pc++;
        a1 = *o->pc++;
        a2 = *o->pc++;
        fy = 0;
        ((Split32 *)&fy)->h.hi = a1 - 0x60;
        fx = 0;
        ((Split32 *)&fx)->h.hi = v - 0x80;
        fx -= data_ov02_0218A870.unk0.w;
        fy -= data_ov02_0218A870.unk8.w;
        fx = sub_02028d40(fx, a2);
        fy = sub_02028d40(fy, a2);
        g_Battle->unk6FF0 = fx;
        g_Battle->unk6FF4 = fy;
        g_Battle->unk6FF8 = a2;
        break;
    case 10:
    {
        BattleSlot4 *be4b; BattleUnit *bf;
        v = *o->pc++;
        for (i = 0, be4b = g_Battle->unk6F4E; i < 6; be4b++, i++) {
            if (be4b->id == -1) {
                j = 6;
                n = 0;
                bf = &g_Battle->units[6];
                if (g_Battle->unk5755 == 1) {
                    for (; j <= 11; bf++, j++) {
                        if (bf->unk0 != -1) {
                            if (sub_02055d18(bf->core.species) == bf->core.species) {
                                break;
                            }
                            n = (u8)(n + 1);
                        }
                    }
                    for (j = 0; j < 6; j++) {
                        if (be4b->id == n) {
                            break;
                        }
                    }
                    if (j < 6) {
                        goto brk;
                    }
                } else {
                    for (; j <= 11; bf++, j++) {
                        if (bf->unk0 != -1) {
                            if (bf->unk0 == v) {
                                break;
                            }
                            n = (u8)(n + 1);
                        }
                    }
                }
                be4b->id = n;
                be4b->timer = 0x28;
                pt = func_021FD930(n, 0);
                if (pt != NULL) {
                    be4b->unk1 = sub_0204cd5c((pt->unk38 << 8) + 0xA00, 0x100, 0x7FFF, 1, 1);
                }
                if (BNot(0x40)) {
                    sub_02033a94(bf->core.species, 1);
                }
                break;
            }
        }
        Battle_AddPair(0x26, 0);
        break;
    }
    case 11:
    {
        BattleSlot4 *be4b; BattleUnit *bf;
        v = *o->pc++;
        for (i = 0, be4b = g_Battle->unk6F66; i < 6; be4b++, i++) {
            if (be4b->id == -1) {
                j = 6;
                n = 0;
                bf = &g_Battle->units[6];
                if (g_Battle->unk5755 == 1) {
                    for (; j <= 11; bf++, j++) {
                        if (bf->unk0 != -1) {
                            if (sub_02055d18(bf->core.species) == bf->core.species) {
                                break;
                            }
                            n = (u8)(n + 1);
                        }
                    }
                    for (j = 0; j < 6; j++) {
                        if (be4b->id == n) {
                            break;
                        }
                    }
                    if (j < 6) {
                        goto brk;
                    }
                } else {
                    for (; j <= 11; bf++, j++) {
                        if (bf->unk0 != -1) {
                            if (bf->unk0 == v) {
                                break;
                            }
                            n = (u8)(n + 1);
                        }
                    }
                }
                be4b->id = n;
                be4b->timer = 0;
                single = g_Battle->unk5755 == 0;
                id = sub_020306dc(bf->core.species);
                if (id != 0xFFFF) {
                    for (j = 0; j < 5; j++) {
                        if (bf->unk1 == (0x10 >> j)) {
                            cnt = j;
                            break;
                        }
                    }
                    sub_021fc7d0(id, -1, -1, n, n, cnt, g_Battle->unk5755, single, 0);
                    func_021FD994(n, 0, -1, 0);
                    if (g_Battle->unk5755 == 1 && sub_02055d18(bf->unk4) != bf->unk4) {
                        hid = 1;
                    } else {
                        hid = 0;
                    }
                    sub_021fd8f4(n, 0x10, 0);
                    pt = func_021FD930(n, 0);
                    be4b->unk1 = sub_0204cca4((pt->unk38 << 8) + 0xA00, 0x100, 0x7FFF, 1, 1);
                    if (hid != 0) {
                        sub_021fd8f4(n, 0x10, 0);
                    }
                }
                break;
            }
        }
        Battle_AddPair(0x27, 0);
        break;
    }
    case 12:
        v = *o->pc++;
        g_Battle->unk48A1 = 1;
        g_Battle->unk48A2 = v;
        g_Battle->unk48A3 = 1;
        if (g_Battle->unk4E8D == 1) {
            sub_02059024(0x2B, 2);
        }
        break;
    case 13:
        v = *o->pc++;
        g_Battle->unk48A1 = 2;
        g_Battle->unk48A2 = v;
        g_Battle->unk48A3 = 8;
        break;
    case 14:
        s = *o->pc++;
        a1 = *o->pc++;
        if (s <= 5) {
            func_ov02_0222EE58();
            func_ov02_0222E28C(s, a1);
        } else if (g_Battle->unk5755 == 1) {
            for (k = 6, f = &g_Battle->units[6]; k <= 11; f++, k++) {
                if (f->unk0 != -1) {
                    func_ov02_0222E28C(k, a1);
                }
            }
        } else {
            func_ov02_0222E28C(s, a1);
        }
        ((BattleSlotInfo *)sub_02059750(s))->unk10 = data_02256AD8[s].status;
        sub_0205a650(s);
        data_02256AC1 = 1;
        break;
    case 15:
        s = *o->pc++;
        a1 = *o->pc++;
        a2 = *o->pc++;
        if (s <= 5) {
            func_ov02_0222EE58();
            func_ov02_0222E4C0(s, a1, a2);
        } else if (g_Battle->unk5755 == 1) {
            for (k = 6, f = &g_Battle->units[6]; k <= 11; f++, k++) {
                if (f->unk0 != -1) {
                    func_ov02_0222E4C0(k, a1, a2);
                }
            }
        } else {
            func_ov02_0222E4C0(s, a1, a2);
        }
        break;
    case 16:
        s = *o->pc++;
        a1 = *o->pc++;
        a2 = *o->pc++;
        if (s <= 5) {
            func_ov02_0222EE58();
            func_ov02_0222E6D0(s, a1, a2);
        } else if (g_Battle->unk5755 == 1) {
            for (k = 6, f = &g_Battle->units[6]; k <= 11; f++, k++) {
                if (f->unk0 != -1) {
                    func_ov02_0222E6D0(k, a1, a2);
                }
            }
        } else {
            func_ov02_0222E6D0(s, a1, a2);
        }
        break;
    case 70:
    {
        s16 bs, ba1, ba2;
        bs = *o->pc++;
        ba1 = *o->pc++;
        ba2 = *o->pc++;
        a3 = *o->pc++;
        if (bs <= 5) {
            hp = &data_02256AD8[bs];
            hp->hp += ba1;
            hp->mp += ba2;
            if (hp->hp <= 0) {
                Battle_AddPair(0x26, 0);
            }
        } else if (g_Battle->unk5755 == 1) {
            for (k = 6, f = &g_Battle->units[6]; k <= 11; f++, k++) {
                if (f->unk0 != -1) {
                    data_02256AD8[k].hp += ba1;
                    data_02256AD8[k].mp += ba2;
                }
            }
        } else {
            hp = &data_02256AD8[bs];
            hp->hp += ba1;
            hp->mp += ba2;
        }
        if (a3 != 0x80) {
            data_02256AD8[bs].status = a3;
        } else if (data_02256AD8[bs].status == 4 && ba1 < 0) {
            data_02256AD8[bs].status = 0xFF;
        }
        break;
    }
    case 17:
        v = *o->pc++;
        func_ov02_0224B470(g_Battle, v, *o->pc++);
        break;
    case 18:
        v = *o->pc++;
        func_ov02_0224B520(g_Battle, v, *o->pc++);
        break;
    case 19:
        g_Battle->unk7110 = 2;
        g_Battle->unk7111 = 0;
        break;
    case 20:
        g_Battle->unk7110 = 1;
        g_Battle->unk7111 = 0;
        break;
    case 21:
        v = *o->pc++;
        s = *o->pc++;
        a1 = *o->pc++;
        a2 = *o->pc++;
        a3 = *o->pc++;
        g_Battle->unk1B88[s] = v;
        bgs = g_Battle->layersA;
        bg = (BattleLayer *)((u8 *)bgs + s * sizeof(BattleLayer));
        func_ov02_02228CD0(v, bg);
        bg->unk218 = sub_0204a32c(s, -1, bg->out[1]);
        sz = sub_0207e2e4(((BattleLayer *)((u8 *)bgs + s * sizeof(BattleLayer)))->res[0], bg->out[0]);
        sub_0204cba0(a3 << 4, sz >> 1, bg->out[0]->unkC);
        prm.layer = s;
        prm.pal = bg->unk218;
        prm.unk4 = a3;
        prm.x0 = a1;
        prm.y0 = a2;
        prm.unkA = prm.unkC = 0;
        prm.x1 = bg->out[2]->w / 8;
        prm.y1 = bg->out[2]->h / 8;
        prm.data = &bg->out[2]->unkC;
        prm.w = bg->out[2]->w / 8;
        prm.h = bg->out[2]->h / 8;
        sub_0204a3a4(&prm);
        g_Battle->unk6FE0[s] = a3;
        break;
    case 22:
        v = *o->pc++;
        s = *o->pc++;
        a1 = *o->pc++;
        a2 = *o->pc++;
        a3 = *o->pc++;
        g_Battle->unk23FC[s] = v;
        bgs = g_Battle->layersB;
        bg = (BattleLayer *)((u8 *)bgs + s * sizeof(BattleLayer));
        func_ov02_02228CD0(v, bg);
        bg->unk218 = sub_0204a368(s, -1, bg->out[1]);
        sz = sub_0207e2e4(((BattleLayer *)((u8 *)bgs + s * sizeof(BattleLayer)))->res[0], bg->out[0]);
        sub_0204cbb4(a3 << 4, sz >> 1, bg->out[0]->unkC);
        prm.layer = s;
        prm.pal = bg->unk218;
        prm.unk4 = a3;
        prm.x0 = a1;
        prm.y0 = a2;
        prm.unkA = prm.unkC = 0;
        prm.x1 = bg->out[2]->w / 8;
        prm.y1 = bg->out[2]->h / 8;
        prm.data = &bg->out[2]->unkC;
        prm.w = bg->out[2]->w / 8;
        prm.h = bg->out[2]->h / 8;
        sub_0204a3d0(&prm);
        g_Battle->unk6FE4[s] = a3;
        break;
    case 23:
        o->pc++;
        s = *o->pc++;
        bg = &g_Battle->layersA[s];
        sub_0204a8e0(s, 0, 0, 0x20, 0x18, 0);
        sub_0204b934(s, bg->unk218);
        func_ov02_02228D14(bg);
        g_Battle->unk1B88[s] = 0xFF;
        g_Battle->unk6FE0[s] = 0xFF;
        g_Battle->unk6FE8[s] = 0xFF;
        break;
    case 24:
        o->pc++;
        s = *o->pc++;
        bg = &g_Battle->layersB[s];
        sub_0204a984(s, 0, 0, 0x20, 0x18, 0);
        sub_0204b99c(s, bg->unk218);
        func_ov02_02228D14(bg);
        g_Battle->unk23FC[s] = 0xFF;
        g_Battle->unk6FE4[s] = 0xFF;
        g_Battle->unk6FEC[s] = 0xFF;
        break;
    case 25:
    {
        s16 bv, bs, ba1, ba2, ba3;
        bv = *o->pc++;
        bs = *o->pc++;
        ba1 = *o->pc++;
        ba2 = *o->pc++;
        ba3 = *o->pc++;
        if (ba1 == -1 && ba2 == -1) {
            spr = sub_02058e64(sub_0205a34c(g_Battle->unk6C94));
            ba1 = spr->x.h.hi + 0x20;
            ba2 = spr->y.h.hi - 0x20;
        }
        sub_02058b9c(bv, ba1, ba2, ba3, 0, bs);
        sub_02058eb8(bs);
        break;
    }
    case 26:
        sub_02058dcc(*o->pc++);
        break;
    case 27:
        v = *o->pc++;
        sub_020590cc(v, *o->pc++);
        break;
    case 28:
        a1 = *o->pc++;
        a2 = *o->pc++;
        f = GetUnit(g_Battle->unk6C94);
        if (IsSpecies(f, 0x19F)) {
            a1 = 0x80;
            a2 = 0xBC;
        }
        sub_021fc7d0(sub_020306dc(f->core.species), a1, a2, 0, 0, 0, 0, 0, 0x40);
        sub_021fd8f4(0, 0x10, 0x40);
        break;
    case 29:
        a1 = *o->pc++;
        sub_021fc7d0(sub_020306dc(g_Battle->units[g_Battle->unk6C94].core.species), a1, *o->pc++, 0, 0, 0, 0, 0, 0x40);
        sub_021fd8f4(0, 0x10, 0x40);
        break;
    case 30:
        sub_021fd258(0, 0x40);
        break;
    case 31:
        v = *o->pc++;
        a1 = *o->pc++;
        a2 = *o->pc++;
        a3 = *o->pc++;
        s = *o->pc++;
        g_Battle->unk575A = sub_0204cd00(0xA00, 0x100, a2 | ((v << 10) | (a1 << 5)), a3, s);
        break;
    case 32:
        v = *o->pc++;
        a1 = *o->pc++;
        a2 = *o->pc++;
        a3 = *o->pc++;
        s = *o->pc++;
        g_Battle->unk575A = sub_0204cdb4(0xA00, 0x100, a2 | ((v << 10) | (a1 << 5)), a3, s);
        break;
    case 34:
        func_021FD994(0, *o->pc++, 1, 0x40);
        break;
    case 35:
        sub_021fd070(0);
        break;
    case 36:
        f = &g_Battle->units[6];
        single = g_Battle->unk5755 == 0;
        n = 0;
        k = 6;
        for (; k < 12; f++, k++) {
            if (f->unk0 != -1) {
                if (((BattleSlotInfo *)sub_02059750(f->unk0))->unk2 != 0) {
                    for (j = 0; j < 5; j++) {
                        if (f->unk1 == (0x10 >> j)) {
                            cnt = j;
                            break;
                        }
                    }
                    id = sub_020306dc(f->core.species);
                    if (id != 0xFFFF) {
                        sub_021fc7d0(id, -1, -1, n, n, cnt, g_Battle->unk5755, single, 0);
                        func_021FD994(n, 0, -1, 0);
                        sub_021fd8f4(n, 0x10, 0);
                    }
                }
                n = (u8)(n + 1);
            }
        }
        break;
    case 37:
    {
        s16 bs, ba1, ba2;
        bs = *o->pc++;
        ba1 = *o->pc++;
        ba2 = *o->pc++;
        sub_0204b62c(bs, ba1, ba2);
        g_Battle->bgPosMain[bs].x.h.hi = ba1;
        g_Battle->bgPosMain[bs].x.h.lo = 0;
        g_Battle->bgPosMain[bs].y.h.hi = ba2;
        g_Battle->bgPosMain[bs].y.h.lo = 0;
        break;
    }
    case 38:
    {
        s16 bs, ba1, ba2;
        bs = *o->pc++;
        ba1 = *o->pc++;
        ba2 = *o->pc++;
        sub_0204b64c(bs, ba1, ba2);
        g_Battle->bgPosSub[bs].x.h.hi = ba1;
        g_Battle->bgPosSub[bs].x.h.lo = 0;
        g_Battle->bgPosSub[bs].y.h.hi = ba2;
        g_Battle->bgPosSub[bs].y.h.lo = 0;
        break;
    }
    case 39:
        v = *o->pc++;
        a1 = *o->pc++;
        sub_02058f3c(v, a1, *o->pc++);
        break;
    case 40:
        s = *o->pc++;
        a1 = *o->pc++;
        a2 = *o->pc++;
        a3 = *o->pc++;
        v = *o->pc++;
        e12 = &g_Battle->bgAnimMain[s];
        e12->count = a3;
        e12->delay = v;
        e12->dx.h.hi = a1 / 256;
        e12->dx.h.lo = a1 % 256;
        e12->dy.h.hi = a2 / 256;
        e12->dy.h.lo = a2 % 256;
        break;
    case 41:
        s = *o->pc++;
        a1 = *o->pc++;
        a2 = *o->pc++;
        a3 = *o->pc++;
        v = *o->pc++;
        e12 = &g_Battle->bgAnimSub[s];
        e12->count = a3;
        e12->delay = v;
        e12->dx.h.hi = a1 / 256;
        e12->dx.h.lo = a1 % 256;
        e12->dy.h.hi = a2 / 256;
        e12->dy.h.lo = a2 % 256;
        break;
    case 42:
        v = *o->pc++;
        a1 = *o->pc++;
        a2 = *o->pc++;
        u = *o->pc++;
        u2 = *o->pc++;
        p78.h.hi = a1 / 256;
        p78.h.lo = a1 % 256;
        p74.h.hi = a2 / 256;
        p74.h.lo = a2 % 256;
        sub_02058f78(0, v, p78, p74, u, u2);
        break;
    case 43:
        v = *o->pc++;
        a1 = *o->pc++;
        a2 = *o->pc++;
        sub_02049d94(v, a1, a2, *o->pc++);
        break;
    case 44:
        v = *o->pc++;
        a1 = *o->pc++;
        a2 = *o->pc++;
        sub_02049e24(v, a1, a2, *o->pc++);
        break;
    case 45:
        v = *o->pc++;
        sub_02059024(v, *o->pc++);
        break;
    case 46:
        s = *o->pc++;
        v = *o->pc++;
        a1 = *o->pc++;
        a2 = *o->pc++;
        a3 = *o->pc++;
        g_Battle->unk6FE8[s] = sub_0204cca4(g_Battle->unk6FE0[s] << 4, 0x10, a2 | ((v << 10) | (a1 << 5)), a3, *o->pc++);
        break;
    case 47:
        s = *o->pc++;
        v = *o->pc++;
        a1 = *o->pc++;
        a2 = *o->pc++;
        a3 = *o->pc++;
        w = *o->pc++;
        u2 = a2 | ((v << 10) | (a1 << 5));
        u8v = g_Battle->unk6FE4[s];
        if (u8v != 0xFF && (u8v & 0x80)) {
            g_Battle->unk6FEC[s] = sub_0204cd00(((u8v & ~0x80) << 8) + 0x100, 0x100, u2, a3, w);
        } else {
            g_Battle->unk6FEC[s] = sub_0204cd00(u8v << 4, 0x10, u2, a3, w);
        }
        break;
    case 48:
        s = *o->pc++;
        v = *o->pc++;
        a1 = *o->pc++;
        a2 = *o->pc++;
        a3 = *o->pc++;
        g_Battle->unk6FE8[s] = sub_0204cd5c(g_Battle->unk6FE0[s] << 4, 0x10, a2 | ((v << 10) | (a1 << 5)), a3, *o->pc++);
        break;
    case 49:
        s = *o->pc++;
        v = *o->pc++;
        a1 = *o->pc++;
        a2 = *o->pc++;
        a3 = *o->pc++;
        w = *o->pc++;
        u2 = a2 | ((v << 10) | (a1 << 5));
        u8v = g_Battle->unk6FE4[s];
        if (u8v != 0xFF && (u8v & 0x80)) {
            g_Battle->unk6FEC[s] = sub_0204cdb4(((u8v & ~0x80) << 8) + 0x100, 0x100, u2, a3, w);
        } else {
            g_Battle->unk6FEC[s] = sub_0204cdb4(u8v << 4, 0x10, u2, a3, w);
        }
        break;
    case 50:
        v = *o->pc++;
        a1 = *o->pc++;
        if (v == 0) {
            t = sub_02028d40(0x20, a1);
            sub_0204cca4(0, 0x100, 0, 0, t);
            sub_0204cca4(0x900, 0x100, 0, 0, t);
            sub_0204cca4(0xA00, 0x800, 0, 0, t);
        } else {
            t = sub_02028d40(0x20, a1);
            sub_0204cca4(0, 0x100, 0x7FFF, 0, t);
            sub_0204cca4(0x900, 0x100, 0x7FFF, 0, t);
            sub_0204cca4(0xA00, 0x800, 0x7FFF, 0, t);
        }
        break;
    case 51:
        v = *o->pc++;
        a1 = *o->pc++;
        if (v == 0) {
            t = sub_02028d40(0x20, a1);
            sub_0204cd5c(0, 0x100, 0, 0, t);
            sub_0204cd5c(0x900, 0x100, 0, 0, t);
            sub_0204cd5c(0xA00, 0x800, 0, 0, t);
        } else {
            t = sub_02028d40(0x20, a1);
            sub_0204cd5c(0, 0x100, 0x7FFF, 0, t);
            sub_0204cd5c(0x900, 0x100, 0x7FFF, 0, t);
            sub_0204cd5c(0xA00, 0x800, 0x7FFF, 0, t);
        }
        break;
    case 52:
        v = *o->pc++;
        a1 = *o->pc++;
        if (v == 0) {
            t = sub_02028d40(0x20, a1);
            sub_0204cd00(0, 0x100, 0, 0, t);
            sub_0204cd00(0x900, 0x100, 0, 0, t);
            sub_0204cd00(0xA00, 0x800, 0, 0, t);
        } else {
            t = sub_02028d40(0x20, a1);
            sub_0204cd00(0, 0x100, 0x7FFF, 0, t);
            sub_0204cd00(0x900, 0x100, 0x7FFF, 0, t);
            sub_0204cd00(0xA00, 0x800, 0x7FFF, 0, t);
        }
        break;
    case 53:
        v = *o->pc++;
        a1 = *o->pc++;
        if (v == 0) {
            t = sub_02028d40(0x20, a1);
            sub_0204cdb4(0, 0x100, 0, 0, t);
            sub_0204cdb4(0x900, 0x100, 0, 0, t);
            sub_0204cdb4(0xA00, 0x800, 0, 0, t);
        } else {
            t = sub_02028d40(0x20, a1);
            sub_0204cdb4(0, 0x100, 0x7FFF, 0, t);
            sub_0204cdb4(0x900, 0x100, 0x7FFF, 0, t);
            sub_0204cdb4(0xA00, 0x800, 0x7FFF, 0, t);
        }
        break;
    case 54:
        func_ov02_0222B0F0();
        func_ov02_0222AD50(3, 2);
        sub_02049e24(0, 1, 2, 3);
        break;
    case 55:
        func_ov02_0222AD50(3, 0);
        break;
    case 56:
        func_ov02_0222B234();
        break;
    case 57:
        func_ov02_0222B454();
        for (i = 0, bg = g_Battle->bgMain; i < 4; bg++, i++) {
            func_ov02_02228D14(bg);
            if (i < 3) {
                sub_0204b99c(i, bg->unk218);
            }
        }
        break;
    case 60:
        sub_0204c1b4();
        break;
    case 61:
        sub_0204c1e4();
        break;
    case 62:
        sub_02049d40(*o->pc++);
        break;
    case 63:
        sub_02049ca0(*o->pc++);
        break;
    case 64:
        func_ov02_0222AD28(*o->pc++);
        break;
    case 65:
        u = *o->pc++;
        func_ov01_021FC26C(0, 0);
        func_ov01_021FF07C(u);
        break;
    case 66:
        v = *o->pc++;
        ret = 1;
        o->wait = v;
        break;
    case 67:
        for (i = 0, s8p = g_Battle->unk6F48; i < 6; s8p++, i++) {
            if (*s8p != -1) {
                break;
            }
        }
        if (i < 6) {
            ret = 1;
            o->pc--;
        }
        break;
    case 68:
        if (func_ov01_021FFA6C() == 0) {
            ret = 1;
            o->pc--;
            break;
        }
        sub_0204a8e0(0, 0, 0, 0x20, 0x20, 0);
        break;
    case 69:
        if (func_ov02_02250634() == 0) {
            ret = 1;
            o->pc--;
        }
        break;
    }
    brk:;
    } while (ret == 0);
    }
    func_ov02_022410B4();
    func_ov02_022410F8();
    func_ov02_022411F4();
    func_ov02_022414A0();
    func_ov02_02241604();
    func_ov02_02241674();
    func_ov02_02241738();
    func_ov02_022417B8();
    if (g_Battle->unk575A != 0xFF && sub_0204cf8c(g_Battle->unk575A) == 0) {
        sub_0204d044(g_Battle->unk575A);
        g_Battle->unk575A = 0xFF;
    }
    for (i = 0; i < 4; i++) {
        if (g_Battle->unk6FE8[i] != 0xFF && sub_0204cf78(g_Battle->unk6FE8[i]) == 0) {
            sub_0204d030(g_Battle->unk6FE8[i]);
            g_Battle->unk6FE8[i] = 0xFF;
        }
        if (g_Battle->unk6FEC[i] != 0xFF && sub_0204cf8c(g_Battle->unk6FEC[i]) == 0) {
            sub_0204d044(g_Battle->unk6FEC[i]);
            g_Battle->unk6FEC[i] = 0xFF;
        }
    }
    func_ov02_02241828();
    if (ret == 1) {
        return 0;
    }
    return ret == 2 ? 1 : 0;
}

/* 0x022410B4: close the battle message after its time */
void func_ov02_022410B4(void) {
    if (g_Battle->unk6C96 == 0) {
        return;
    }
    g_Battle->unk6C96--;
    if (g_Battle->unk6C96 != 0) {
        return;
    }
    func_ov02_0222CD38();
}

/* 0x022410F8: move the number sprites of each active slot up while the timer runs, then free them */
void func_ov02_022410F8(void) {
    s32 i;
    s32 j;
    u16 obj;
    BattleFx *fx = g_Battle->fx;
    for (i = 0; i < 12; i++, fx++) {
        if (fx->id != -1) {
            obj = fx->obj;
            j = 0;
            if (fx->timer != 0) {
                fx->timer--;
                fx->y.w -= fx->dir == 0 ? 0x8000 : 0x4000;
                for (; j < 5; obj++, j++) {
                    Sprite *o = sub_02058e64(obj);
                    if (o == NULL) {
                        break;
                    }
                    /* (u16): the ROM loads both unsigned (ldrh, +0x70, +0x74) and extends them for the call */
                    sub_02058f3c(obj, (u16)o->x.h.hi, (u16)fx->y.h.hi);
                }
            } else {
                for (; j < 5; obj++, j++) {
                    if (sub_02058e64(obj) == NULL) {
                        break;
                    }
                    sub_02058dcc(obj);
                }
                fx->id = -1;
            }
        }
    }
}

/* 0x022411F4: shake the sprites of the units that are hit */
void func_ov02_022411F4(void) {
    Split32 a1;
    u16 obj;
    Split32 b1;
    s8 u;
    BOOL flag;
    BattleShake *e;
    s32 j;
    s32 k;
    EnemyPic *tgt;
    s32 i;
    Split32 b3;
    s8 roll;
    Split32 a3;

    flag = 0;
    i = 0;
    e = g_Battle->shakes;
    do {
        if (e->id != -1) {
            u = (s8)(e->id & ~0x80);
            if (u <= 5) {
                obj = sub_0205a34c(u);
            } else {
                obj = u + 0x8A;
                j = 0;
                k = 6;
                {
                    s8 *q = &g_Battle->units[6].unk0;
                    do {
                        if (*q != -1) {
                            if (*q == u) {
                                tgt = func_021FD930(j, 0);
                                break;
                            }
                            j = (u8)(j + 1);
                        }
                        k++;
                        q += sizeof(BattleUnit);
                    } while (k <= 11);
                }
            }
            e->timer--;
            if (e->timer & 1) {
                if (u <= 5) {
                    s8 r;
                    do {
                        r = sub_020820cc(4);
                    } while (e->unk18 == r);
                    b1.w = 0;
                    a1.w = 0;
                    a1.h.hi = r;
                    e->unk2[0] = r;
                    sub_0205a134(0, u, a1, b1, 1, 0);
                } else {
                    if (!flag) {
                        do {
                            roll = sub_020820cc(4);
                        } while (e->unk18 == roll);
                        if (g_Battle->unk5755 == 1) {
                            flag = 1;
                        }
                    }
                    e->unk18 = roll;
                    b3.w = 0;
                    a3.w = 0;
                    if (tgt != NULL) {
                        tgt->x.h.hi += roll;
                    }
                    if ((e->id & 0x80) == 0) {
                        a3.h.hi = roll;
                        sub_02058f78(0, obj, a3, b3, 1, 0);
                        sub_0205a134(0, u, a3, b3, 1, 0);
                    }
                }
            } else {
                if (u <= 5) {
                    sub_02059e9c(u, (u16)e->x.h.hi, (u16)e->y.h.hi);
                } else {
                    if (tgt != NULL) {
                        tgt->x.w = e->unk1C;
                        tgt->y.w = e->unk20;
                    }
                    if ((e->id & 0x80) == 0) {
                        sub_02058f3c(obj, (u16)e->objX.h.hi, (u16)e->objY.h.hi);
                        sub_0205a34c(u);
                        sub_02059e9c(u, (u16)e->x.h.hi, (u16)e->y.h.hi);
                    }
                }
            }
            if (e->timer == 0) {
                e->id = -1;
            }
        }
        i++;
        e++;
    } while (i < 12);
}

/* 0x022414A0: flash the palettes of the enemies that are hit */
void func_ov02_022414A0(void) {
    s32 i;
    BattleFlash *p = g_Battle->flash;
    for (i = 0; i < 12; i++, p++) {
        if (p->id != -1) {
            p->timer--;
            if (p->id > 5) {
                u16 pal;
                EnemyPic *e;
                pal = ((Sprite *)sub_02058e64(p->id + 0x8A))->unk10 * 0x100 + 0xA00;
                sub_020075bc(sub_0204d86c(pal), sub_0204d82c(pal), 0x200);
                sub_0204ca6c(p->unk2, 0x100, (p->timer & 3) * 3, sub_0204d82c(pal));
                e = func_021FD930(p->id - 6, 0);
                if (e == NULL) {
                    pal = 0xA00;
                } else {
                    pal = e->unk38 * 0x100 + 0xA00;
                }
                sub_020075bc(sub_0204d85c(pal), sub_0204d81c(pal), 0x200);
                sub_0204ca6c(p->unk2, 0x100, (p->timer & 3) * 3, sub_0204d81c(pal));
                sub_0204c1fc();
                sub_0204c214();
            }
            if (p->timer == 0) {
                p->id = -1;
            }
        }
    }
}

/* 0x02241604 */
void func_ov02_02241604(void) {
    s32 i;
    s8 *p = g_Battle->unk6F48;
    for (i = 0; i < 6; i++, p++) {
        if (*p != -1 && func_021FED14(*p, 0) == 1) {
            func_021FD994(*p, 0, -1, 0);
            *p = -1;
        }
    }
}

/* 0x02241674 */
void func_ov02_02241674(void) {
    Split32 x;
    Split32 y;
    Split32 dx;
    Split32 dy;
    if (g_Battle->unk6FF8 == 0) {
        return;
    }
    x.w = data_ov02_0218A870.unk0.w + g_Battle->unk6FF0;
    y.w = data_ov02_0218A870.unk8.w + g_Battle->unk6FF4;
    if (x.h.hi < 0 || g_Battle->unk4860 < x.h.hi) {
        dx.w = 0;
    } else {
        dx.w = g_Battle->unk6FF0;
    }
    if (y.h.hi < 0 || g_Battle->unk4862 < y.h.hi) {
        dy.w = 0;
    } else {
        dy.w = g_Battle->unk6FF4;
    }
    func_ov02_022516DC(dx, dy);
    g_Battle->unk6FF8--;
}

/* 0x02241738 */
void func_ov02_02241738(void) {
    s32 i;
    BattleSlot4 *p = g_Battle->unk6F4E;
    for (i = 0; i < 6; i++, p++) {
        if (p->id != -1 && p->timer != 0) {
            if (--p->timer == 0) {
                sub_0204d030(p->unk1);
                sub_021fd258(p->id, 0);
                sub_02058f10(p->id + 0x90);
                p->id = -1;
            }
        }
    }
}

/* 0x022417B8 */
void func_ov02_022417B8(void) {
    s32 i;
    BattleSlot4 *p = g_Battle->unk6F66;
    for (i = 0; i < 6; i++, p++) {
        if (p->id != -1 && sub_0204cf78(p->unk1) == 0) {
            sub_0204d030(g_Battle->unk575A);
            sub_02058eb8(p->id + 0x90);
            p->id = -1;
        }
    }
}

/* 0x02241828: run the BG scroll animations (4 main + 4 sub BGs) and apply the positions. */
void func_ov02_02241828(void) {
    s32 i;
    BgScrollAnim *anim;
    anim = g_Battle->bgAnimMain;
    for (i = 0; i < 4; i++, anim++) {
        if (anim->count > 0) {
            if (anim->delay > 0) {
                anim->delay--;
            } else {
                g_Battle->bgPosMain[i].x.w += anim->dx.w;
                g_Battle->bgPosMain[i].y.w += anim->dy.w;
                anim->count--;
            }
            sub_0204b62c(i, g_Battle->bgPosMain[i].x.h.hi, g_Battle->bgPosMain[i].y.h.hi);
        }
    }
    anim = g_Battle->bgAnimSub;
    for (i = 0; i < 4; i++, anim++) {
        if (anim->count > 0) {
            if (anim->delay > 0) {
                anim->delay--;
            } else {
                g_Battle->bgPosSub[i].x.w += anim->dx.w;
                g_Battle->bgPosSub[i].y.w += anim->dy.w;
                anim->count--;
            }
            sub_0204b64c(i, g_Battle->bgPosSub[i].x.h.hi, g_Battle->bgPosSub[i].y.h.hi);
        }
    }
}

/* 0x02241980: is the battle over? mode 0 also stores who has won (unk703D) */
BOOL func_ov02_02241980(s32 mode) {
    Battle *b = g_Battle;
    s32 idx;
    s32 i;
    BattleUnit *q;
    u8 cnt;
    BattleUnit *p;
    s32 j;
    u8 cnt2;

    idx = b->res.unit;
    if (idx <= 5) {
        if (b->res.move == 0xFFFF && b->res.hits[0][0].result == 7) {
            if (mode == 0) {
                b->unk703D = 2;
            }
            return 1;
        }
    }
    if (idx >= 6 && b->res.move == 0xFFFF) {
        b->units[idx].unk0 = -1;
        b = g_Battle;
        i = 6;
        p = &b->units[6];
        do {
            if (p->unk0 != -1) {
                break;
            }
            i++;
            p++;
        } while (i <= 11);
        if (i == 12) {
            if (mode == 0) {
                b->unk703D = 0;
            }
            return 1;
        }
    }
    cnt = 0;
    p = &b->units[0];
    i = 0;
    do {
        if (p->unk0 != -1 && p->core.hp > 0) {
            cnt++;
        }
        i++;
        p++;
    } while (i <= 5);
    if (cnt == 0) {
        if (mode == 0) {
            b->unk703D = 1;
            if (BFlag(0x40)) {
                g_Battle->unk74CA = sub_02034134(0);
                g_Battle->unk74CC = sub_02034164(1);
                g_Battle->unk74C8 = 1;
            }
        }
        return 1;
    }
    q = &b->units[6];
    cnt2 = 0;
    j = 6;
    do {
        if (q->unk0 != -1 && q->core.hp > 0) {
            cnt2++;
        }
        j++;
        q++;
    } while (j <= 11);
    if (cnt2 == 0) {
    if (mode == 0) {
        b->unk703D = 0;
        if (BFlag(0x40)) {
            g_Battle->unk74CA = sub_02034134(1);
            g_Battle->unk74CC = sub_02034164(0);
            g_Battle->unk74C8 = 0;
        }
    }
    return 1;
    }
    return 0;
}

/* 0x02241BD4: TRUE when none of the 3 units listed at battle+0x386C is present and alive. */
BOOL func_ov02_02241BD4(void) {
    BattleUnit *units = g_Battle->units;
    s32 i;
    for (i = 0; i < 3; i++) {
        s32 idx = g_Battle->unk386C[i];
        if (idx != -1) {
            if (units[idx].unk0 != -1 && units[idx].core.hp > 0) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

/* 0x02241C44: change of the formation at the start of a turn (step in unk1D), called by 02227EC0 */
void func_ov02_02241C44(BattleTask *w)
{
    static Quad16 data_0225456C[2] = {
        { 208, 12, 256, 31 }, { 208, 36, 256, 55 },
    };
    u8 result;
    s32 i;
    s32 j;
    u8 x;
    u8 y;
    u16 r;

    Split32 p;
    Split32 q;
    Split32 n13;
    Split32 n7;
    Split32 n6;
    Split32 e5;
    Split32 zz5;
    Split32 a5;
    Split32 z3;
    Split32 m13;
    Split32 m7;
    Split32 d5;
    Split32 z5;
    Split32 t3;

    switch (w->unk1D) {
    case 0:
        g_Battle->unk686C = 0xC;
        w->unk1D = 1;
        g_Battle->unk6897 = 0;
        sub_02058b9c(0x16, 0x100, 0x20, 0xD, 0, 0x24);
        data_02256AC0 = 0;
    case 1:
        if (g_Battle->unk686C > 0) {
            g_Battle->unk686C--;
            break;
        }
        func_ov02_0222CBD0(0x13, 0);
        sub_02049d94(0, 1, 2, 3);
        func_ov01_021FECB8(3, 0);
        g_Battle->unk686C = 0x78;
        sub_0207bb6c(0x24, 0xE);
        w->unk1D = 2;
    case 2:
        if (g_Battle->unk686C > 0) {
            g_Battle->unk686C--;
            break;
        }
        func_ov02_0222CD38();
        {
            Battle *b = g_Battle;
            s32 idx = b->unk386C[0];
            for (i = 0; i < 5; i++) {
                if (b->units[idx].unk1 & (0x10 >> i)) {
                    b->unk7040 = i;
                    g_Battle->unk703E = idx;
                    break;
                }
            }
        }
        g_Battle->unk703F = g_Battle->unk386C[3];
        g_Battle->unk7041 = 0;
        sub_02049d94(0, 1, 2, 3);
        func_ov01_021FECB8(3, 0);
        func_ov02_0222AD84(1, 0x32, 0xA, 0xC);
        g_Battle->unk48A1 = 1;
        g_Battle->unk48A2 = 6;
        g_Battle->unk48A3 = 0;
        g_Battle->unk686C = 0x10;
        w->unk1D = 3;
        break;
    case 3:
        if (g_Battle->unk686C > 0) {
            g_Battle->unk686C--;
            if (g_Battle->unk686C == 0) {
                BattleUnit *u = &g_Battle->units[g_Battle->unk703E];
                func_ov02_0223A988();
                func_ov02_0223A768(0, u->unk1);
            }
            break;
        }
        {
            x = 0;
            result = 0;
            y = g_Battle->unk7040;
            if (g_Battle->unk7041 == 1 && (sub_02055d70(data_0225456C, 1) >> 8) != 0xFF) {
                result = 4;
                g_Battle->unk6897 = 1;
            }
            r = sub_02055d70(data_02254698, 5);

            if ((r >> 8) != 0xFF) {
                for (i = 0; i < 3; i++) {
                    s32 idx = g_Battle->unk386C[i];
                    if (idx != -1) {
                        BattleUnit *u = &g_Battle->units[idx];
                        if (u->unk0 != -1 && (u->unk1 & (0x10 >> (r >> 8)))) {
                            g_Battle->unk703E = idx;
                            result = 1;
                            break;
                        }
                    }
                }
                g_Battle->unk6897 = 1;
            } else {

                if ((r & 0xFF) != 0xFF) {
                    for (i = 0; i < 3; i++) {
                        s32 idx = g_Battle->unk386C[i];
                        if (idx != -1) {
                            BattleUnit *u = &g_Battle->units[idx];
                            if (u->unk0 != -1 && (u->unk1 & (0x10 >> (r & 0xFF))) && g_Battle->unk703E != idx) {
                                g_Battle->unk703E = idx;
                                g_Battle->unk6897 = 1;
                                x = 1;
                                y = r & 0xFF;
                                break;
                            }
                        }
                    }
                    g_Battle->unk6897 = 1;
                }
            }
            if (sub_02080abc() & 0x201) {
                result = 1;
            } else if (g_Battle->unk7041 == 1 && (sub_02080abc() & 0x400)) {
                result = 4;
            } else if ((sub_02080aec() & 0x20) || (sub_02080aec() & 0x10)) {
                for (i = 0; i < 5; i++) {
                    if (sub_02080aec() & 0x20) {
                        if (y == 0) {
                            y = 5;
                        }
                        y = y - 1;
                    } else if (sub_02080aec() & 0x10) {
                        y = y + 1;
                        if (y >= 5) {
                            y = 0;
                        }
                    }
                    for (j = 0; j < 3; j++) {
                        s32 idx = g_Battle->unk386C[j];
                        if (idx != -1) {
                            BattleUnit *u = &g_Battle->units[idx];
                            if (u->unk0 != -1 && (u->unk1 & (0x10 >> y))) {
                                g_Battle->unk7040 = y;
                                x = 1;
                                g_Battle->unk703E = idx;
                                break;
                            }
                        }
                    }
                    if (x == 1) {
                        break;
                    }
                }
            }
            if (result == 1) {
                data_02256AC0 = y;
                Battle_AddPair(1, 0);
                func_ov02_0223A988();
                func_ov02_0223A768(0, g_Battle->units[g_Battle->unk703E].unk1);
                q.w = 0;
                p.w = 0;
                if (g_Battle->unk7041 == 1) {
                    p.h.hi = 8;
                    sub_02058f78(0, 0x24, p, q, 8, 0xC);
                }
                sub_02058b9c(0x12, 0x100, 0x38, 0xD, 0, 0x25);
                sub_02058eb8(0x25);
                p.h.lo = 0;
                p.h.hi = -8;
                sub_02058f78(0, 0x25, p, q, 8, 0xC);
                w->unk1D = 4;
            } else if (result == 4) {
                Sprite *s;
                Battle_AddPair(1, 0);
                func_ov02_0223A988();
                s = sub_02058e64(0x24);
                sub_02058f3c(0x24, s->x.h.hi - 0x10, s->y.h.hi);
                t3.w = 0;
                t3.h.hi = 8;
                z3.w = 0;
                sub_02058f78(0, 0x24, t3, z3, 0xA, 0xC);
                g_Battle->unk686C = 0xA;
                g_Battle->unk6870 = 0x24;
                g_Battle->unk6875 = 0xC;
                w->unk1F = 8;
                w->unk1D = 0xE;
            } else if (x == 1) {
                Battle_AddPair(0, 0);
                func_ov02_0223A988();
                func_ov02_0223A768(0, g_Battle->units[g_Battle->unk703E].unk1);
            }
        }
        break;
    case 4:
        {
            BattleUnit *u = &g_Battle->units[g_Battle->unk703F];
            func_ov02_0223A988();
            func_ov02_0223A768(g_Battle->units[g_Battle->unk703F].unk1, g_Battle->units[g_Battle->unk703E].unk1);
            for (i = 0; i < 5; i++) {
                if (u->unk1 & (0x10 >> i)) {
                    g_Battle->unk7040 = i;
                    break;
                }
            }
        }
        w->unk1D = 5;
    case 5:
        {
            y = 0;
            result = 0;
            x = g_Battle->unk7040;
            if ((sub_02055d70(&data_0225456C[1], 1) >> 8) != 0xFF) {
                result = 2;
                g_Battle->unk6897 = 1;
            }
            r = sub_02055d70(&data_022546C0[2], 3);

            if ((r >> 8) != 0xFF) {
                for (i = 3; i < 6; i++) {
                    s32 idx = g_Battle->unk386C[i];
                    if (idx != -1) {
                        BattleUnit *u = &g_Battle->units[idx];
                        if (u->unk0 != -1 && (u->unk1 & (0x10 >> ((r >> 8) + 2)))) {
                            g_Battle->unk703F = idx;
                            x = (r >> 8) + 2;
                            g_Battle->unk7040 = x;
                            result = 1;
                            break;
                        }
                    }
                }
                g_Battle->unk6897 = 1;
            } else {

                if ((r & 0xFF) != 0xFF) {
                    for (i = 3; i < 6; i++) {
                        s32 idx = g_Battle->unk386C[i];
                        if (idx != -1) {
                            BattleUnit *u = &g_Battle->units[idx];
                            if (u->unk0 != -1 && (u->unk1 & (0x10 >> ((r & 0xFF) + 2))) && g_Battle->unk703F != idx) {
                                g_Battle->unk703F = idx;
                                x = (r & 0xFF) + 2;
                                g_Battle->unk7040 = x;
                                y = 1;
                                break;
                            }
                        }
                    }
                    g_Battle->unk6897 = 1;
                }
            }
            if (sub_02080abc() & 0x201) {
                result = 1;
            } else if (sub_02080abc() & 2) {
                result = 2;
            } else if ((sub_02080aec() & 0x20) || (sub_02080aec() & 0x10)) {
                for (i = 0; i < 5; i++) {
                    if (sub_02080aec() & 0x20) {
                        if (x == 0) {
                            x = 5;
                        }
                        x = x - 1;
                    } else if (sub_02080aec() & 0x10) {
                        x = x + 1;
                        if (x >= 5) {
                            x = 0;
                        }
                    }
                    for (j = 3; j < 6; j++) {
                        s32 idx = g_Battle->unk386C[j];
                        if (idx != -1) {
                            BattleUnit *u = &g_Battle->units[idx];
                            if (u->unk0 != -1 && (u->unk1 & (0x10 >> x))) {
                                g_Battle->unk7040 = x;
                                y = 1;
                                g_Battle->unk703F = idx;
                                break;
                            }
                        }
                    }
                    if (y == 1) {
                        break;
                    }
                }
            }
            if (result == 1) {
                if (g_Battle->units[g_Battle->unk703F].core.hp <= 0 && g_Battle->units[g_Battle->unk703E].core.hp <= 0) {
                    Battle_AddPair(4, 0);
                    result = 0;
                }
            }
            if (result == 1) {
                Battle_AddPair(1, 0);
                func_ov02_0223A988();
                func_ov02_0223A768(g_Battle->units[g_Battle->unk703F].unk1, g_Battle->units[g_Battle->unk703E].unk1);
                a5.w = 0;
                a5.h.hi = 4;
                z5.w = 0;
                sub_0205a134(0, g_Battle->unk703E, z5, a5, 0x10, 0);
                a5.h.hi = -4;
                sub_0205a134(0, g_Battle->unk703F, z5, a5, 0x10, 0);
                z5.h.lo = 0;
                z5.h.hi = 8;
                zz5.w = 0;
                sub_02058f78(1, 0x25, z5, zz5, 8, 0xC);
                w->unk1D = 6;
            } else if (result == 2) {
                Sprite *s;
                Battle_AddPair(3, 0);
                func_ov02_0223A988();
                func_ov02_0223A768(0, g_Battle->units[g_Battle->unk703E].unk1);
                e5.w = 0;
                d5.w = 0;
                s = sub_02058e64(0x25);
                sub_02058f3c(0x25, s->x.h.hi - 0x10, s->y.h.hi);
                d5.h.hi = 8;
                sub_02058f78(1, 0x25, d5, e5, 0xA, 0xC);
                g_Battle->unk686C = 0xA;
                g_Battle->unk6870 = 0x25;
                g_Battle->unk6875 = 0xC;
                w->unk1F = 0xD;
                w->unk1D = 0xE;
            } else if (y == 1) {
                Battle_AddPair(0, 0);
                func_ov02_0223A988();
                func_ov02_0223A768(g_Battle->units[g_Battle->unk703F].unk1, g_Battle->units[g_Battle->unk703E].unk1);
            }
        }
        break;
    case 6:
        if (sub_0205a1a8(g_Battle->unk703E) == 1) {
            u8 a;
            u8 b;
            s32 j;
            s32 d;
            {
                Battle *battle = g_Battle;
                s32 idx = battle->unk703E;
                for (i = 0; i < 5; i++) {
                    if (battle->units[idx].unk1 & (0x10 >> i)) {
                        a = i;
                        break;
                    }
                }
            }
            {
                Battle *battle = g_Battle;
                s32 idx = battle->unk703F;
                for (j = 0; j < 5; j++) {
                    if (battle->units[idx].unk1 & (0x10 >> j)) {
                        b = j;
                        break;
                    }
                }
            }
            if (a != b) {
                p.h.hi = (b < a) ? -4 : 4;
                p.h.lo = 0;
                n6.w = 0;
                d = data_022546E8[b].x;
                d -= data_022546E8[a].x;
                if (d < 0) {
                    d = -d;
                }
                sub_0205a134(0, g_Battle->unk703E, p, n6, d / 4, 0);
                p.h.hi *= -1;
                d = data_022546E8[b].x;
                d -= data_022546E8[a].x;
                if (d < 0) {
                    d = -d;
                }
                sub_0205a134(0, g_Battle->unk703F, p, n6, d / 4, 0);
            }
            w->unk1D = 7;
        }
        break;
    case 7:
        if (sub_0205a1a8(g_Battle->unk703E) == 1) {
            s8 k;
            s32 j;
            for (i = 0; i < 3; i++) {
                if (g_Battle->unk703E == g_Battle->unk386C[i]) {
                    k = i;
                    break;
                }
            }
            for (j = 3; j < 6; j++) {
                if (g_Battle->unk703F == g_Battle->unk386C[j]) {
                    s8 t;
                    u8 m;
                    t = g_Battle->unk386C[j];
                    g_Battle->unk386C[j] = g_Battle->unk386C[k];
                    g_Battle->unk386C[k] = t;
                    m = g_Battle->units[t].unk1;
                    g_Battle->units[t].unk1 = g_Battle->units[g_Battle->unk703E].unk1;
                    g_Battle->units[g_Battle->unk703E].unk1 = m;
                    break;
                }
            }
            {
                s8 a = g_Battle->unk703E;
                s8 b = g_Battle->unk703F;
                g_Battle->unk703E = b;
                g_Battle->unk703F = a;
            }
            {
                Battle *bb = g_Battle;
                for (i = 0; i < 5; i++) {
                    if (bb->units[bb->unk703E].unk1 & (0x10 >> i)) {
                        bb->unk7040 = i;
                        break;
                    }
                }
            }
            {
                for (i = 0; i <= 2; i++) {
                    s32 idx = g_Battle->unk386C[i];
                    if (idx != -1 && g_Battle->units[idx].core.hp > 0) {
                        break;
                    }
                }
                if (i > 2) {
                    g_Battle->unk7041 = 0;
                } else {
                    m7.w = 0;
                    n7.w = 0;
                    m7.h.hi = -8;
                    sub_02058eb8(0x24);
                    sub_02058f78(0, 0x24, m7, n7, 8, 0);
                    g_Battle->unk7041 = 1;
                }
            }
            func_ov02_0223A988();
            func_ov02_0223A768(0, g_Battle->units[g_Battle->unk703E].unk1);
            g_Battle->unk686C = 8;
            w->unk1D = 3;
        }
        break;
    case 8:
        if (g_Battle->unk686C > 0) {
            g_Battle->unk686C--;
            break;
        }
        sub_0204e89c(sub_0205adf0(5), 0, -1, 0xD);
        {
            FadeSlot *f = g_Battle->fades;
            FadeConfig *src = data_022549D0;
            FadeConfig c;
            for (i = 0; i < 2; i++) {
                u16 *g;
                c.f0 = src->f0;
                c.f4 = src->f4;
                c.f8 = src->f8;
                c.fc = src->fc;
                c.f10 = src->f10;
                c.f14 = src->f14;
                c.f18 = src->f18;
                c.f1c = src->f1c;
                c.f20 = src->f20;
                c.f22 = src->f22;
                c.f24 = src->f24;
                c.f26 = src->f26;
                c.f28 = src->f28;
                c.f2c = src->f2c;
                f->id = sub_0204f510(&c);
                g = sub_0204fbdc(f->id);
                f++;
                *g &= ~0xC000;
                src++;
            }
        }
        w->unk1D = 9;
        break;
    case 9:
        {
            FadeSlot *f = g_Battle->fades;
            for (i = 0; i < 2; i++) {
                GfxObj *g;
                f->mode = 1;
                f->count = 0xA;
                g = sub_0204fbdc(f->id);
                sub_0205045c(g->unk20, g->x, g->y, 0, 0);
                sub_0204ff40(f->id);
                f++;
            }
        }
        w->unk1D = 0xA;
        break;
    case 10:
        if (func_ov02_0223AC8C() != 0) {
            g_Battle->unk6C88 = sub_0202a7c4(0, 1, func_ov02_0223ADE8);
            sub_0202b93c(data_022549D0[0].f4 << 3, data_022549D0[0].f8 << 3, data_022549D0[0].f18 << 3,
                          data_022549D0[0].f1c << 3, 0, g_Battle->unk6C88);
            sub_0202b93c(data_022549D0[1].f4 << 3, data_022549D0[1].f8 << 3, data_022549D0[1].f18 << 3,
                          data_022549D0[1].f1c << 3, 0, g_Battle->unk6C88);
            g_Battle->unk6C93 = 1;
            sub_0202b7fc(g_Battle->unk6C93, g_Battle->unk6C88);
            sub_0204ff5c(g_Battle->fades[1].id, 0, data_02254650[3], 0, 0);
            sub_0204ff40(g_Battle->fades[1].id);
            w->unk1D = 0xB;
            g_Battle->unk6C92 = 0;
        }
        break;
    case 11:
        if (g_Battle->unk6C92 != 0) {
            sub_0202b404(g_Battle->unk6C88);
            {
                FadeSlot *f = g_Battle->fades;
                for (i = 0; i < 2; i++) {
                    GfxObj *g;
                    f->mode = 2;
                    f->count = 0xA;
                    g = sub_0204fbdc(f->id);
                    sub_0205045c(g->unk20, g->x, g->y, 0, 100);
                    sub_0204ff40(f->id);
                    f++;
                }
            }
            w->unk1D = 0xC;
        }
        break;
    case 12:
        if (func_ov02_0223AC8C() != 0) {
            u8 v;
            sub_0204f99c(g_Battle->fades[0].id);
            sub_0204f99c(g_Battle->fades[1].id);
            sub_0204f384(0);
            v = g_Battle->unk6C92;
            if (v == 1) {
                result = 1;
            }
            if (v == 2) {
                result = 2;
            }
            if (result == 1) {
                g_Battle->unk48A1 = 2;
                g_Battle->unk48A2 = 6;
                g_Battle->unk7110 = 1;
                g_Battle->unk7111 = 0;
                func_ov02_0222F240();
                func_ov02_0222EE58();
                g_Battle->unk686C = 0x10;
                w->unk1D = 0xF;
            } else if (result == 2) {
                func_ov02_0223A988();
                func_ov02_0223A768(0, g_Battle->units[g_Battle->unk703E].unk1);
                g_Battle->unk686C = 0;
                w->unk1D = 0xD;
            }
        }
        break;
    case 13:
        if (g_Battle->unk686C > 0) {
            g_Battle->unk686C--;
            break;
        }
        if (g_Battle->unk7041 == 1) {
            m13.w = 0;
            m13.h.hi = -8;
            n13.w = 0;
            sub_02058f78(0, 0x24, m13, n13, 8, 0);
            g_Battle->unk686C = 8;
        }
        g_Battle->unk7040 = data_02256AC0;
        w->unk1D = 3;
        break;
    case 14:
        if (g_Battle->unk6875 != 0) {
            g_Battle->unk6875--;
            if (g_Battle->unk6875 % 3 == 0) {
                g_Battle->unk6874++;
                sub_02058ffc(g_Battle->unk6870, 0xE, 0);
                if (g_Battle->unk6874 & 1) {
                    sub_0204c8ac(0x9E0, 0x10, 0xF);
                } else {
                    sub_0204c8ac(0x9E0, 0x10, 0);
                }
                sub_0204c1fc();
            }
            if (g_Battle->unk6875 == 0) {
                sub_02058ffc(g_Battle->unk6870, 0xD, 0);
                w->unk1D = w->unk1F;
            }
        }
        break;
    case 15:
        if (g_Battle->unk686C > 0) {
            g_Battle->unk686C--;
            break;
        }
        if (g_Battle->unk7110 == 0) {
            sub_02049d94(1, 2, 0, 3);
            func_ov01_021FECB8(2, 0);
            sub_02058dcc(0x24);
            func_ov02_0222AE50();
            w->unk1C = 0xF;
            w->unk1D = 0;
        }
        break;
    }
    if (g_Battle->unk6897 == 1) {
        func_ov02_02251444();
        g_Battle->unk6897 = 2;
    } else if (g_Battle->unk6897 == 2) {
        func_ov02_02251458();
        g_Battle->unk6897 = 0;
    }
}

/* the turn list is a ring of 200 entries */
static inline u8 NextTurn(u8 turn)
{
    turn++;
    if (turn >= 200) {
        turn = 0;
    }
    return turn;
}

/* 0x02243538: next turn: moves the cards of the turn order up and fills in the units that act after them */
void func_ov02_02243538(BattleTask *work)
{
    Split32 x0;
    Split32 y0;
    Split32 y1;
    Split32 q;
    Split32 b;
    Split32 x1;
    Split32 p;
    Split32 a;
    s16 x;
    s16 y;
    Battle *battle;
    BattleUnit *f;
    s8 idx;
    s8 cur;
    u8 t;
    s32 i;
    u8 cnt;
    s32 j;
    u8 start;
    u16 w;
    BOOL skip;
    u16 ofs;
    u8 n;
    s32 sp;

    switch (work->unk1D) {
    case 0:
        x0.w = y0.w = 0;
        y0.h.hi = 4;
        y = data_02256D88[0].pt[0].y.h.hi;
        w = sub_02028d40(data_022544E0[0] - y, y0.h.hi);
        func_ov02_0222E1E0(0, g_Battle->unk710C, x0, y0, w, 0);
        work->unk1D = 3;
        break;

    case 3:
        if (func_ov02_0222E248(0) != 1) {
            return;
        }
        start = work->turnHead;
        t = NextTurn(start);
        for (i = 0; i < 200; i++) {
            idx = g_Battle->turns[t].unit;
            for (j = 3; j < 6; j++) {
                if (idx == g_Battle->unk386C[j]) {
                    break;
                }
            }
            if (j < 6 || (g_Battle->units[idx].core.hp <= 0 && g_Battle->units[idx].core.maxHp > 0)) {
                t = NextTurn(t);
            } else {
                BattleUnit0_SetByte1(idx);
                func_ov02_0222D774(0, -0x10);
                a.w = 0;
                b.w = 0x80000;
                func_ov02_0222E15C(2, a, b, 0x16, 0);
                sub_02058b9c(0x26, -0x60, 0xc0, 0xf, 0, 0x1d);
                sub_02058eb8(0x1d);
                p.w = 0x80000;
                q.w = 0;
                sub_02058f78(0, 0x1d, p, q, 0xc, 0);
                Battle_AddPair(0xe, 0);
                Battle_AddPair(0x2c, 0x14);
                g_Battle->unk7042 = -1;
                work->turnHead = t;
                break;
            }
        }
        if (t < start) {
            n = t + 200 - start;
        } else {
            n = t - start;
        }
        for (i = 0; i < n; i++) {
            func_ov02_0222AA58(&g_Battle->turns[start]);
            start = NextTurn(start);
        }
        t++;
        if (t >= 200) {
            t = 0;
        }
        i = 4;
        do {
            func_ov02_0222E108(i);
            i--;
        } while (i >= 0);
        cnt = 0;
        ofs = 1;
        for (i = 0; i < 200; i++) {
            battle = g_Battle;
            for (j = 3; j < 6; j++) {
                if (g_Battle->turns[t].unit == g_Battle->unk386C[j]) {
                    break;
                }
            }
            if (j >= 6 && (g_Battle->units[g_Battle->turns[t].unit].core.hp > 0 ||
                           g_Battle->units[g_Battle->turns[t].unit].core.maxHp < 0)) {
                skip = 0;
                if (battle->unk5755 == 1) {
                    sp = sub_02055d18(g_Battle->units[g_Battle->turns[t].unit].core.species);
                    battle = g_Battle;
                    f = &battle->units[6];
                    j = 6;
                    do {
                        if (f->unk0 != -1 && f->core.species == sp) {
                            if (f->core.hp <= 0) {
                                skip = 1;
                            }
                            break;
                        }
                        j++;
                        f++;
                    } while (j <= 11);
                }
                if (!skip) {
                    x = data_022545DC[cnt].x;
                    y = data_022545DC[cnt].y;
                    func_ov02_0222D58C(cnt, battle->turns[t].unit);
                    func_ov02_0222DCE0(cnt, x, y);
                    y1.w = 0;
                    x1.w = 0;
                    y1.h.hi = 4;
                    w = sub_02028d40(data_022544E0[cnt + 1] - y, y1.h.hi);
                    func_ov02_0222E1E0(0, cnt, x1, y1, w, ofs);
                    Battle_AddPair(0x2c, ofs + w);
                    ofs = ofs + ((u32)w >> 1);
                    cnt++;
                }
            }
            t = NextTurn(t);
            if (cnt == 5) {
                break;
            }
        }
        for (;;) {
            battle = g_Battle;
            for (j = 3; j < 6; j++) {
                if (g_Battle->turns[work->turnHead].unit == g_Battle->unk386C[j]) {
                    break;
                }
            }
            if (j == 6 && (g_Battle->units[g_Battle->turns[work->turnHead].unit].core.hp > 0 ||
                           g_Battle->units[g_Battle->turns[work->turnHead].unit].core.maxHp < 0)) {
                break;
            }
            work->turnHead++;
        }
        cur = battle->turns[work->turnHead].unit;
        if (cur >= 6) {
            battle = g_Battle;
            f = &battle->units[6];
            if (battle->unk5755 == 1) {
                for (i = 6; i <= 11; i++, f++) {
                    if (f->unk0 != -1 && sub_02055d18(f->unk4) == f->unk4) {
                        for (j = 0; j < 5; j++) {
                            if (f->unk1 & (0x10 >> j)) {
                                func_ov01_021FE848(j, &x, &y);
                                break;
                            }
                        }
                        break;
                    }
                }
            } else {
                for (i = 6; i <= 11; i++, f++) {
                    if (f->unk0 != -1 && f->unk0 == cur) {
                        for (j = 0; j < 5; j++) {
                            if (f->unk1 & (0x10 >> j)) {
                                func_ov01_021FE848(j, &x, &y);
                                break;
                            }
                        }
                        break;
                    }
                }
            }
            g_Battle->unk4868.w = 0;
            g_Battle->unk4864.w = g_Battle->unk4868.w;
            g_Battle->unk4864.h.hi = x - 0x80;
            g_Battle->unk4864.w -= data_ov02_0218A870.unk0.w;
            g_Battle->unk4864.w /= 0x16;
            g_Battle->unk4868.h.hi = y - 0x60;
            g_Battle->unk4868.w -= data_ov02_0218A870.unk8.w;
            g_Battle->unk4868.w /= 0x16;
            g_Battle->unk486C = 0x16;
            g_Battle->unk485E = 2;
            func_ov02_02251444();
        }
        work->unk1D = 4;
        break;

    case 4:
        if (func_ov02_0222E248(4) != 1) {
            return;
        }
        work->unk1C = 2;
        work->unk1D = 0;
        break;
    }
}

/* 0x02243C78: cards of the turn order: slides the old ones out, then builds the next five from the turn list */
void func_ov02_02243C78(BattleTask *task)
{
    static u16 data_02254498[6] = {
        224, 176, 128, 96, 64, 32,
    };
    Split32 x0;
    Split32 y0;
    Split32 y1;
    Split32 x1;
    u16 ofs;
    s32 n;
    u8 cnt;
    u8 t;
    s32 i;
    s32 j;
    s32 k;
    s32 sp;
    BOOL skip;
    u16 w;
    u16 v;
    BattleUnit *f;
    Battle *battle;

    switch (g_Battle->unk7111) {
    case 0:
        x0.w = 0;
        y0.w = 0;
        x0.h.hi = -8;
        v = 0;
        for (i = 0; i < 5; i++) {
            func_ov02_0222E1E0(0, i, x0, y0, 0x11, v);
            Battle_AddPair(0xE, v);
            v += 2;
        }
        g_Battle->unk7111 = 1;
        break;

    case 1:
        if (func_ov02_0222E248(4) != 1) {
            return;
        }
        func_ov02_0222AC3C(task);
        for (i = 4; i >= 0; i--) {
            func_ov02_0222E108(i);
        }
        t = task->turnHead;
        cnt = 0;
        ofs = 0;
        for (n = 0; n < 200; n++) {
            t++;
            if (t >= 200) {
                t = 0;
            }
            battle = g_Battle;
            for (j = 3; j < 6; j++) {
                if (g_Battle->turns[t].unit == g_Battle->unk386C[j]) {
                    break;
                }
            }
            if (j < 6) {
                continue;
            }
            f = GetUnit(g_Battle->turns[t].unit);
            if (f->unk0 != -1 && (f->core.hp > 0 || f->core.maxHp < 0)) {
                skip = FALSE;
                if (f->unk0 >= 6 && battle->unk5755 == 1) {
                    sp = sub_02055d18(battle->units[g_Battle->turns[t].unit].core.species);
                    battle = g_Battle;
                    for (k = 6, f = &battle->units[6]; k <= 11; k++, f++) {
                        if (f->unk0 != -1 && f->core.species == sp) {
                            if (f->core.hp <= 0) {
                                skip = TRUE;
                            }
                            break;
                        }
                    }
                }
                if (!skip) {
                    func_ov02_0222D58C(cnt, battle->turns[t].unit);
                    func_ov02_0222DCE0(cnt, data_022545DC[4].x, data_022545DC[4].y);
                    y1.w = 0;
                    x1.w = 0;
                    y1.h.hi = 4;
                    w = sub_02028d40(data_02254498[cnt + 1] - data_022545DC[4].y, y1.h.hi);
                    func_ov02_0222E1E0(0, cnt, x1, y1, w, ofs);
                    Battle_AddPair(0x2C, ofs + w);
                    ofs = ofs + ((u32)w >> 1);
                    cnt++;
                }
            }
            if (cnt == 5) {
                break;
            }
        }
        g_Battle->unk7111 = 2;
        break;

    case 2:
        if (func_ov02_0222E248(4) != 1) {
            return;
        }
        g_Battle->unk7110 = 0;
        g_Battle->unk7111 = 0xFF;
        break;
    }
}

/* 0x02243FB8: cards of the turn order: takes away the cards of units that fell, then closes the gaps */
void func_ov02_02243FB8(BattleTask *task)
{
    static s16 data_022544A4[6] = {
        224, 176, 128, 96, 64, 32,
    };
    Split32 x0;
    Split32 y0;
    Split32 y1;
    Split32 x1;
    u8 b;
    u16 w;
    s32 i;
    s32 j;
    s32 k;
    BOOL skip;
    BOOL flag;
    s16 y;
    BattleUnit *f;
    u8 cnt;
    UnitCore *core;
    BattleSlotInfo *info;
    s8 slot;
    u16 ofs;
    s16 x;
    s32 sp;
    BOOL moved;
    Battle *battle;

    switch (g_Battle->unk7111) {
    case 0:
        x0.w = 0;
        y0.w = 0;
        x0.h.hi = -8;
        flag = FALSE;
        for (i = 0; i < 5; i++) {
            b = BattleUnit_GetByte1(i);
            slot = b;
            core = &GetUnit(b)->core;
            info = sub_02059750(slot);
            if (b >= 6 && g_Battle->unk5755 == 1) {
                for (k = 6, f = &g_Battle->units[6]; k <= 11; k++, f++) {
                    if (f->unk0 != -1) {
                        core = &f->core;
                        if (f->core.species == sub_02055d18(f->core.species)) {
                            info = sub_02059750(f->unk0);
                            break;
                        }
                    }
                }
            }
            if (core->hp == 0 && info->unk2 == 0) {
                func_ov02_0222E1E0(0, i, x0, y0, 0x11, 0);
                flag = TRUE;
                g_Battle->unk7112[i] = -1;
            } else {
                g_Battle->unk7112[i] = slot;
            }
        }
        if (!flag) {
            g_Battle->unk7110 = 0;
            g_Battle->unk7111 = 0xff;
        } else {
            Battle_AddPair(0xe, 2);
        }
        g_Battle->unk7111 = 1;
        break;

    case 1:
        flag = FALSE;
        for (i = 0; i < 5; i++) {
            if (func_ov02_0222E248(i) == 0) {
                flag = TRUE;
                break;
            }
        }
        if (flag) {
            return;
        }
        moved = FALSE;
        ofs = 0;
        for (cnt = 0; cnt < 5; cnt++) {
            if (g_Battle->unk7112[cnt] == -1 || moved == TRUE) {
                sub_02058e64(cnt + 0x81);
                func_ov02_0222E108(cnt);
                b = 0;
                for (j = cnt + 1; j < 5; j++) {
                    if (g_Battle->unk7112[j] != -1) {
                        break;
                    }
                }
                if (j < 5) {
                    x = data_022545DC[j - 1].x;
                    y = data_022545DC[j - 1].y;
                    func_ov02_0222D58C(cnt, g_Battle->unk7112[j]);
                    func_ov02_0222DCE0(cnt, x, y);
                    g_Battle->unk7112[j] = -1;
                } else {
                    g_Battle->unk7112[j] = -1;
                    x = data_022545DC[4].x;
                    y = data_022545DC[4].y;
                    for (i = task->turnHead + 1; i < 200; i++) {
                        battle = g_Battle;
                        for (j = 3; j < 6; j++) {
                            if (g_Battle->turns[i].unit == g_Battle->unk386C[j]) {
                                break;
                            }
                        }
                        if (j < 6) {
                            continue;
                        }
                        f = GetUnit(g_Battle->turns[i].unit);
                        if (f->core.hp > 0 || f->core.maxHp < 0) {
                            skip = FALSE;
                            if (f->unk0 >= 6 && battle->unk5755 == 1) {
                                sp = sub_02055d18(f->core.species);
                                for (j = 6, f = &g_Battle->units[6]; j <= 11; f++, j++) {
                                    if (f->unk0 != -1 && f->core.species == sp) {
                                        if (f->core.hp <= 0) {
                                            skip = TRUE;
                                        }
                                        break;
                                    }
                                }
                            }
                            if (!skip) {
                                if (b == cnt) {
                                    break;
                                }
                                b++;
                            }
                        }
                    }
                    func_ov02_0222D58C(cnt, g_Battle->turns[i].unit);
                    func_ov02_0222DCE0(cnt, x, y);
                }
                y1.w = 0;
                x1.w = 0;
                y1.h.hi = 4;
                w = sub_02028d40(data_022544A4[cnt + 1] - y, y1.h.hi);
                func_ov02_0222E1E0(0, cnt, x1, y1, w, ofs);
                Battle_AddPair(0x2c, ofs + w);
                ofs = ofs + ((u32)w >> 1);
                moved = TRUE;
            }
        }
        g_Battle->unk7111 = 2;
        break;

    case 2:
        if (func_ov02_0222E248(4) != 1) {
            return;
        }
        g_Battle->unk7110 = 0;
        g_Battle->unk7111 = 0xff;
        break;
    }
}

/* 0x022444F4: end of the battle (step in unk1D): result screen, EXP and level-up counting, teardown.
   Matches only with a corrected line of arm9_game_b.h: 02058B9C (s32 e, long id) */
void func_ov02_022444F4(BattleTask *o)
{
    static TextTemplate data_02254E20[13] = {
        { 10, 4, 10, 0, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 6, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 10, 6, 10, 0, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 6, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 10, 8, 10, 0, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 6, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 10, 10, 10, 0, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 6, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 10, 12, 10, 0, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 6, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 9, 17, 10, 0, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 7, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 22, 4, 10, 0, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 6, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 22, 8, 10, 0, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 6, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 22, 8, 0, 0, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 12, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 22, 10, 0, 0, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 12, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 22, 12, 0, 0, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 12, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 22, 14, 0, 0, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 12, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 22, 16, 0, 0, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 12, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
    };
    /* icon of each of the eight kinds of EXP */
    static u16 data_0225455C[8] = {
        155, 156, 152, 157, 159, 154, 153, 158,
    };
    static TextTemplate data_0225505C[18] = {
        { 2, 9, 1, 1, { 0, 0, 0, 0 }, 0xFFFF, 1, { 0, 0, 0, 0 }, 9, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 2, 11, 3, 1, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 2, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 5, 12, 3, 1, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 5, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 12, 9, 1, 1, { 0, 0, 0, 0 }, 0xFFFF, 1, { 0, 0, 0, 0 }, 9, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 12, 11, 3, 1, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 2, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 15, 12, 3, 1, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 5, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 22, 9, 1, 1, { 0, 0, 0, 0 }, 0xFFFF, 1, { 0, 0, 0, 0 }, 9, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 22, 11, 3, 1, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 2, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 25, 12, 3, 1, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 5, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 2, 17, 1, 1, { 0, 0, 0, 0 }, 0xFFFF, 1, { 0, 0, 0, 0 }, 9, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 2, 19, 3, 1, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 2, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 5, 20, 3, 1, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 5, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 12, 17, 1, 1, { 0, 0, 0, 0 }, 0xFFFF, 1, { 0, 0, 0, 0 }, 9, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 12, 19, 3, 1, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 2, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 15, 20, 3, 1, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 5, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 22, 17, 1, 1, { 0, 0, 0, 0 }, 0xFFFF, 1, { 0, 0, 0, 0 }, 9, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 22, 19, 3, 1, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 2, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 25, 20, 3, 1, { 0, 0, 0, 0 }, 0xFFFF, 2, { 0, 0, 0, 0 }, 5, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
    };
    static XY data_02254638[6] = {
        { 8, 72 }, { 88, 72 }, { 168, 72 }, { 8, 136 }, { 88, 136 }, { 168, 136 },
    };
    static XY data_0225448C[3] = {
        { 48, 72 }, { 128, 72 }, { 208, 72 },
    };
    u16 buf[10];
    BgLayerParam p;
    FadeConfig c;
    Split32 xa;
    Split32 ya;
    Split32 yb;
    Split32 xb;
    Battle *b;
    u8 cnt;
    BattleLayer *bg;
    BattleUnit *u;
    FieldSprite *q;
    TextObj *t;
    long i;
    long j;
    long idx;
    long r;
    long rem;
    u8 n2;
    TextTemplate *tm;
    u16 a;
    u16 f;
    s16 x;
    s16 y;

    switch (o->unk1D) {
    case 0:
        for (i = 0; i < 8; i++) {
            g_Battle->expGain[i] = 0;
        }
        for (i = 0; i <= 5; i++) {
            g_Battle->unk7190[i] = 0;
            g_Battle->unk7196[i] = 0;
        }
        for (i = 0; i < 3; i++) {
            g_Battle->unk71F4[i] = -1;
        }
        g_Battle->unk713C = g_Battle->scanRate[5] = 0;
        for (i = 0; i < 5; i++) {
            g_Battle->unk713E[i] = 0xFFFF;
        }
        if (g_Battle->unk703D == 1) {
            sub_0204bf00();
            sub_02049d94(1, 0, 2, 3);
            sub_02059024(0x2B, 1);
            func_ov01_021FECB8(3, 0);
            func_ov02_0222CBD0(0, 0);
            o->unk48 = 0xB4;
            o->unk1D = 8;
            break;
        }
        if (g_Battle->res.unit <= 5 && g_Battle->res.move == 0xFFFF && g_Battle->res.hits[0][0].result == 7) {
            sub_0204bf00();
            o->unk48 = 0x1E;
            o->unk1D = 8;
            break;
        }
        sub_0204becc(0x20);
        func_ov02_02251444();
        sub_0204f2b0(2);
        sub_0204f2b0(3);
        sub_0204f2b0(4);
        bg = &g_Battle->layers[0];
        func_ov02_02228D14(bg);
        sub_0204b934(1, bg->unk218);
        bg = &g_Battle->layers[1];
        func_ov02_02228D14(bg);
        sub_0204b934(0, bg->unk218);
        bg = &g_Battle->layers[2];
        func_ov02_02228D14(bg);
        sub_0204b934(1, bg->unk218);
        bg = &g_Battle->layers[3];
        func_ov02_02228D14(bg);
        sub_0204b934(1, bg->unk218);
        bg = &g_Battle->layers[7];
        func_ov02_02228D14(bg);
        sub_0204b934(1, bg->unk218);
        bg = &g_Battle->layers[8];
        sub_0204b99c(2, bg->unk218);
        bg = &g_Battle->bgMain[3];
        sub_0204b99c(3, bg->unk218);
        sub_0204a984(0, 0, 0, 0x20, 0x18, 0);
        sub_0204a984(1, 0, 0, 0x20, 0x18, 0);
        sub_0204a984(3, 0, 0, 0x20, 0x18, 0);
        func_ov02_0222F240();
        g_Battle->unk486F = 1;
        sub_021fd070(0);
        sub_021fd070(0x40);
        sub_021fd194();
        g_Battle->unk71E4 = 0;
        func_ov02_0222EA80();
        func_ov02_0222E09C();
        for (i = 4; i >= 0; i--) {
            func_ov02_0222E108(i);
        }
        for (i = 0; i < 8; i++) {
            sub_02059e38(((TurnCard *)sub_02059764(i))->byte1);
        }
        func_ov02_0222D4D8();
        for (i = 0; i < 0x100; i++) {
            if (sub_02058e64(i) != 0) {
                sub_02058dcc(i);
            }
        }
        if (g_Battle->res.unit > 5 || g_Battle->res.move != 0xFFFF || g_Battle->res.hits[0][0].result != 7) {
            g_Battle->unk7174 = Battle_ComputeExpReward(g_Battle);
            cnt = 0;
            for (i = 0; i <= 5; i++) {
                idx = g_Battle->unk386C[i];
                if (idx != -1) {
                    u = &g_Battle->units[idx];
                    g_Battle->unk7178[cnt] = sub_02055800(u->unk4);
                    if (u->core.hp > 0) {
                        g_Battle->unk7190[cnt] = sub_020558d0(u->unk4, g_Battle->unk7174);
                        if (g_Battle->unk7190[cnt] != 0) {
                            g_Battle->unk7196[cnt] = 1;
                        }
                        sub_020557e8(u->unk4, g_Battle->expGain);
                    }
                    cnt++;
                }
                for (j = 0; j < 6; j++) {
                    ((s16(*)[6])g_Battle->lvl)[i][j] = 0;
                }
            }
            if (BNot(2)) {
                func_ov02_0224B6D4(g_Battle);
            }
        }
        o->unk1D = 1;
        break;
    case 1:
        sub_0202a610(1);
        o->unk1D = 2;
        break;
    case 2:
        b = g_Battle;
        bg = &b->layers[5];
        func_ov02_02228CD0(0x13, bg);
        bg->unk218 = sub_0204a368(0, -1, bg->out[1]);
        r = sub_0207e2e4(b->layers[5].res[0], bg->out[0]);
        sub_0204cbb4(0xF0, (unsigned long)r >> 1, bg->out[0]->unkC);
        p.layer = 0;
        p.pal = bg->unk218;
        p.unk4 = 0xF;
        p.x0 = 0;
        p.y0 = 0;
        p.unkA = 0;
        p.unkC = 0;
        p.x1 = 0x20;
        p.y1 = 0x19;
        p.data = &bg->out[2]->unkC;
        p.w = 0x40;
        p.h = 0x20;
        sub_0204a3d0(&p);
        sub_0204b64c(0, 0, 0);
        b = g_Battle;
        bg = &b->layers[6];
        func_ov02_02228CD0(0x15, bg);
        bg->unk218 = sub_0204a32c(1, -1, bg->out[1]);
        r = sub_0207e2e4(b->layers[6].res[0], bg->out[0]);
        sub_0204cba0(0xF0, (unsigned long)r >> 1, bg->out[0]->unkC);
        p.layer = 1;
        p.pal = bg->unk218;
        p.unk4 = 0xF;
        p.x0 = 0;
        p.y0 = 0;
        p.unkA = 0;
        p.unkC = 0;
        p.x1 = 0x20;
        p.y1 = 0x19;
        p.data = &bg->out[2]->unkC;
        p.w = 0x40;
        p.h = 0x20;
        sub_0204a3a4(&p);
        if (o->unk44 == 1) {
            sub_0206018c();
        }
        sub_020603f0();
        sub_02049d94(0, 1, 2, 3);
        sub_02049e24(1, 0, 2, 3);
        n2 = 0;
        cnt = 0;
        for (i = 0; i <= 5; i++) {
            idx = g_Battle->unk386C[i];
            if (idx == -1) {
                break;
            }
            u = &g_Battle->units[idx];
            if (cnt <= 2) {
                g_Battle->unk71E8[cnt] = sub_02060a74(sub_02030698(u->core.species), data_0225448C[cnt].x, data_0225448C[cnt].y, cnt + 2);
                q = sub_02062370(g_Battle->unk71E8[cnt]);
                q->unk84 = 1;
                if (u->core.hp <= 0) {
                    sub_02066c44(g_Battle->unk71E8[cnt]);
                    sub_02062b9c(q, 0x15);
                    sub_0204c98c(((cnt + 2) << 4) + 0x900, 0x10, -11);
                    sub_0204c214();
                }
            }
            t = &g_Battle->unk4E94[n2 * 3];
            tm = data_0225505C + (n2 * 3);
            func_ov02_0222CB8C(tm, t);
            sub_02051330(t);
            sub_02052a0c(t, sub_0203d76c(u->unk4), 0, 0x270F);
            sub_02052474(tm->x, tm->y, t);
            t = &g_Battle->unk4E94[n2 * 3 + 1];
            tm = &data_0225505C[n2 * 3 + 1];
            func_ov02_0222CB8C(tm, t);
            sub_02051330(t);
            if (g_Battle->unk7178[cnt] <= 0) {
                buf[0] = 0xFFEE;
                sub_0203d86c(u->core.level, 2, &buf[1], 0);
                if (buf[2] == 0xFFFF) {
                    buf[3] = 0xFFFF;
                    buf[2] = 0xFFEE;
                } else {
                    buf[3] = 0xFFEE;
                    buf[4] = 0xFFFF;
                }
            } else {
                sub_0203d86c(u->core.level, 2, buf, 0);
            }
            sub_02052a0c(t, buf, 0, 0x270F);
            sub_02052474(tm->x, tm->y, t);
            t = &g_Battle->unk4E94[n2 * 3 + 2];
            tm = &data_0225505C[n2 * 3 + 2];
            func_ov02_0222CB8C(tm, t);
            sub_02051330(t);
            if (g_Battle->unk7178[cnt] <= 0) {
                buf[0] = 0xFFEE;
                buf[1] = buf[2] = buf[3] = buf[4] = buf[5] = 0x18;
                buf[6] = 0xFFEE;
                buf[7] = 0xFFFF;
            } else {
                sub_0203d86c(g_Battle->unk7178[cnt], 5, buf, 0);
            }
            sub_02052a0c(t, buf, 0, 0x270F);
            sub_02052474(tm->x, tm->y, t);
            n2++;
            sub_02058b9c(0x96, data_02254638[cnt].x, data_02254638[cnt].y, 5, 0, cnt + 0x80);
            sub_02058eb8(cnt + 0x80);
            sub_02059024(cnt + 0x80, 1);
            cnt++;
        }
        sub_02058b9c(0x97, 0x10, 0x10, 0xF, 0, 0);
        sub_02058eb8(0);
        sub_020590cc(0, 0);
        cnt = 0;
        for (i = 0; i < 8; i++) {
            if (g_Battle->expGain[i] > 0) {
                sub_02058b9c(data_0225455C[i], 0x10, (cnt << 4) + 0x20, 0xF, 0, cnt + 1);
                sub_02058eb8(cnt + 1);
                tm = &data_02254E20[cnt];
                t = &g_Battle->unk4E94[cnt + 0x12];
                func_ov02_0222CB8C(tm, t);
                sub_02051330(t);
                buf[0] = 0;
                sub_0203d86c(g_Battle->expGain[i], 5, &buf[1], 0);
                for (j = 1; j < 6; j++) {
                    if (buf[j] != 0) {
                        *(&buf[j] - 1) = 0x17;
                        break;
                    }
                }
                sub_02052a0c(t, buf, 0, 0x270F);
                sub_02052474(tm->x, tm->y, t);
                cnt++;
                if (cnt >= 5) {
                    break;
                }
            }
        }
        t = &g_Battle->unk4E94[0x17];
        tm = &data_02254E20[5];
        func_ov02_0222CB8C(tm, t);
        sub_02051330(t);
        buf[0] = 0;
        sub_0203d86c(g_Battle->unk7174, 6, &buf[1], 0);
        for (j = 1; j < 7; j++) {
            if (buf[j] != 0) {
                (buf - 1)[j] = 0x17;
                break;
            }
        }
        sub_02052a0c(t, buf, 0, 0x270F);
        sub_02052474(tm->x, tm->y, t);
        sub_02058b9c(0x97, 0xA0, 0x10, 0xF, 0, 6);
        sub_02058eb8(6);
        sub_020590cc(6, 1);
        t = &g_Battle->unk4E94[0x18];
        tm = &data_02254E20[6];
        func_ov02_0222CB8C(tm, t);
        sub_02051330(t);
        buf[0] = 0;
        sub_0203d86c(g_Battle->unk713C, 5, &buf[1], 0);
        for (j = 1; j < 6; j++) {
            if (buf[j] != 0) {
                (buf - 1)[j] = 0x17;
                break;
            }
        }
        sub_02052a0c(t, buf, 0, 0x270F);
        sub_02052474(tm->x, tm->y, t);
        sub_02058b9c(0x97, 0xA0, 0x30, 0xF, 0, 8);
        sub_02058eb8(8);
        sub_020590cc(8, 3);
        for (i = 0; i < 5; i++) {
            if (g_Battle->unk713E[i] == 0xFFFF) {
                break;
            }
            r = sub_0206ea90(g_Battle->unk713E[i]);
            if (r == 0) {
                a = 0x200;
                f = 0;
            } else if (r == 1) {
                a = 0x200;
                f = 1;
            } else if (r == 2) {
                a = 0x200;
                f = 2;
            } else {
                a = 0x201;
                f = 0;
            }
            sub_02058b9c(a, 0xA0, i * 0x10 + 0x40, 3, 0, i + 9);
            sub_02058eb8(i + 9);
            sub_020590cc(i + 9, f);
            t = g_Battle->unk4E94 + (i + 0x1A);
            tm = data_02254E20 + (i + 8);
            func_ov02_0222CB8C(tm, t);
            sub_02051330(t);
            sub_02052a0c(t, sub_0203d528(g_Battle->unk713E[i]), 0, 0x270F);
            sub_02052474(tm->x, tm->y, t);
        }
        sub_0207d2d0(0);
        sub_0207d2f8(1);
        func_ov02_0222AD84(2, 0x38, 0x10, 2);
        func_ov02_0222ADD0(1, 0x34, 0x10, 4);
        o->unk1D = 3;
        o->unk48 = 0x3C;
        break;
    case 3:
        if (--o->unk48 > 0) {
            if (o->unk48 == 0x38) {
                cnt = 0;
                for (i = 0; i <= 5; i++) {
                    idx = g_Battle->unk386C[i];
                    if (idx != -1) {
                        u = &g_Battle->units[idx];
                        if (cnt <= 2 && u->core.hp <= 0) {
                            sub_0204c98c(((cnt + 2) << 4) + 0x900, 0x10, -11);
                            sub_0204c214();
                        }
                        cnt++;
                    }
                    if (cnt >= 2) {
                        break;
                    }
                }
            }
            break;
        }
        o->unk1D = 4;
        sub_02058b9c(0x95, 0xB8, 0, 0xF, 0, 0xE);
        sub_02058eb8(0xE);
        Battle_AddPair(0x32, 0);
    case 4:
        if ((sub_02080abc() & 0x201) || sub_0202bf7c(0xE) == 1) {
            sub_0204bfc4();
            if (g_Battle->unk7174 <= 0) {
                cnt = 0;
                for (i = 0; i <= 5; i++) {
                    idx = g_Battle->unk386C[i];
                    if (idx != -1) {
                        if (g_Battle->unk7196[cnt] > 0) {
                            for (j = 0x12; j <= 0x1E; j++) {
                                sub_02051bc4(&g_Battle->unk4E94[j]);
                            }
                            sub_0204a8e0(0, 0, 0, 0x20, 0x18, 0);
                            for (j = 0; j <= 0xD; j++) {
                                sub_02058dcc(j);
                            }
                            bg = &g_Battle->layers[6];
                            func_ov02_02228D14(bg);
                            sub_0204b99c(1, bg->unk218);
                            sub_0204a8e0(1, 0, 0, 0x20, 0x18, 0);
                            sub_0204edbc(1, 2, 0xD);
                            sub_0204edbc(4, 3, 0xE);
                            sub_0204edbc(5, 4, 0xC);
                            sub_02067828();
                            sub_0204e82c(0, 1);
                            sub_0204e89c(sub_0205adf0(0x17), 0xF, -1, 0xF);
                            c.f0 = 0;
                            c.f4 = c.f8 = 0;
                            c.f10 = c.f14 = 0;
                            c.f28 = 0;
                            c.f2c = 0;
                            c.f20 = c.f22 = c.f24 = c.f26 = 0;
                            c.fc = 0xF;
                            c.f18 = 0x20;
                            c.f1c = 0x18;
                            g_Battle->unk71E7 = sub_0204f510(&c);
                            Battle_AddPair(9, 0);
                            g_Battle->unk71E5 = 0;
                            g_Battle->unk71E6 = idx;
                            o->unk1D = 5;
                            break;
                        }
                        cnt++;
                    }
                }
                if (i <= 5) {
                    break;
                }
                sub_0204cd5c(0, 0x100, 0, 0, 4);
                sub_0204cd5c(0x900, 0x100, 0, 0, 4);
                sub_0204cd5c(0xA00, 0x800, 0, 0, 4);
                sub_0204cdb4(0, 0x100, 0, 0, 4);
                sub_0204cdb4(0x900, 0x100, 0, 0, 4);
                sub_0204cdb4(0xA00, 0x800, 0, 0, 4);
                o->unk48 = 0x3C;
                o->unk1D = 7;
                break;
            }
            sub_0204bfc4();
            cnt = 0;
            for (i = 0; i <= 5; i++) {
                idx = g_Battle->unk386C[i];
                if (idx != -1) {
                    u = &g_Battle->units[idx];
                    if (u->core.hp > 0) {
                        rem = g_Battle->unk7174;
                        for (j = 0; j < g_Battle->unk7190[cnt]; j++) {
                            u->core.level++;
                            sub_02055b1c(u->unk4, &g_Battle->lvl[cnt].hp);
                            rem -= g_Battle->unk7178[cnt];
                            g_Battle->unk7178[cnt] = sub_02055848(u->unk4, u->core.level);
                        }
                        if (g_Battle->unk7178[cnt] > 0) {
                            g_Battle->unk7178[cnt] -= rem;
                            if (g_Battle->unk7178[cnt] < 0) {
                                g_Battle->unk7178[cnt] = 0;
                            }
                        }
                        if (g_Battle->unk7190[cnt] != 0) {
                            t = &g_Battle->unk4E94[cnt * 3 + 1];
                            tm = &data_0225505C[cnt * 3 + 1];
                            t->unk1C = (u32)sub_0204a05c((t->unk12 * t->unk14) << 5);
                            t->unk20 = (u32)sub_0204a05c((t->unk12 * t->unk14) << 1);
                            sub_0205167c(t);
                            if (g_Battle->unk7178[cnt] <= 0) {
                                buf[0] = 0xFFEE;
                                sub_0203d86c(u->core.level, 2, &buf[1], 0);
                                if (buf[2] == 0xFFFF) {
                                    buf[3] = 0xFFFF;
                                    buf[2] = 0xFFEE;
                                } else {
                                    buf[3] = 0xFFEE;
                                    buf[4] = 0xFFFF;
                                }
                            } else {
                                sub_0203d86c(u->core.level, 2, buf, 0);
                            }
                            sub_02052a0c(t, buf, 0, 0x270F);
                            sub_02052474(tm->x, tm->y, t);
                            if (cnt <= 2) {
                                x = data_0225448C[cnt].x;
                                y = data_0225448C[cnt].y - 0x10;
                            } else {
                                x = data_02254638[cnt].x + 0x28;
                                y = data_02254638[cnt].y + 0x10;
                            }
                            if (!(g_Battle->unk71E4 & (1 << cnt))) {
                                sub_02058b9c(0x84, x, y, 6, 0, cnt + 0x86);
                                g_Battle->unk71E4 |= 1 << cnt;
                                sub_02058eb8(cnt + 0x86);
                            } else {
                                sub_02058f3c(cnt + 0x86, x, y);
                            }
                            xa.w = 0;
                            ya.w = -0x4000;
                            sub_02058f78(0, cnt + 0x86, xa, ya, 0x1E, 0);
                            Battle_AddPair(0x33, 0);
                            if (cnt <= 2) {
                                q = sub_02062370(g_Battle->unk71E8[cnt]);
                                if (q->unk7A != 0x11) {
                                    sub_02066c44(g_Battle->unk71E8[cnt]);
                                    sub_02062b9c(q, 0x11);
                                }
                                g_Battle->unk71F4[cnt] = 0x1E;
                            }
                        }
                        t = &g_Battle->unk4E94[cnt * 3 + 2];
                        tm = &data_0225505C[cnt * 3 + 2];
                        t->unk1C = (u32)sub_0204a05c((t->unk12 * t->unk14) << 5);
                        t->unk20 = (u32)sub_0204a05c((t->unk12 * t->unk14) << 1);
                        sub_0205167c(t);
                        if (g_Battle->unk7178[cnt] <= 0) {
                            buf[0] = 0xFFEE;
                            buf[1] = buf[2] = buf[3] = buf[4] = buf[5] = 0x18;
                            buf[6] = 0xFFEE;
                            buf[7] = 0xFFFF;
                        } else {
                            sub_0203d86c(g_Battle->unk7178[cnt], 5, buf, 0);
                        }
                        sub_02052a0c(t, buf, 0, 0x270F);
                        sub_02052474(tm->x, tm->y, t);
                    }
                    cnt++;
                }
            }
            g_Battle->unk7174 = 0;
            break;
        }
        if (g_Battle->unk7174 > 0) {
            cnt = 0;
            for (i = 0; i <= 5; i++) {
                idx = g_Battle->unk386C[i];
                if (idx == -1) {
                    break;
                }
                u = &g_Battle->units[idx];
                if (u->core.hp > 0 && g_Battle->unk7178[cnt] > 0) {
                    g_Battle->unk7178[cnt]--;
                    if (g_Battle->unk7178[cnt] <= 0) {
                        if (g_Battle->unk7190[cnt] != 0) {
                            u->core.level++;
                            sub_02055b1c(u->unk4, &g_Battle->lvl[cnt].hp);
                            g_Battle->unk7178[cnt] = sub_02055848(u->unk4, u->core.level);
                            g_Battle->unk7190[cnt]--;
                            tm = &data_0225505C[cnt * 3 + 1];
                            t = &g_Battle->unk4E94[cnt * 3 + 1];
                            t->unk1C = (u32)sub_0204a05c((t->unk12 * t->unk14) << 5);
                            t->unk20 = (u32)sub_0204a05c((t->unk12 * t->unk14) << 1);
                            sub_0205167c(t);
                            if (g_Battle->unk7178[cnt] <= 0) {
                                buf[0] = 0xFFEE;
                                sub_0203d86c(u->core.level, 2, &buf[1], 0);
                                if (buf[2] == 0xFFFF) {
                                    buf[3] = 0xFFFF;
                                    buf[2] = 0xFFEE;
                                } else {
                                    buf[3] = 0xFFEE;
                                    buf[4] = 0xFFFF;
                                }
                            } else {
                                sub_0203d86c(u->core.level, 2, buf, 0);
                            }
                            sub_02052a0c(t, buf, 0, 0x270F);
                            sub_02052474(tm->x, tm->y, t);
                            if (cnt <= 2) {
                                x = data_0225448C[cnt].x;
                                y = data_0225448C[cnt].y - 0x10;
                            } else {
                                x = data_02254638[cnt].x + 0x28;
                                y = data_02254638[cnt].y + 0x10;
                            }
                            if (!(g_Battle->unk71E4 & (1 << cnt))) {
                                sub_02058b9c(0x84, x, y, 6, 0, cnt + 0x86);
                                g_Battle->unk71E4 |= 1 << cnt;
                                sub_02058eb8(cnt + 0x86);
                            } else {
                                sub_02058f3c(cnt + 0x86, x, y);
                            }
                            xb.w = 0;
                            yb.w = -0x4000;
                            sub_02058f78(0, cnt + 0x86, xb, yb, 0x1E, 0);
                            Battle_AddPair(0x33, 0);
                            if (cnt <= 2) {
                                q = sub_02062370(g_Battle->unk71E8[cnt]);
                                if (q->unk7A != 0x11) {
                                    sub_02066c44(g_Battle->unk71E8[cnt]);
                                    sub_02062b9c(q, 0x11);
                                }
                                g_Battle->unk71F4[cnt] = 0x1E;
                            }
                        } else {
                            g_Battle->unk7178[cnt] = 0;
                        }
                    }
                    t = &g_Battle->unk4E94[cnt * 3 + 2];
                    tm = &data_0225505C[cnt * 3 + 2];
                    t->unk1C = (u32)sub_0204a05c((t->unk12 * t->unk14) << 5);
                    t->unk20 = (u32)sub_0204a05c((t->unk12 * t->unk14) << 1);
                    sub_0205167c(t);
                    if (g_Battle->unk7178[cnt] <= 0) {
                        buf[0] = 0xFFEE;
                        buf[1] = buf[2] = buf[3] = buf[4] = buf[5] = 0x18;
                        buf[6] = 0xFFEE;
                        buf[7] = 0xFFFF;
                    } else {
                        sub_0203d86c(g_Battle->unk7178[cnt], 5, buf, 0);
                    }
                    sub_02052a0c(t, buf, 0, 0x270F);
                    sub_02052474(tm->x, tm->y, t);
                }
                cnt++;
            }
            g_Battle->unk7174--;
            if (g_Battle->unk7174 == 0) {
                sub_0204bfc4();
            }
        }
        break;
    case 5:
        func_ov02_022465E8(g_Battle->unk71E6);
        o->unk1D = 6;
    case 6:
        if ((sub_02080abc() & 0x201) || sub_0202bf7c(0xE) == 1) {
            sub_0204bfc4();
            cnt = 0;
            for (i = 0; i <= 5; i++) {
                idx = g_Battle->unk386C[i];
                if (idx != -1) {
                    if (g_Battle->unk7196[cnt] > 0) {
                        Battle_AddPair(9, 0);
                        func_ov02_022465E8(idx);
                        break;
                    }
                    cnt++;
                }
            }
            if (i <= 5) {
                break;
            }
            sub_0204cd5c(0, 0x100, 0, 0, 4);
            sub_0204cd5c(0x900, 0x100, 0, 0, 4);
            sub_0204cd5c(0xA00, 0x800, 0, 0, 4);
            sub_0204cdb4(0, 0x100, 0, 0, 4);
            sub_0204cdb4(0x900, 0x100, 0, 0, 4);
            sub_0204cdb4(0xA00, 0x800, 0, 0, 4);
            o->unk48 = 0x3C;
            o->unk1D = 7;
        }
        break;
    case 7:
        if (--o->unk48 > 0) {
            break;
        }
        sub_020823e8(data_ov02_0218A870.unk18);
        cnt = 0;
        for (i = 0; i <= 5; i++) {
            if (g_Battle->unk386C[i] == -1) {
                break;
            }
            if (sub_02058e64(cnt + 0x80) != 0) {
                sub_02058dcc(cnt + 0x80);
            }
            cnt++;
        }
        for (i = 0; i <= 0xD; i++) {
            sub_02058dcc(i);
        }
        sub_0207ac0c();
        sub_0207ac30();
        sub_02061c88();
        sub_02060524();
        if (g_Battle->unk71E5 == 1) {
            sub_02069fc8(0);
            sub_02069fc8(1);
            sub_02069dc8(0);
            sub_02069dc8(1);
            sub_02067c30();
            sub_0204f99c(g_Battle->unk71E7);
            sub_0204f208(1);
            sub_0204f208(4);
            sub_0204f208(5);
        } else {
            bg = &g_Battle->layers[6];
            func_ov02_02228D14(bg);
            sub_0204b99c(1, bg->unk218);
            sub_0204a8e0(1, 0, 0, 0x20, 0x18, 0);
        }
        bg = &g_Battle->layers[5];
        func_ov02_02228D14(bg);
        sub_0204b99c(0, bg->unk218);
        for (i = 0; i < 0x38; i++) {
            sub_02051bc4(&g_Battle->unk4E94[i]);
        }
        sub_0204f208(0);
        sub_0204f208(2);
        sub_0204f208(1);
        sub_0204f25c(0);
        sub_0204f25c(2);
        sub_0204f25c(1);
        sub_0204f25c(4);
        sub_0204f25c(5);
        sub_0203d3dc();
        func_ov02_02246D8C();
        sub_0204f4dc();
        o->unk1C = 0x12;
        break;
    case 8:
        if (o->unk48 > 0) {
            o->unk48--;
            break;
        }
        sub_0204cd5c(0, 0x100, 0, 0, 4);
        sub_0204cd5c(0x900, 0x100, 0, 0, 4);
        sub_0204cd5c(0xA00, 0x800, 0, 0, 4);
        sub_0204cdb4(0, 0x100, 0, 0, 4);
        sub_0204cdb4(0x900, 0x100, 0, 0, 4);
        sub_0204cdb4(0xA00, 0x800, 0, 0, 4);
        o->unk48 = 0x3C;
        o->unk1D = 9;
        break;
    case 9:
        if (o->unk48 > 0) {
            o->unk48--;
            break;
        }
        func_ov02_02247174();
        func_ov02_02246D8C();
        o->unk1C = 0x12;
        break;
    }

    for (i = 0; i < 3; i++) {
        if (g_Battle->unk71F4[i] >= 0) {
            g_Battle->unk71F4[i]--;
            if (g_Battle->unk71F4[i] < 0) {
                q = sub_02062370(g_Battle->unk71E8[i]);
                sub_02066c44(g_Battle->unk71E8[i]);
                sub_02062b9c(q, 7);
            }
        }
    }
}

/* add the old value of a stat to its level-up gain */
static inline void AddStat(s16 *stat, s32 old)
{
    *stat += old;
}

static inline void LimitStat(s16 *stat, s32 max)
{
    if (*stat > max) {
        *stat = max;
    }
}

/* 0x022465E8: level-up screen of a unit: the values before and after, an arrow at each one that rose */
void func_ov02_022465E8(s32 unitIdx)
{
    TextObj txt;
    StatsParam p1;
    StatsParam p2;
    Battle *b;
    BattleUnit *u;
    DigimonData *pd;
    void *msg;
    s32 k;
    u8 slot;

    b = g_Battle;
    slot = 0;
    for (k = 0; k <= 5; k++) {
        if (unitIdx == g_Battle->unk386C[k]) {
            break;
        }
        slot++;
    }
    u = &g_Battle->units[unitIdx];
    sub_02032ba4(u->core.species);
    pd = sub_02032ae4(u->unk4);
    sub_0201a0e8(&g_Battle->before, pd, 0x164);
    sub_0201a0e8(&g_Battle->after, pd, 0x164);

    for (k = 0x10; k <= 0x15; k++) {
        sub_02058dcc(k);
    }
    sub_0204fe74(g_Battle->unk71E7, data_0225473C[0].x, data_0225473C[0].y, data_0225473C[0].unk16, data_0225473C[0].unk18, 0);

    g_Battle->before.hp = u->core.hp;
    g_Battle->before.mp = u->core.mp;
    g_Battle->after.level = u->core.level;

    AddStat(&g_Battle->lvl[slot].hp, g_Battle->before.hpMax);
    LimitStat(&g_Battle->lvl[slot].hp, 9999);
    if (g_Battle->after.hpMax < g_Battle->lvl[slot].hp) {
        sub_02058b9c(0x166, 0xB4, 0x40, 2, 0, 0x10);
        sub_02058eb8(0x10);
    }
    g_Battle->after.hpMax = g_Battle->lvl[slot].hp;
    g_Battle->after.hp = g_Battle->after.hpMax;

    AddStat(&g_Battle->lvl[slot].mp, g_Battle->before.mpMax);
    LimitStat(&g_Battle->lvl[slot].mp, 9999);
    if (g_Battle->after.mpMax < g_Battle->lvl[slot].mp) {
        sub_02058b9c(0x166, 0xEC, 0x40, 2, 0, 0x11);
        sub_02058eb8(0x11);
    }
    g_Battle->after.mpMax = g_Battle->lvl[slot].mp;
    g_Battle->after.mp = g_Battle->after.mpMax;

    AddStat(&g_Battle->lvl[slot].atk, g_Battle->before.stat[0]);
    LimitStat(&g_Battle->lvl[slot].atk, 999);
    if (g_Battle->after.stat[0] < g_Battle->lvl[slot].atk) {
        sub_02058b9c(0x166, 0xD0, 0x50, 2, 0, 0x12);
        sub_02058eb8(0x12);
    }
    g_Battle->after.stat[0] = g_Battle->lvl[slot].atk;

    AddStat(&g_Battle->lvl[slot].def, g_Battle->before.stat[1]);
    LimitStat(&g_Battle->lvl[slot].def, 999);
    if (g_Battle->after.stat[1] < g_Battle->lvl[slot].def) {
        sub_02058b9c(0x166, 0xD0, 0x60, 2, 0, 0x13);
        sub_02058eb8(0x13);
    }
    g_Battle->after.stat[1] = g_Battle->lvl[slot].def;

    AddStat(&g_Battle->lvl[slot].spi, g_Battle->before.stat[2]);
    LimitStat(&g_Battle->lvl[slot].spi, 999);
    if (g_Battle->after.stat[2] < g_Battle->lvl[slot].spi) {
        sub_02058b9c(0x166, 0xD0, 0x70, 2, 0, 0x14);
        sub_02058eb8(0x14);
    }
    g_Battle->after.stat[2] = g_Battle->lvl[slot].spi;

    AddStat(&g_Battle->lvl[slot].spd, g_Battle->before.stat[3]);
    LimitStat(&g_Battle->lvl[slot].spd, 999);
    if (g_Battle->after.stat[3] < g_Battle->lvl[slot].spd) {
        sub_02058b9c(0x166, 0xD0, 0x80, 2, 0, 0x15);
        sub_02058eb8(0x15);
    }
    g_Battle->after.stat[3] = g_Battle->lvl[slot].spd;

    sub_02058b9c(0x167, 0x78, 0x60, 2, 0, 0xF);
    sub_02058eb8(0xF);

    if (g_Battle->unk71E5 == 0) {
        p1.panel = g_Battle->unk71E7;
        p1.unk2 = 2;
        p1.unk4 = 0xA;
        p1.unk6 = 2;
        p1.unk8 = 6;
        p1.mon = &g_Battle->before;
        p1.unk10 = 2;
        p1.unk12 = 3;
        p1.unk14 = 4;
        p1.unk16 = 0xB;
        p1.unk22 = p1.unk24 = 0;
        p1.unk26 = g_Battle->layers[6].unk218;
        p1.unk28 = 2;
        p1.unk2A = 0;
        p1.unk2C = 0;
        sub_02069768(0, &p1);

        p2.panel = g_Battle->unk71E7;
        p2.unk2 = 0x11;
        p2.unk4 = 0xA;
        p2.unk6 = 0x11;
        p2.unk8 = 6;
        p2.mon = &g_Battle->after;
        p2.unk10 = 2;
        p2.unk12 = 3;
        p2.unk14 = 4;
        p2.unk16 = 0xB;
        p2.unk22 = p2.unk24 = 0;
        p2.unk26 = g_Battle->layers[6].unk218 + sub_02069dc0(1);
        p2.unk28 = 2;
        p2.unk2A = 0;
        p2.unk2C = 0;
        sub_02069768(1, &p2);
        g_Battle->unk71E5 = 1;
    } else {
        sub_0206a030(0, &g_Battle->before);
        sub_0206a030(1, &g_Battle->after);
    }

    if (sub_02034604(u->unk4) != 0) {
        sub_0203d354(0);
        msg = sub_0203d40c(0x39);
        func_ov02_0222CB8C(data_0225473C, &txt);
        txt.unkA = 0xFA;
        sub_02051330(&txt);
        sub_02052e94(&txt, msg);
        sub_020525b0(&txt, data_0225473C[0].x, data_0225473C[0].y, g_Battle->unk71E7);
    }

    g_Battle->unk7196[slot] = 0;
    g_Battle->unk7190[slot] = g_Battle->unk7196[slot];
}

#define LVL(o) ((BattleLevelUp *)((u8 *)g_Battle->lvl + (o)))
/* 0x02246D8C: writes the results of the battle back: values and moves of the party, records, formation, used items, loot */
void func_ov02_02246D8C(void) {
    s32 off;
    s32 i;
    s32 flag;
    BattleUnit *u;
    DigimonData *pd;
    s32 t;
    u16 k;
    BaseDigimon *base;
    s32 j;
    s32 idx;
    s32 arr[10];
    BattleCounter *c1;
    BattleCounter *c2;
    u16 v;
    s32 *src;

    flag = 0;
    if (sub_02054934() == 1) {
        flag = 1;
    }
    sub_02033918(g_Battle->unk713C);
    for (i = 0, off = 0; i <= 5; i++, u++, off += 12) {
        idx = g_Battle->unk386C[i];
        if (idx != -1) {
            u = &g_Battle->units[idx];
            pd = sub_02032ae4(u->unk4);
            if (u->core.hp <= 0) {
                pd->hp = 1;
            } else {
                pd->hp = u->core.hp;
            }
            pd->mp = u->core.mp;
            if (pd->level < u->core.level) {
                pd->hp = pd->hpMax = LVL(off)->hp;
                pd->mp = pd->mpMax = LVL(off)->mp;
                pd->stat[0] = LVL(off)->atk;
                pd->stat[1] = LVL(off)->def;
                pd->stat[2] = LVL(off)->spi;
                pd->stat[3] = LVL(off)->spd;
                base = sub_02032ba4(u->core.species);
                for (j = 0; j < 4; j++) {
                    u8 level = base->learnLv[j];
                    if (pd->level < level && level <= u->core.level) {
                        u16 move = base->learnMoves[j];
                        for (k = 0; k < 7; k++) {
                            if (pd->equip[k] == 0xFFFF) {
                                pd->equip[k] = move;
                                break;
                            }
                        }
                    }
                }
                sub_02055c90(pd->level, u->core.level);
                pd->level = u->core.level;
            }
            if (flag == 1) {
                u->core.friendship = u->core.friendship + 1;
                if (u->core.friendship > 100) {
                    u->core.friendship = 100;
                }
            }
            if (u->core.friendship > 100) {
                u->core.friendship = 100;
            }
            if (g_Battle->unk703D == 0) {
                if (u->core.hp != 0) {
                    sub_0203383c(pd->id, 1);
                } else {
                    sub_0203387c(pd->id, 4);
                }
            }
        }
    }
    for (i = 0; i < 10; i++) {
        arr[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        idx = g_Battle->unk386C[i];
        if (idx != -1) {
            u = &g_Battle->units[idx];
            for (t = 0; t < 5; t++) {
                if (u->unk1 & (0x10 >> t)) {
                    if (i < 3) {
                        arr[t] = u->unk4;
                    } else {
                        arr[t + 3] = u->unk4;
                    }
                    break;
                }
            }
        }
    }
    if (BFlag(8)) {
        src = sub_02032ea0();
        for (i = 5; i <= 7; i++) {
            arr[i] = src[i];
        }
    }
    sub_02032f4c(arr);
    c1 = g_Battle->counters;
    c2 = g_Battle->counters2;
    for (i = 0; i < 0x39; i++) {
        if (c2->id == 0xFFFF) {
            break;
        }
        if (c1->id == c2->id) {
            sub_0205f300(c1->id, c1->count - c2->count);
            c1++;
            c2++;
        } else {
            sub_0205f300(c2->id, -c2->count);
            c2++;
        }
    }
    for (i = 0; i < 5; i++) {
        v = g_Battle->unk713E[i];
        if (v != 0xFFFF) {
            if (v < 0x8F) {
                sub_0205ecc8(v, 1);
            } else {
                sub_02054050(v);
            }
        }
    }
}

/* 0x02247174: battle teardown (layers, tasks, objects, resources). */
void func_ov02_02247174(void) {
    s32 i;
    BattleLayer *layer;
    layer = &g_Battle->layers[0];
    func_ov02_02228D14(layer);
    sub_0204b934(1, layer->unk218);
    layer = &g_Battle->layers[1];
    func_ov02_02228D14(layer);
    sub_0204b934(0, layer->unk218);
    layer = &g_Battle->layers[2];
    func_ov02_02228D14(layer);
    sub_0204b934(1, layer->unk218);
    layer = &g_Battle->layers[3];
    func_ov02_02228D14(layer);
    sub_0204b934(1, layer->unk218);
    layer = &g_Battle->layers[7];
    func_ov02_02228D14(layer);
    sub_0204b934(1, layer->unk218);
    sub_0204b99c(2, g_Battle->layers[8].unk218);
    func_ov02_0222B0F0();
    sub_021fd070(0);
    sub_021fd070(0x40);
    sub_021fd194();
    sub_020823e8(data_ov02_0218A870.unk18);
    for (i = 0; i < 0x100; i++) {
        if (sub_02058e64(i) != NULL) {
            sub_02058dcc(i);
        }
    }
    func_ov02_0222E09C();
    for (i = 4; i >= 0; i--) {
        func_ov02_0222E108(i);
    }
    for (i = 0; i < 8; i++) {
        sub_02059e38(((TurnCard *)sub_02059764(i))->byte1);
    }
    func_ov02_0222D4D8();
    sub_0204f2b0(1);
    sub_0204f2b0(2);
    sub_0204f2b0(3);
    sub_0204f2b0(4);
    sub_0207ac0c();
    sub_0207ac30();
    for (i = 0; i < 0x38; i++) {
        sub_02051bc4(&g_Battle->unk4E94[i]);
    }
    sub_0203d3dc();
    sub_0204f4dc();
}

/* 0x02247338: end of a link battle: points and results of both players, asks for another battle (step in unk1D) */
void func_ov02_02247338(BattleTask *w)
{
    static TextTemplate data_02254C3C[11] = {
        { 10, 1, 8, 1, { 0, 0, 0, 0 }, 0xFFFF, 6, { 0, 0, 0, 0 }, 6, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 18, 1, 0, 1, { 0, 0, 0, 0 }, 0xFFFF, 0, { 0, 0, 0, 0 }, 10, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 8, 4, 8, 1, { 0, 0, 0, 0 }, 0xFFFF, 6, { 0, 0, 0, 0 }, 8, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 18, 4, 0, 1, { 0, 0, 0, 0 }, 0xFFFF, 0, { 0, 0, 0, 0 }, 10, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 1, 10, 8, 1, { 0, 0, 0, 0 }, 0xFFFF, 6, { 0, 0, 0, 0 }, 16, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 18, 10, 2, 1, { 0, 0, 0, 0 }, 0xFFFF, 0, { 2, 0, 0, 0 }, 10, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 8, 13, 8, 1, { 0, 0, 0, 0 }, 0xFFFF, 6, { 0, 0, 0, 0 }, 8, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 18, 13, 0, 1, { 0, 0, 0, 0 }, 0xFFFF, 0, { 0, 0, 0, 0 }, 8, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 23, 13, 10, 1, { 0, 0, 0, 0 }, 0xFFFF, 0, { 0, 0, 0, 0 }, 4, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 18, 16, 0, 1, { 0, 0, 0, 0 }, 0xFFFF, 0, { 0, 0, 0, 0 }, 8, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
        { 23, 16, 10, 1, { 0, 0, 0, 0 }, 0xFFFF, 0, { 0, 0, 0, 0 }, 4, 2, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0 },
    };
    s32 n;
    Battle *b;
    BattleLayer *bg;
    TextObj *o;
    TextTemplate *q;
    s32 i;
    s32 j;
    u32 t;
    u16 buf[10];
    BgLayerParam p;

    switch (w->unk1D) {
    case 0:
        sub_0204cd5c(0, 0x100, 0x7FFF, 0, 1);
        sub_0204cd5c(0x900, 0x100, 0x7FFF, 0, 1);
        sub_0204cd5c(0xA00, 0x800, 0x7FFF, 0, 1);
        sub_0204cdb4(0, 0x100, 0x7FFF, 0, 1);
        sub_0204cdb4(0x900, 0x100, 0x7FFF, 0, 1);
        sub_0204cdb4(0xA00, 0x800, 0x7FFF, 0, 1);
        g_Battle->unk74C7 = 0;
        g_Battle->unk74C6 = 0;
        w->unk48 = 60;
        w->unk1D++;
        return;
    case 1: {
        BattleLayer *layer;
        if (w->unk48 > 0) {
            w->unk48--;
            return;
        }
        sub_0204becc(0x1C);
        layer = &g_Battle->layers[0];
        func_ov02_02228D14(layer);
        sub_0204b934(1, layer->unk218);
        layer = &g_Battle->layers[1];
        func_ov02_02228D14(layer);
        sub_0204b934(0, layer->unk218);
        layer = &g_Battle->layers[2];
        func_ov02_02228D14(layer);
        sub_0204b934(1, layer->unk218);
        layer = &g_Battle->layers[3];
        func_ov02_02228D14(layer);
        sub_0204b934(1, layer->unk218);
        layer = &g_Battle->layers[7];
        func_ov02_02228D14(layer);
        sub_0204b934(1, layer->unk218);
        sub_0204b99c(2, g_Battle->layers[8].unk218);
        func_ov02_0222B0F0();
        sub_021fd070(0);
        sub_021fd070(0x40);
        sub_021fd194();
        sub_020823e8(data_ov02_0218A870.unk18);
        for (i = 0; i < 0x100; i++) {
            if (sub_02058e64(i) != NULL) {
                sub_02058dcc(i);
            }
        }
        func_ov02_0222E09C();
        for (i = 4; i >= 0; i--) {
            func_ov02_0222E108(i);
        }
        for (i = 0; i < 8; i++) {
            sub_02059e38(((TurnCard *)sub_02059764(i))->byte1);
        }
        func_ov02_0222D4D8();
        sub_0204f2b0(2);
        sub_0204f2b0(3);
        sub_0204f2b0(4);
        w->unk1D++;
        return;
    }
    case 2:
        sub_02049d94(0, 1, 2, 3);
        sub_02049e24(0, 1, 2, 3);
        sub_0204e82c(0, 1);
        sub_020d2ee8(g_Battle->unk74C8 == 0 ? 2 : 3, 0xE, 0xD);
        b = g_Battle;
        bg = &b->layers[0];
        func_ov02_02228CD0(0xBF, bg);
        bg->unk218 = sub_0204a32c(2, -1, bg->out[1]);
        t = sub_0207e2e4(b->layers[0].res[0], bg->out[0]);
        sub_0204cba0(0xB0, t >> 1, bg->out[0]->unkC);
        p.layer = 2;
        p.pal = bg->unk218;
        p.unk4 = 0xB;
        p.x0 = p.y0 = p.unkA = p.unkC = 0;
        p.x1 = 0x20;
        p.y1 = 0x18;
        p.data = &bg->out[2]->unkC;
        p.w = 0x40;
        p.h = 0x20;
        sub_0204a3a4(&p);
        sub_02058b9c(0x21D, 0x28, 0xA8, 0xE, 0, 0);
        sub_02058f10(0);
        sub_02059024(0, 1);
        sub_0204b62c(0, 0, 0);
        sub_0204b62c(1, 0, 0);
        sub_0204b62c(2, 0, 0);
        sub_0204b62c(3, 0, 0);
        sub_0204edbc(0, 2, 0xC);
        sub_0204edbc(6, 3, 0xD);
        sub_0204ef08(0, 4, 0xB);
        sub_0204ef08(6, 5, 0xC);
        sub_0203d354(0);
        if (g_Battle->unk74C8 == 1) {
            n = 0xF;
        } else {
            n = sub_02054030(0) * 20 + 50 - sub_02054030(1) * 10;
        }
        if (sub_020d9b30() == 0) {
            n *= 2;
        }
        sub_020338c4(n);

        o = &g_Battle->unk4E94[0];
        func_ov02_0222CB8C(&data_02254C3C[0], o);
        sub_02051330(o);
        sub_02052a0c(o, sub_0203d40c(0x3C), 0, 0x270F);
        sub_02052474(data_02254C3C[0].x, data_02254C3C[0].y, o);

        o = &g_Battle->unk4E94[1];
        q = &data_02254C3C[1];
        func_ov02_0222CB8C(q, o);
        sub_02051330(o);
        if (g_Battle->unk74C8 == 0) {
            sub_02052a0c(o, (u16 *)g_021357C8.name, 0, 0x270F);
        } else {
            sub_02052a0c(o, sub_0205b340(), 0, 0x270F);
        }
        sub_02052474(q->x, q->y, o);

        o = &g_Battle->unk4E94[2];
        q = &data_02254C3C[2];
        func_ov02_0222CB8C(q, o);
        sub_02051330(o);
        sub_02052a0c(o, sub_0203d40c(0x3D), 0, 0x270F);
        sub_02052474(q->x, q->y, o);

        o = &g_Battle->unk4E94[3];
        q = &data_02254C3C[3];
        func_ov02_0222CB8C(q, o);
        sub_02051330(o);
        if (g_Battle->unk74C8 == 1) {
            sub_02052a0c(o, (u16 *)g_021357C8.name, 0, 0x270F);
        } else {
            sub_02052a0c(o, sub_0205b340(), 0, 0x270F);
        }
        sub_02052474(q->x, q->y, o);

        o = &g_Battle->unk4E94[4];
        q = &data_02254C3C[4];
        func_ov02_0222CB8C(q, o);
        sub_02051330(o);
        sub_02052a0c(o, sub_0203d40c(0x3A), 0, 0x270F);
        sub_02052474(q->x, q->y, o);

        o = &g_Battle->unk4E94[5];
        q = &data_02254C3C[5];
        func_ov02_0222CB8C(q, o);
        sub_02051330(o);
        buf[0] = 0x17;
        sub_0203d86c(n, 4, &buf[1], 0);
        for (i = 0; i < 4; i++) {
            if (buf[i + 1] != 0) {
                j = 0;
                while (1) {
                    buf[j + 1] = buf[i + 1];
                    if (buf[i + 1] == 0xFFFF) {
                        goto done;
                    }
                    i++;
                    j++;
                }
            }
        }
    done:
        sub_02052a0c(o, buf, 0, 0x270F);
        sub_02052474(q->x, q->y, o);

        o = &g_Battle->unk4E94[6];
        q = &data_02254C3C[6];
        func_ov02_0222CB8C(q, o);
        sub_02051330(o);
        sub_02052a0c(o, sub_0203d40c(0x3B), 0, 0x270F);
        sub_02052474(q->x, q->y, o);

        o = &g_Battle->unk4E94[7];
        q = &data_02254C3C[7];
        func_ov02_0222CB8C(q, o);
        sub_02051330(o);
        sub_02052a0c(o, sub_0203d40c(0x3C), 0, 0x270F);
        sub_02052474(q->x, q->y, o);

        o = &g_Battle->unk4E94[8];
        q = &data_02254C3C[8];
        func_ov02_0222CB8C(q, o);
        sub_02051330(o);
        sub_0203d86c(g_Battle->unk74CA, 3, buf, 0);
        sub_02052a0c(o, buf, 0, 0x270F);
        sub_02052474(q->x, q->y, o);

        o = &g_Battle->unk4E94[9];
        q = &data_02254C3C[9];
        func_ov02_0222CB8C(q, o);
        sub_02051330(o);
        sub_02052a0c(o, sub_0203d40c(0x3D), 0, 0x270F);
        sub_02052474(q->x, q->y, o);

        o = &g_Battle->unk4E94[10];
        q = &data_02254C3C[10];
        func_ov02_0222CB8C(q, o);
        sub_02051330(o);
        sub_0203d86c(g_Battle->unk74CC, 3, buf, 0);
        sub_02052a0c(o, buf, 0, 0x270F);
        sub_02052474(q->x, q->y, o);

        sub_0204cca4(0, 0x100, 0x7FFF, 0, 1);
        sub_0204cca4(0x900, 0x100, 0x7FFF, 0, 1);
        sub_0204cca4(0xA00, 0x800, 0x7FFF, 0, 1);
        sub_0204cd00(0, 0x100, 0x7FFF, 0, 1);
        sub_0204cd00(0x900, 0x100, 0x7FFF, 0, 1);
        sub_0204cd00(0xA00, 0x800, 0x7FFF, 0, 1);
        w->unk48 = 60;
        w->unk1D++;
        return;
    case 3:
        if (w->unk48 > 0) {
            w->unk48--;
            return;
        }
        w->unk1D++;
    case 4:
        w->unk2A = 5;
        w->unk1D++;
        return;
    case 5:
        if (sub_020d9a90() == 1) {
            return;
        }
        w->unk1D++;
    case 6:
        if (w->unk2F == 0) {
            return;
        }
        sub_02058eb8(0);
        w->unk1D++;
        return;
    case 7:
        if (!(sub_02080abc() & 0x201) && sub_0202bf7c(0) != 1) {
            return;
        }
        sub_0204bfa4(1);
        sub_0202c1a8(0xBA, 1, -1, 8, 0xF, 4);
        w->unk1D++;
        return;
    case 8:
        switch (sub_0202cbc4()) {
        case 0:
            sub_0202cc2c(0xBB, -1, 2);
            g_Battle->unk74C6 = 1;
            w->unk2A = 3;
            w->unk1D++;
            return;
        case 1:
        case 0x270F:
            sub_0202cc2c(0xBB, -1, 2);
            g_Battle->unk74C6 = 2;
            w->unk2A = 3;
            w->unk1D++;
            return;
        }
        return;
    case 9: {
        Battle *bb = g_Battle;
        if (bb->unk74C7 == 0) {
            return;
        }
        if (bb->unk74C7 == 1 && bb->unk74C6 == 1) {
            bb->unk74C1[0] = 1;
            sub_0202cc2c(0xBC, -1, 2);
        } else {
            bb->unk74C1[0] = 0;
            sub_0202cc2c(0xBD, -1, 2);
        }
        w->unk48 = 0xB4;
        w->unk1D++;
        return;
    }
    case 10:
        if (w->unk48 > 0) {
            w->unk48--;
            return;
        }
        sub_0202cb34();
        w->unk48 = 30;
        w->unk1D++;
        return;
    case 11:
        if (w->unk48 > 0) {
            w->unk48--;
            return;
        }
        sub_0204cd5c(0, 0x100, 0, 0, 1);
        sub_0204cd5c(0x900, 0x100, 0, 0, 1);
        sub_0204cd5c(0xA00, 0x800, 0, 0, 1);
        sub_0204cdb4(0, 0x100, 0, 0, 1);
        sub_0204cdb4(0x900, 0x100, 0, 0, 1);
        sub_0204cdb4(0xA00, 0x800, 0, 0, 1);
        w->unk48 = 60;
        w->unk1D++;
        return;
    case 12: {
        BattleLayer *layer;
        if (w->unk48 == 2) {
            sub_020d2f58();
        }
        if (w->unk48 > 0) {
            w->unk48--;
            return;
        }
        sub_0205b38c();
        for (i = 0; i < 0x100; i++) {
            if (sub_02058e64(i) != NULL) {
                sub_02058dcc(i);
            }
        }
        sub_0207ac0c();
        sub_0207ac30();
        layer = &g_Battle->layers[0];
        func_ov02_02228D14(layer);
        sub_0204b934(2, layer->unk218);
        for (i = 0; i < 0x38; i++) {
            sub_02051bc4(&g_Battle->unk4E94[i]);
        }
        sub_0204f2b0(1);
        sub_0204f2b0(2);
        sub_0204f2b0(3);
        sub_0204f2bc(4);
        sub_0204f2bc(5);
        sub_0203d3dc();
        sub_0204d030(-1);
        sub_0204f4dc();
        w->unk1C = 0x12;
        return;
    }
    case 13:
        w->unk1D = 0xE;
        return;
    case 14:
        sub_0202cb34();
        sub_0204cd5c(0, 0x100, 0, 0, 1);
        sub_0204cd5c(0x900, 0x100, 0, 0, 1);
        sub_0204cd5c(0xA00, 0x800, 0, 0, 1);
        sub_0204cdb4(0, 0x100, 0, 0, 1);
        sub_0204cdb4(0x900, 0x100, 0, 0, 1);
        sub_0204cdb4(0xA00, 0x800, 0, 0, 1);
        w->unk48 = 60;
        w->unk1D = 0xC;
        return;
    }
}

/* 0x02248278: end of the battle without results: fades out and frees everything */
void func_ov02_02248278(BattleTask *work) {
    switch (work->unk1D) {
    case 0:
        sub_02049d94(0, 1, 2, 3);
        sub_0204b62c(0, 0, 0);
        sub_0204e82c(0, 1);
        work->unk1D++;
        break;
    case 1:
        sub_0204cd5c(0, 0x100, 0, 0, 1);
        sub_0204cd5c(0x900, 0x100, 0, 0, 1);
        sub_0204cd5c(0xA00, 0x800, 0, 0, 1);
        sub_0204cdb4(0, 0x100, 0, 0, 1);
        sub_0204cdb4(0x900, 0x100, 0, 0, 1);
        sub_0204cdb4(0xA00, 0x800, 0, 0, 1);
        work->unk48 = 60;
        work->unk1D++;
        break;
    case 2:
        if (work->unk48 > 0) {
            work->unk48--;
            return;
        }
        sub_0205b38c();
        func_ov02_02247174();
        work->unk1C = 0x12;
        break;
    }
}
