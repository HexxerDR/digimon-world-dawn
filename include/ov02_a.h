#ifndef OV02_A_H
#define OV02_A_H
#include "types.h"

typedef volatile u16 vu16;
typedef volatile u32 vu32;

/* 0x28-byte object handled by 0x02051BC4; 0xA4-byte object handled by 0x0205335C / 0x02053444 */
typedef struct Obj28 {
    s32 unk0;          /* 0x00 */
    u16 unk4;          /* 0x04 */
    u16 unk6;          /* 0x06 */
    u8 unk8[2];
    u16 unkA;          /* 0x0A */
    u16 unkC;          /* 0x0C */
    u8 unkE[4];
    u16 unk12;         /* 0x12 */
    u16 unk14;         /* 0x14 */
    u8 unk16[6];
    s32 unk1C;         /* 0x1C */
    s32 unk20;         /* 0x20 */
    u16 unk24;         /* 0x24 */
    s16 unk26;         /* 0x26: s16 (chained u16 = s16 = 0 store gives the mov rN, rN in 0x0222E8C8) */
} Obj28;

typedef struct ObjA4 {
    u8 unk0;           /* 0x00 */
    u8 unk1;           /* 0x01 */
    u16 unk2;          /* 0x02 */
    u8 unk4;           /* 0x04 */
    u8 unk5;           /* 0x05 */
    u8 unk6;           /* 0x06 */
    u8 unk7;
    s32 unk8;          /* 0x08 */
    s32 unkC;          /* 0x0C */
    s32 unk10;         /* 0x10 */
    u16 unk14;         /* 0x14 */
    u16 unk16;         /* 0x16 */
    s16 x;             /* 0x18 */
    s16 y;             /* 0x1A */
    u8 unk1C[0x88];
} ObjA4;

/* Sprite object returned by 0x02058E64 */
typedef struct Sprite {
    u32 flags;         /* 0x00: bit1 visible? */
    u8 unk4[0x14];
    s16 x;             /* 0x18 */
    s16 y;             /* 0x1A */
} Sprite;

/* 16.16 fixed-point value whose integer half is also written directly */
typedef union Fx32 {
    s32 v;
    struct {
        u16 lo;
        s16 hi;
    } h;
} Fx32;

typedef struct FxPair {
    Fx32 x;
    Fx32 y;
} FxPair;

/* Battle unit, 0x220 bytes. Unit 0 lives at 0x02256B68 (= g_Ov02State + 0xA8); units 1.. are
   g_BattleUnits[0..] at 0x02256D88 (0x0222D4D8 picks unit i as i == 0 ? unit0 : g_BattleUnits[i - 1]). */
typedef struct BattleUnit {
    u8 flags;          /* 0x000: bit0 in use, bit1 positioned, bit2/bit3 mode */
    s8 byte1;          /* 0x001 */
    u8 unk2[2];        /* 0x002 */
    u8 state;          /* 0x004 */
    u8 byte5;          /* 0x005 */
    u8 byte6;          /* 0x006 */
    u8 byte7;          /* 0x007 */
    s32 unk8;          /* 0x008 */
    Obj28 obj0C[3];    /* 0x00C, 0x034, 0x05C */
    ObjA4 obj84;       /* 0x084 */
    ObjA4 obj128;      /* 0x128 */
    u16 unk1CC;        /* 0x1CC */
    u16 unk1CE;        /* 0x1CE */
    FxPair pt[9];      /* 0x1D0: nine (x, y) 16.16 positions */
    s32 unk218;        /* 0x218 */
    s32 unk21C;        /* 0x21C */
} BattleUnit;          /* size 0x220 */

extern BattleUnit g_BattleUnits[];

typedef struct Vec2i {
    s32 x;
    s32 y;
} Vec2i;

/* Opaque 4-byte struct passed by value (copied with a single ldr) */
typedef struct Word4 {
    u32 v;
} Word4;

/* Overlay state at 0x02256AC0 (0x2C8 bytes?); a BattleUnit is embedded at +0xA8. */
typedef struct Ov02State {
    u8 unk0;
    u8 unk1;           /* 0x01 */
    u8 unk2[2];
    s32 unk4;          /* 0x04 */
    u8 unk8[0xA0];
    BattleUnit unit0;  /* 0x0A8 */
} Ov02State;

extern Ov02State g_Ov02State;

/* 0x02254540: s16 (x, y) pairs used by the menu drawing at 0x02231AF4 (offset 0x74..0x87) */
typedef struct MenuLayout {
    u8 unk0[0x74];
    s16 pos[5][2];  /* 0x74 */
} MenuLayout;

extern MenuLayout data_02254540;

/* Battle state, pointer at 0x02254440 */
typedef struct BattlePair {
    s16 a;
    u16 b;
} BattlePair;

typedef struct BattleFx {
    u8 active;         /* 0x00: 0 free, 1 shown, 2 show next frame */
    u8 id;             /* 0x01: object id - 0x2C */
    u8 kind;           /* 0x02 */
    u8 unk3;
    ObjA4 obj;         /* 0x04 */
} BattleFx;            /* size 0xA8 */

typedef struct BattlePanel {
    u8 flags;          /* 0x000: bit0 = in use, bit1 = ids/obj loaded */
    s8 slot;           /* 0x001 */
    u8 unk2[2];
    s32 unk4;          /* 0x004: object id */
    s32 unk8;          /* 0x008: object id */
    Obj28 objs[4];     /* 0x00C, 0x034, 0x05C, 0x084 */
    ObjA4 objAC;       /* 0x0AC */
    ObjA4 obj150;      /* 0x150 */
    s16 x;             /* 0x1F4 */
    s16 y;             /* 0x1F6 */
} BattlePanel;         /* size 0x1F8 */

typedef struct ColorPair {
    u16 a;
    u16 b;
} ColorPair;

typedef struct ResHdr {
    u16 w;             /* 0x00 */
    u16 h;             /* 0x02 */
    u8 unk4[8];
    void *unkC;        /* 0x0C: palette / data pointer */
    s32 unk10;         /* 0x10 */
    s32 unk14;         /* 0x14 */
} ResHdr;

/* 0x21C-byte graphics resource block: 4 at battle+0x18 (BG layers 0-3), 9 more at battle+0x88C.
   0x02228CD0 loads res[] and fills out[]; colors[] is the palette that 0x02239878 recolours. */
typedef struct BgRes {
    s32 res[3];        /* 0x000 */
    ResHdr *out[3];    /* 0x00C */
    ColorPair colors[0x80];  /* 0x018 */
    u16 unk218;        /* 0x218: palette / char base returned by 0x0204A32C / 0x0204A368 */
    u16 unk21A;
} BgRes;               /* size 0x21C */

/* Combat unit, 0xD8 bytes, 12 of them at battle+0x2C70 (see notes/code.md) */
/* Part of BattleFighter from +0x08 (0x0222AC3C addresses fighters through it: base battle+0x2C78) */
typedef struct FighterCore {
    s32 species;       /* 0x08 */
    u8 unkC[2];
    u8 level;          /* 0x0E */
    u8 unkF;
    u8 unk10[4];
    s32 hp;            /* 0x14 */
    s32 maxHp;         /* 0x18 */
    s32 mp;            /* 0x1C */
    s32 maxMp;         /* 0x20 */
    u8 unk24[0x34];
    s32 wait;          /* 0x58: 200000 / effective speed */
    s32 counter;       /* 0x5C: counts down by wait */
    u8 unk60[8];
    s16 stats[6][3];   /* 0x68: ATK, DEF, SPI, SPD, HIT, EVA as {base, mod1, mod2 (formation)} */
    u8 unk8C[0x4C];
} FighterCore;

typedef struct ItemSlot {
    u16 id;
    u8 count;
    u8 pad;
} ItemSlot;

typedef struct Pair8 {
    s32 a;
    s32 b;
} Pair8;

typedef struct BattleFighter {
    s8 slot;           /* 0x00: -1 = empty */
    u8 posMask;        /* 0x01: position bits, 0x10 >> column */
    u8 unk2[2];
    s32 uid;           /* 0x04: party uid / enemy id */
    FighterCore core;  /* 0x08 */
} BattleFighter;       /* size 0xD8 */

/* 8-byte entry of the action ring at battle+0x3878 */
typedef struct TurnEntry {
    s8 fighter;        /* 0x00: index into fighters[] */
    u8 unk1[3];
    u32 time;          /* 0x04: the fighter's counter when it was picked */
} TurnEntry;

typedef struct CmdIcon {
    u8 id;
    u8 unk1;
} CmdIcon;

typedef struct FadeSlot {
    u8 id;             /* 0x00 */
    u8 mode;           /* 0x01: 1 = fade in, 2 = fade out, 0 = idle */
    u8 count;          /* 0x02: frames left (of 10) */
} FadeSlot;

typedef struct Battle {
    u8 unk0[4];
    s32 unk4[5];       /* 0x04: per-column ids, 0xFFFF / -1 = empty (0x02229A48) */
    BgRes bgMain[4];   /* 0x0018: BG layers 0-3 */
    u8 unk888[4];
    BgRes bg[9];       /* 0x088C .. 0x1B88 */
    u8 unk1B88[0x2C70 - 0x1B88];
    BattleFighter fighters[12];   /* 0x2C70: slots 0-5 player side, 6-11 enemies */
    CmdIcon icons[5][2];          /* 0x3690: [column][side], id 0 = none */
    ItemSlot items[0x39];         /* 0x36A4: item list copy (id, count) */
    ItemSlot itemsSaved[0x39];    /* 0x3788 */
    s8 formation[2][6];           /* 0x386C: fighter index per side and row, -1 = none */
    TurnEntry turns[200];         /* 0x3878: ring buffer of queued actions */
    u8 unk3EB8[0xE];              /* 0x3EB8: link sync block (14 bytes) */
    u8 unk3EC6[0x43C0 - 0x3EC6];
    u8 randIdx;        /* 0x43C0: next index into randTbl */
    u8 unk43C1;
    u16 randTbl[30];   /* 0x43C2: refilled with Rand(0xFFFF) by 0x02231964 */
    u8 unk43FE[0x47E6 - 0x43FE];
    u8 unk47E6[6][3]; /* 0x47E6 */
    Pair8 unk47F8[6]; /* 0x47F8 */
    s32 unk4828;       /* 0x4828 */
    u8 unk482C[2];     /* 0x482C */
    u8 unk482E;        /* 0x482E */
    u8 unk482F;        /* 0x482F */
    s32 blend0[4];     /* 0x4830: main-screen blend params (BLDCNT 0x04000050) */
    s32 blend1[4];     /* 0x4840: sub-screen blend params (0x04001050) */
    u8 unk4850[0xE];
    u8 unk485E;        /* 0x485E */
    u8 unk485F;        /* 0x485F */
    u16 unk4860;       /* 0x4860 */
    u16 unk4862;       /* 0x4862 */
    Fx32 unk4864;      /* 0x4864 */
    Fx32 unk4868;      /* 0x4868 */
    u16 unk486C;       /* 0x486C */
    u8 unk486E;        /* 0x486E */
    u8 unk486F;        /* 0x486F */
    Fx32 unk4870;      /* 0x4870 */
    Fx32 unk4874;      /* 0x4874 */
    BattlePair pairs[10];  /* 0x4878: free slot when a == -1; b is a countdown */
    u8 unk48A0[4];
    BattlePanel panels[3]; /* 0x48A4 */
    u8 unk4E8C;        /* 0x4E8C */
    u8 unk4E8D;        /* 0x4E8D */
    u8 unk4E8E[6];
    /* 0x4E94: message windows. The alignment is a GUESS: 0x0222CBD0, the only function that
       writes a window field straight through the battle pointer, was compiled with the front-end optimiser off, and a
       written alignment is the only known cause that fits. The ROM doesn't show it directly. */
    Obj28 objs4E94[0x18] __attribute__((aligned(4)));
    u8 unk5254[0x5754 - 0x5254];
    u8 unk5754;        /* 0x5754: number of player-side fighters */
    u8 unk5755;        /* 0x5755 */
    u8 unk5756;        /* 0x5756 */
    u8 unk5757;        /* 0x5757 */
    u8 unk5758[0x6869 - 0x5758];
    u8 unk6869;        /* 0x6869 */
    u8 unk686A;        /* 0x686A */
    u8 unk686B[0x6876 - 0x686B];
    u8 unk6876[12];    /* 0x6876 */
    u8 unk6882[12];    /* 0x6882 */
    u8 unk688E[0x6896 - 0x688E];
    u8 unk6896;        /* 0x6896: palette fade value, bit7 = fading out */
    u8 unk6897;
    BattleFx fx[6];    /* 0x6898 */
    s32 unk6C88;       /* 0x6C88 */
    FadeSlot fades[2]; /* 0x6C8C */
    u8 unk6C92;        /* 0x6C92 */
    u8 unk6C93;        /* 0x6C93 */
    u8 unk6C94[4];
    u8 unk6C98;        /* 0x6C98: bit i = sprite 0x90+i visible */
    u8 unk6C99;
    u8 slotInit[12];   /* 0x6C9A: per slot, display state initialised */
    u8 unk6CA6[0x74C0 - 0x6CA6];
    u8 linkChild;      /* 0x74C0: nonzero on the link-battle side that receives the RNG table */
    u8 unk74C1[5];
    u8 unk74C6;        /* 0x74C6: link sync byte (sent) */
    u8 unk74C7;        /* 0x74C7: link sync byte (received) */
} Battle;

extern Battle *g_Battle;

/* Parameter block for the BG setup calls 0x0204A3D0 / 0x0204A3A4 (built on the stack) */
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


/* Battle task work area (0x118 bytes, created by 0x02227E30 with Battle_StateMachine) */
typedef struct BattleTask {
    u8 unk0[0x1C];
    u8 unk1C;    /* 0x1C */
    u8 unk1D;    /* 0x1D */
    u8 unk1E[2];
    u8 turnHead; /* 0x20: last used index into battle->turns */
    u8 unk21[9];
    u8 unk2A;    /* 0x2A */
    u8 unk2B;    /* 0x2B */
    u8 unk2C;
    u8 unk2D;    /* 0x2D */
    u8 unk2E;    /* 0x2E */
    u8 unk2F;    /* 0x2F */
    u8 unk30[0x14];
    u8 unk44;    /* 0x44 */
} BattleTask;

/* ov02 functions */
void func_ov02_02228E4C(void);
void func_ov02_02228E84(void);

typedef void (*VoidFunc)(void);

/* ARM9 functions */
void func_02058B9C(u16 a, s16 b, s16 c, u16 d, s32 e, s32 f); /* widths from callers (argtypes.py) */
void func_02058EB8(s32 a);
void func_02058F78(s32 a, s32 b, Word4 p, Word4 q, u16 c, u16 d);
void func_02049B28(VoidFunc fn);
void func_02058FFC(u8 id, s16 x, s16 y);
void func_02058DCC(s32 a);
Sprite *func_02058E64(s32 id);
void func_02002860(void *reg, s32 a, s32 b, s32 c, s32 d);
void *func_0205ADF0(s32 a);
s32 func_02081F10(void *out, s32 data);
s32 func_02081E68(void *out, s32 data);
s32 func_02081FB8(void *out, s32 data);
void func_0204A8E0(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void func_0204B934(s32 a, u16 b);
void func_0203D1C0(s32 a);
void func_0204BFA4(s32 a);
void func_0205335C(void *obj);
void func_02051BC4(void *obj);
void func_0203D174(s32 a);
void func_02059860(void *unit);
s16 *func_021FD930(u8 id, s32 b);
void func_02053444(ObjA4 *obj, s32 x, s32 y);
void func_02058F3C(s32 id, s16 x, s16 y);
void func_02059724(void);
u8 GetBattleFlags(void);   /* 0x0205487C */
void func_0202DEAC(void);
void func_0202DF54(void);
void *func_02082320(void (*fn)(void *), s32 size);
void func_020D9A9C(void *a);
s32 func_0205A34C(void);
void func_02053D9C(void);
void func_02000E20(s32 a);
void func_02052F98(ObjA4 *obj);
void func_0204A984(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void func_02058F10(s32 id);
void func_0204B99C(s32 a, u16 b);
void func_020807CC(void);
void func_020C6D28(void *heap, void *p);
void func_0204F2BC(s32 a);
void func_0201A0E8(void *dst, void *src, s32 size);
void func_0204A3A4(BgLayerParam *param);
u16 func_0204A368(s32 layer, s32 b, ResHdr *res);
void func_0204CBB4(s32 pos, u32 w, void *pal);
void func_0204A3D0(BgLayerParam *param);
void func_0204B64C(s32 a, s32 b, s32 c);
void func_02049E24(s32 a, s32 b, s32 c, s32 d);
s32 func_02055D18(s32 species);
u8 *func_0204F2C8(s32 id);
u16 Rand(s32 n);   /* 0x02082090 */
s32 func_02059778(s32 slot);
void func_021FC2A8(void);
void func_021FC63C(s32 a, s32 b);
s32 func_0205489C(void);
void func_021FA900(void);
void func_021FFBB4(void);
void func_021FEFCC(void);
void func_0205FAF0(void);
void func_02081CDC(void);
void func_0204EDBC(s32 a, s32 b, s32 c);
void func_0204EF08(s32 a, s32 b, s32 c);
u8 *GetBaseDigimonData(s32 species);   /* 0x02032BA4 */
u8 func_02054DF8(u8 trait);
u8 TraitEffectValue(u8 trait, s32 b);   /* 0x02054E08 */
void *func_0203D77C(s16 id);
void func_0203D354(s32 a);
void *func_0203D40C(u32 id);
void *func_0203C5E8(void *text);
void func_02051330(Obj28 *obj);
void func_02052A0C(Obj28 *obj, void *text, s32 c, s32 d);
void func_02052474(s16 x, s16 y, Obj28 *obj);
void func_02059024(s32 id, u8 b);
s32 func_02055CA0(s32 id);
void func_02052EC8(ObjA4 *obj);

typedef struct GfxObj {
    u8 unk0[0x12];
    s16 x;             /* 0x12 */
    s16 y;             /* 0x14 */
    u8 unk16[0xA];
    s32 unk20;         /* 0x20 */
    u8 unk24[5];
    u8 infoId;         /* 0x29 */
    s16 unk2A;         /* 0x2A */
    s16 unk2C;         /* 0x2C */
} GfxObj;

typedef struct GfxInfo {
    u8 unk0[6];
    s16 unk6;          /* 0x06 */
    u8 unk8[2];
    s16 unkA;          /* 0x0A */
    u8 unkC[0x1C];
    u8 *data;          /* 0x28 */
} GfxInfo;

GfxObj *func_0204FBDC(s32 id);
GfxInfo *func_0204F4FC(s32 id);
void func_0204ADD4(s32 a, s32 b, s32 x, s32 y, s32 e, void *f, s32 g, s32 h, u16 i);
void func_0205045C(s32 a, s32 x, s32 y, s32 d, s32 e);
void func_0204FF40(s32 id);
void func_0203D86C(s32 value, s32 digits, u16 *out, s32 d);
void func_02052E94(void *obj, u16 *text);
void func_0204E82C(s32 a, s32 b);
u16 func_0204A32C(s32 a, s32 b, ResHdr *res);
u32 func_0207E2E4(s32 res, ResHdr *hdr);
void func_0204CBA0(s32 a, u32 b, void *pal);
void func_0204B62C(s32 a, s16 b, s16 c); /* widths from callers (argtypes.py) */
void func_02049D94(s32 a, s32 b, s32 c, s32 d);
void *func_020D9AA8(void);
s32 func_020D9A90(void);
void func_020D9A84(void *data, s32 size, s32 kind);
void func_020075BC(void *dst, void *src, s32 size);

/* Per-slot battle info returned by 0x02059750 (HP/MP display state) */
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
    Fx32 hpPos;        /* 0x18 */
    Fx32 hpStep;       /* 0x1C */
    Fx32 mpPos;        /* 0x20 */
    Fx32 mpStep;       /* 0x24 */
} BattleSlotInfo;

BattleSlotInfo *func_02059750(s32 slot);
void func_0205353C(ObjA4 *obj);
void func_020590CC(s32 id, u16 b);
u8 *GetPartyDigimon(s32 uid);       /* 0x02032AE4 */
u8 *GetEnemyDigimonData(s32 id);    /* 0x02032C38 */
u8 *func_02053E6C(s32 id);

/* Move data record (0x1C bytes, GetMoveData 0x02032E4C); word at 0x10 holds bitfields */
typedef struct MoveData {
    u8 unk0[0x10];
    union {
        s32 word;      /* 0x10: bit 31 tested as a sign bit */
        struct {
            u8 unk10;
            u8 unk11;
            u8 unk12;
            u8 targets;    /* 0x13: low 5 bits = slot mask, 0x10 >> i */
        } b;
    } u10;
    u8 unk14[8];
} MoveData;

MoveData *GetMoveData(s32 id);       /* 0x02032E4C */
MoveData *func_02032D88(s32 id);
#endif
