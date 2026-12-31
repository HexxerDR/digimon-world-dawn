#ifndef OV03_UTIL_H
#define OV03_UTIL_H
/* Wi-Fi setup screen (ov03, Nintendo's DWC utility): types and functions that several of its files share. OUR OWN
   header, not copied: from our matched definitions and the ROM. The names in the comments and the file borders are those of the
   library; pokebw2 has a newer version of it in lib/dwcutilui. */
#include "types.h"

/* list.c: doubly linked lists; every node starts with its links */
typedef struct Ov03Node {
    struct Ov03Node *prev;
    struct Ov03Node *next;
} Ov03Node;

typedef struct {
    Ov03Node head;
    Ov03Node tail;
} Ov03List;

void func_ov03_0224C3AC(Ov03List *list, void *node); /* DWCi_LSTlPushFront */
void func_ov03_0224C3BC(Ov03List *list, void *node); /* DWCi_LSTlPushBack */
void func_ov03_0224C3CC(void *position, void *node); /* DWCi_LSTlInsert: in front of position */
void func_ov03_0224C408(void *node); /* DWCi_LSTlErase */
void func_ov03_0224C448(Ov03List *list); /* DWCi_LSTlDelete */
Ov03List *func_ov03_0224C46C(void); /* DWCi_LSTlForm */

/* deque.c: stacks of pointers that hand out the items of a pool */
typedef struct {
    u16 capacity;
    u8 head;
    u8 tail;
    void *items[1];
} Ov03Stack;

void *func_ov03_0224AABC(Ov03Stack *stack); /* DWCi_QUElPopBack: the last item, or 0 */
void func_ov03_0224AB14(Ov03Stack *stack, void *item); /* DWCi_QUElPushBack */
Ov03Stack *func_ov03_0224AB98(s32 count, void *first, s32 stride); /* DWCi_QUElFormEx */

/* heap.c */
void func_ov03_0224BAD4(void *pointer); /* DWCi_HEAPlFree_: takes the address of the pointer and clears it */
void *func_ov03_0224BB24(s32 size, s32 align); /* DWCi_HEAPlAllocEx: cleared */
void *func_ov03_0224BB48(s32 size, s32 align); /* DWCi_HEAPlAlloc */

/* task.c: list 0 runs in the main loop, list 1 in the VBlank interrupt */
typedef struct Ov03Task Ov03Task;
typedef void (*Ov03TaskFunc)(Ov03Task *task, void *arg);

void func_ov03_0224CC48(s32 list, Ov03Task *task); /* DWCi_TSKlDeleteEx */
Ov03Task *func_ov03_0224CD08(s32 list, Ov03TaskFunc callback, void *arg, u32 priority); /* DWCi_TSKlForm */
void func_ov03_0224CD24(s32 list); /* DWCi_TSKlAct */

/* obj.c: one entry of the sprite table */
typedef struct {
    u32 attr01;
    u16 attr2;
    u16 rotScale;
} Ov03Oam;

/* objvram.c: a block of sprite characters, in units of 0x80 bytes */
typedef struct Ov03VNode {
    struct Ov03VNode *prev;
    struct Ov03VNode *next;
    u16 pos;
    u16 size;
} Ov03VNode;

/* sub.c */
void func_ov03_0224C960(void); /* clearVram */

/* Library functions in arm9 that arm9_lib.h does not declare; types from the SDK headers */
s32 sub_020011b8(void); /* GX_DisableBankForSubOBJExtPltt: the GX_DisableBank... return the old bank */
s32 sub_020011e0(void); /* GX_DisableBankForSubBGExtPltt */
s32 sub_02001208(void); /* GX_DisableBankForSubOBJ */
s32 sub_0200121c(void); /* GX_DisableBankForSubBG */
s32 sub_02001230(void); /* GX_DisableBankForLCDC */
s32 sub_02001244(void); /* GX_DisableBankForARM7 */
s32 sub_02001258(void); /* GX_DisableBankForClearImage */
s32 sub_0200126c(void); /* GX_DisableBankForTexPltt */
s32 sub_02001280(void); /* GX_DisableBankForTex */
s32 sub_02001294(void); /* GX_DisableBankForOBJExtPltt */
s32 sub_020012b8(void); /* GX_DisableBankForBGExtPltt */
s32 sub_020012dc(void); /* GX_DisableBankForOBJ */
s32 sub_020012f0(void); /* GX_DisableBankForBG */
void sub_02001544(s32 bank); /* GX_SetBankForSubOBJExtPltt */
void sub_020015d0(s32 bank); /* GX_SetBankForSubBGExtPltt */
void sub_0200165c(s32 bank); /* GX_SetBankForSubOBJ */
void sub_020016d8(s32 bank); /* GX_SetBankForSubBG */
void sub_02001784(s32 bank); /* GX_SetBankForLCDC */
void sub_020017a4(s32 bank); /* GX_SetBankForARM7 */
void sub_0200185c(s32 bank); /* GX_SetBankForClearImage */
void sub_0200199c(s32 bank); /* GX_SetBankForTexPltt */
void sub_02001a90(s32 bank); /* GX_SetBankForTex */
void sub_02001c94(s32 bank); /* GX_SetBankForOBJExtPltt */
void sub_02001d4c(s32 bank); /* GX_SetBankForBGExtPltt */
void sub_02001e60(s32 bank); /* GX_SetBankForOBJ */
void sub_02001fcc(s32 bank); /* GX_SetBankForBG */
void sub_0200355c(const void *src, u32 offset, u32 size); /* GXS_LoadOAM */
void sub_020035c4(const void *src, u32 offset, u32 size); /* GX_LoadOAM */
u32 sub_02003988(u32 mask); /* OS_ResetRequestIrqMask: the masks return the old one */
u32 sub_020039bc(u32 mask); /* OS_DisableIrqMask */
u32 sub_02003a04(u32 mask); /* OS_EnableIrqMask */
u32 sub_02003a3c(u32 mask); /* OS_SetIrqMask */
void *sub_02003b08(u32 mask); /* OS_GetIrqFunction */
void sub_02003b94(u32 mask, void *function); /* OS_SetIrqFunction */
void sub_02005ce4(const void *start, u32 size); /* DC_FlushRange */
u32 sub_02006b70(void); /* OS_EnableInterrupts */
void sub_0200748c(const void *src, void *dst, u32 size); /* MIi_CpuCopy32 */
u32 sub_0200d46c(u32 *pattern); /* PM_GetLEDPattern: 0 = done */
u32 sub_0200d4f8(s32 pattern); /* PMi_SendLEDPatternCommand */
s32 sub_0200d5a4(s32 on); /* PM_SetLCDPower */

/* ---- added by  ---- */

/* The SDK's inline functions for one sprite entry (nitro/gx/g2_oam.h), under names of ours */
static inline void Ov03SetObjPosition(Ov03Oam *oam, s32 x, s32 y) /* G2_SetOBJPosition */
{
    oam->attr01 = (oam->attr01 & ~0x01ff00ff) | (y & 0xff) | ((x & 0x1ff) << 16);
}

static inline void Ov03SetObjPriority(Ov03Oam *oam, s32 priority) /* G2_SetOBJPriority */
{
    oam->attr2 = (oam->attr2 & ~0xc00) | (priority << 10);
}

static inline void Ov03SetObjMode(Ov03Oam *oam, s32 mode, s32 cParam) /* G2_SetOBJMode */
{
    oam->attr01 = (oam->attr01 & ~0xc00) | (mode << 10);
    oam->attr2 = (oam->attr2 & ~0xf000) | (cParam << 12);
}

/* task.c */
void func_ov03_0224CC54(s32 list, Ov03Task *task); /* DWCi_TSKlDelete: after the list has run */
void func_ov03_0224CC74(Ov03Task *task, Ov03TaskFunc callback); /* DWCi_TSKlChangeFunc */

/* obj.c */
void func_ov03_0224C4B8(Ov03Oam *p); /* DWCi_OBJlDelete */

/* archive.c */
void *func_ov03_02249F1C(const char *path, u32 *size, s32 align); /* DWCi_ARClReadEx */
void func_ov03_02249EE0(void *data); /* DWCi_ARClRelease */

/* cell.c: a run of sprite entries on its screen's list */
typedef struct Ov03Cell {
    struct Ov03Cell *prev;
    struct Ov03Cell *next;
    Ov03Oam *oam;
    u8 count;
} Ov03Cell;

/* index: one entry of the run, or all of them if it is negative */
void func_ov03_0224A320(Ov03Cell *cell, s32 index, s32 *x, s32 *y); /* DWCi_CELLlGetPosition */
void func_ov03_0224A358(Ov03Cell *cell, s32 index, s32 priority); /* DWCi_CELLlSetPriority */
void func_ov03_0224A3CC(Ov03Cell *cell, s32 index, s32 x, s32 y); /* DWCi_CELLlSetPosition */
void func_ov03_0224A4D8(Ov03Cell *cell, s32 index, s32 mode, s32 cParam); /* DWCi_CELLlSetPalette */
void func_ov03_0224A560(Ov03Cell *cell, s32 index, s32 effect, s32 rsParam); /* DWCi_CELLlSetEffect */
Ov03Oam *func_ov03_0224A620(Ov03Cell *cell, s32 index); /* DWCi_CELLlGetObj */
void func_ov03_0224A62C(Ov03Cell *cell); /* DWCi_CELLlDelete */
Ov03Cell *func_ov03_0224A6B8(s32 screen, s32 count, s32 fromFront); /* DWCi_CELLlForm */

/* cellinfo.c */
Ov03Cell *func_ov03_0224A950(s32 screen, s32 cell, s32 fromFront); /* DWCi_CEINlSetExCell */
Ov03Oam *func_ov03_0224A998(s32 screen, s32 cell); /* DWCi_CEINlSetExObj */
void func_ov03_0224A9D0(s32 screen, s32 cell, Ov03Oam *oam); /* DWCi_CEINlSet */

/* foundation.c: points and rectangles (left, top, right, bottom) */
typedef struct {
    u16 x;
    u16 y;
} Ov03Point;

typedef struct {
    u16 left;
    u16 top;
    u16 right;
    u16 bottom;
} Ov03Rect;

void func_ov03_0224B6B8(const Ov03Point *position, const Ov03Point *size, Ov03Rect *rect); /* DWCi_Coord2Rect */

/* input.c */
BOOL func_ov03_0224BDF8(const Ov03Rect *rect); /* DWCi_TPlCheckTrigger */

/* font.c */
typedef struct Ov03Text Ov03Text;

void func_ov03_0224AF54(Ov03Text *text); /* DWCi_FNTlRenewBg */
void func_ov03_0224B034(Ov03Text *text, s32 x, s32 y, s32 w, s32 h, s32 cl, u32 flags, const void *str); /* DWCi_FNTlDrawRect */
void func_ov03_0224B178(Ov03Text *text, s32 x, s32 y, s32 cl, u32 flags, const void *str); /* DWCi_FNTlDraw */
void func_ov03_0224B1A0(s32 screen); /* DWCi_FNTlDeleteBgLcd */
Ov03Text *func_ov03_0224B334(s32 screen, s32 font); /* DWCi_FNTlFormBgEx */

/* message.c */
typedef struct {
    const u32 *offsets;
    u8 *text;
    void *file;
} Ov03Msg;

u16 *func_ov03_02234070(Ov03Msg *msg, s32 index, s32 slot, s32 value); /* DWCi_MSGlGetEx: value is written as a digit at slot */
u16 *func_ov03_022340AC(Ov03Msg *msg, s32 index); /* DWCi_MSGlGet */
extern Ov03Msg *data_02253A7C; /* sceneinit.c, gDWCUtilMsg: the messages of the utility's language */

/* button.c: the row of buttons at the bottom of the main screen */
void func_ov03_0222F7C8(void); /* DWCi_BTNlDisable */
void func_ov03_0222F7E0(void); /* DWCi_BTNlEnable */
BOOL func_ov03_0222F7F8(void); /* DWCi_BTNlIsEnd */
void func_ov03_0222F824(s32 state); /* DWCi_BTNlSetForce */
void func_ov03_0222F838(s32 state); /* DWCi_BTNlSet */
s32 func_ov03_0222F858(void); /* DWCi_BTNlGet: -2 sliding in, -1 none, else the button pressed */
void func_ov03_0222F86C(void); /* DWCi_BTNlEnd */
void func_ov03_0222F89C(s32 variant); /* DWCi_BTNlInit */

/* comment.c: a message on the sub screen */
BOOL func_ov03_0222F998(void); /* DWCi_COMMENTlDelete */
BOOL func_ov03_0222F9DC(s32 msgIndex, s32 slot, s32 value); /* DWCi_COMMENTlDispEx */
void func_ov03_0222FAB8(void); /* DWCi_COMMENTlInit */

/* common.c */
u32 func_ov03_0222FACC(void); /* DWCi_CMNlFontFlag */
void func_ov03_0222FAEC(const void *str, s32 msgIndex); /* DWCi_CMNlMsgNameDraw */
void func_ov03_0222FBB4(s32 msgIndex); /* DWCi_CMNlMsgDraw */
void func_ov03_0222FC30(s32 variant); /* DWCi_CMNlButton */
void func_ov03_0222FC68(s32 variant); /* DWCi_CMNlStep */
s32 func_ov03_0222FCB8(const char *path, void (*upload)(const void *src, u32 offset, u32 size)); /* DWCi_CMNlLoadResource; s32 although it
 * returns nothing: 0223E678 matches only so; ACWW's version of the library has it like this too */
char *func_ov03_0222FD00(const char *path); /* DWCi_Char: with the language's letter as the sixth character */

/* main.c */
u8 func_ov03_02233A78(void); /* DWCi_Language */
void func_ov03_02233AC4(u32 *value0, u32 *value1); /* DWCi_GetParam_ */

/* step.c */
void func_ov03_02245364(s32 step); /* DWCi_STEPlChange */
void func_ov03_02245904(s32 step); /* DWCi_STEPlBegin */

/* Library functions in arm9 */
s32 sub_02000d40(s32 a, s32 b); /* FX_ModS32 */
s32 sub_02000d98(s32 a, s32 b); /* FX_DivS32 */

static inline void Ov03SetObjEffect(Ov03Oam *oam, s32 effect, s32 rsParam) /* G2_SetOBJEffect */
{
    oam->attr01 = (oam->attr01 & ~0x3e000300) | effect | (rsParam << 25);
}

/* G2_GetOBJPosition. The callers hand over the address of an s32 as (u32 *), as in the public version: without that the compiler
 * keeps x and y in registers, the ROM has them on the stack. */
static inline void Ov03GetObjPosition(const Ov03Oam *oam, u32 *x, u32 *y)
{
    *x = (oam->attr01 & 0x01ff0000) >> 16;
    *y = oam->attr01 & 0xff;
}

/* foundation.c */
extern const Ov03Rect data_0225027C; /* DWCi_R_SCR: the whole touch screen */

/* input.c; keys are the SDK's PAD_ bits */
BOOL func_ov03_0224BD20(const Ov03Rect *rect); /* DWCi_TPlCheckRelease */
BOOL func_ov03_0224BE64(const Ov03Rect *rect); /* DWCi_TPlCheck */
BOOL func_ov03_0224BED0(u16 keys); /* DWCi_IPTlCheckRelease */
BOOL func_ov03_0224BEF4(u16 keys); /* DWCi_IPTlCheckRepeat */
BOOL func_ov03_0224BF18(u16 keys); /* DWCi_IPTlCheckTrigger */

/* font.c: text in sprites */
void func_ov03_0224AF84(Ov03Text *text, s32 x, s32 y, Ov03Cell *cell, s32 priority); /* DWCi_FNTlDisp */
void func_ov03_0224B4BC(Ov03Text *text); /* DWCi_FNTlDelete */
Ov03Text *func_ov03_0224B4E8(s32 screen, s32 width, s32 height, s16 fromFront, s32 *objCount, s32 font); /* DWCi_FNTlFormEx */

/* setting.c: the connection being edited; only what is known so far */
typedef struct {
    u8 connection[0xf0];
    u8 netmask[4]; /* 0xf0 */
    u8 index; /* 0xf4 */
    u8 autoAddress; /* 0xf5 */
    u8 autoDns; /* 0xf6 */
} Ov03SettingsEdit;

Ov03SettingsEdit *func_ov03_02244CA8(void); /* DWCi_SETTIGNlGet */

/* sound.c */
void func_ov03_02244D90(s32 seq); /* DWCi_SNDlPlay */

/* focus.c: button sprites on the main screen */
void func_ov03_0222FD60(void); /* DWCi_FOCUSlDelete */
void func_ov03_0222FDA0(s32 x0, s32 x1, s32 y0, s32 y1); /* DWCi_FOCUSlDisp4 */
void func_ov03_0222FE8C(s32 pair, s32 x0, s32 x1, s32 y); /* DWCi_FOCUSlDisp */
void func_ov03_0222FF48(void); /* DWCi_FOCUSlEnd */
void func_ov03_0222FF68(void); /* DWCi_FOCUSlInit */

/* headline.c: the highlight on BG 1 of the main screen */
void func_ov03_0222FFD0(void); /* DWCi_HLlLoadList */
void func_ov03_0222FFF0(void); /* DWCi_HLlLoadSet */
void func_ov03_02230010(s32 index); /* DWCi_HLlLoad */
void func_ov03_0223006C(void); /* DWCi_HLlEnd */
void func_ov03_02230080(void); /* DWCi_HLlInit */

/* icon.c: the signal strength */
void func_ov03_022301D8(void); /* DWCi_ICONlEnd */
void func_ov03_02230224(s32 set); /* DWCi_ICONlInit */

/* keyboard.c */
BOOL func_ov03_02231D0C(void); /* DWCi_KBlIsInit */
void func_ov03_02231D28(u8 enabled); /* DWCi_KBlSetInput */
void func_ov03_02231D3C(u8 enabled); /* DWCi_KBlSetErase */
u8 func_ov03_02231D50(void); /* DWCi_KBlGet */
void func_ov03_02231D64(void); /* DWCi_KBlEnd */
void func_ov03_02231DA0(void); /* DWCi_KBlInit */

/* keyboard10.c: the number pad */
BOOL func_ov03_02233400(void); /* DWCi_KB10lIsInit */
void func_ov03_0223341C(u8 enabled); /* DWCi_KB10lSetShift */
void func_ov03_02233430(u8 enabled); /* DWCi_KB10lSetInput */
void func_ov03_02233444(u8 enabled); /* DWCi_KB10lSetErase */
u8 func_ov03_02233458(void); /* DWCi_KB10lGet */
void func_ov03_0223346C(void); /* DWCi_KB10lEnd */
void func_ov03_022334A8(void); /* DWCi_KB10lInit */

/* main.c */
u32 func_ov03_02233A60(void); /* DWCi_Entry: the screen the utility starts with */
void func_ov03_02233A2C(void); /* DWCi_EndUtility */
BOOL func_ov03_02233A40(u32 mask); /* DWCi_Flag */
void func_ov03_02233A88(s32 *value2, s32 *value3); /* DWCi_GetParam2_ */
void func_ov03_02233AB0(s32 value2, s32 value3); /* DWCi_SetParam2_ */
void func_ov03_02233AEC(u32 value0, u32 value1); /* DWCi_SetParam_ */
void func_ov03_02233B00(void (*update)(void)); /* DWCi_ChangeScene */

/* heap.c */
void func_ov03_0224BA8C(void *p); /* DWCi_HEAPlFree2 */
void func_ov03_0224BB94(void); /* DWCi_HEAPlEnd */
void func_ov03_0224BBC0(void *work); /* DWCi_HEAPlInit */

/* what main.c starts and ends */
void func_ov03_0224A0E4(void); /* DWCi_ARClEnd */
void func_ov03_0224A170(void); /* DWCi_ARClInit */
void func_ov03_0224A82C(void); /* DWCi_CELLlEnd */
void func_ov03_0224A87C(void); /* DWCi_CELLlInit */
void func_ov03_0224AEF0(void); /* DWCi_EFFlEnd */
void func_ov03_0224AF04(void); /* DWCi_EFFlInit */
void func_ov03_0224B5C4(void); /* DWCi_FNTlEnd */
void func_ov03_0224B614(void); /* DWCi_FNTlInit */
void func_ov03_0224C204(void); /* DWCi_IPTlEnd */
void func_ov03_0224C238(void); /* DWCi_IPTlInit */
void func_ov03_0224C2E4(void); /* DWCi_ITRlEnd */
void func_ov03_0224C32C(void); /* DWCi_ITRlIntr */
void func_ov03_0224C548(void); /* DWCi_OBJlEnd */
void func_ov03_0224C5C8(void); /* DWCi_OBJlInit */
void func_ov03_0224C828(void); /* DWCi_OVRlInit */
void func_ov03_0224CDEC(void); /* DWCi_TSKlEnd */
void func_ov03_0224CE38(void); /* DWCi_TSKlInit */
void func_ov03_02244DB4(void); /* DWCi_SNDlEnd */
void func_ov03_02244DE4(void); /* DWCi_SNDlInit */

/* input.c */
void func_ov03_0224BC00(void); /* DWCi_IPTlCheckFold: sleeps while the console is closed */
void func_ov03_0224C1EC(void); /* DWCi_IPTlRead */

/* sub.c */
void func_ov03_0224C914(void); /* DWCi_SetLedNormal */
void func_ov03_0224C924(void); /* DWCi_SetLedWireless */
void func_ov03_0224C9EC(void); /* DWCi_RepairVram */
void func_ov03_0224CB28(void); /* DWCi_ClearVram */

/* effect.c: fades of a screen (type 2: from white, 3: to white) */
BOOL func_ov03_0224AC50(s32 frames); /* DWCi_EFFlWait: 0 = a fade is still running */
BOOL func_ov03_0224ADEC(s32 type, s32 screen, s32 planes, s32 frames); /* DWCi_EFFlFade: 0 = still running */
s32 func_ov03_0224AECC(s32 screen); /* DWCi_EFFlCheck: 0 = nothing is running */

/* graphics.c: screen 0 is the main one; planes: bits 0 to 3 the backgrounds, bit 4 the sprites */
void func_ov03_0224B9DC(s32 screen, s32 planes); /* DWCi_GXlInvisible */
void func_ov03_0224BA38(s32 screen, s32 planes); /* DWCi_GXlVisible */

/* cellinfo.c: the cells of a screen */
void func_ov03_0224AA64(s32 screen); /* DWCi_CEINlRelease */
void func_ov03_0224AA8C(s32 screen, const char *path); /* DWCi_CEINlRead */

/* task.c */
void func_ov03_0224CBE4(s32 list, s32 operation); /* DWCi_TSKlOperate */

/* message.c */
void func_ov03_022340CC(Ov03Msg *msg); /* DWCi_MSGlRelease */
Ov03Msg *func_ov03_022340F8(const char *path); /* DWCi_MSGlRead */
void func_ov03_0223415C(void); /* DWCi_MSGlEnd */
void func_ov03_02234170(void); /* DWCi_MSGlInit */

/* libaoss.c */
s32 func_ov03_02233850(void); /* DWCi_AOSSlStart */
void func_ov03_022338C0(BOOL saveKeys); /* DWCi_AOSSlEnd */
void func_ov03_0223391C(void); /* DWCi_AOSSlInit */

/* move.c: what the callback is told */
enum { OV03_MOVE_ENTERED, OV03_MOVE_CHILD_LEFT, OV03_MOVE_DONE, OV03_MOVE_ENDED, OV03_MOVE_FAILED };
typedef void (*Ov03MoveCallback)(s32 event);

const void *func_ov03_02234460(void); /* DWCi_MOVlGetChild: the SDK's MBUserInfo */
void func_ov03_0223447C(void); /* DWCi_MOVlAdmitChild */
void func_ov03_02234488(Ov03MoveCallback callback); /* DWCi_MOVlChangeCallback */
BOOL func_ov03_022344A0(void); /* DWCi_MOVlIsEnd */
void func_ov03_022344F8(void); /* DWCi_MOVlEnd */
void func_ov03_02234518(Ov03MoveCallback callback); /* DWCi_MOVlInit */

/* rakuraku.c */
void func_ov03_0223463C(void); /* DWCi_RAKUlSetResult */
s32 func_ov03_02234668(void); /* DWCi_RAKUlGetState */
void func_ov03_02234724(void); /* DWCi_RAKUlEnd */
void func_ov03_02234750(void); /* DWCi_RAKUlInit */

/* setting.c */
void func_ov03_02244450(const void *keys); /* DWCi_SETTINGlSetAoss */
void func_ov03_02244568(const void *result); /* DWCi_SETTINGlSetRaku */
void func_ov03_02244CBC(void); /* DWCi_SETTIGNlEnd */
void func_ov03_02244CD0(void); /* DWCi_SETTIGNlInit */

/* screen.c */
void func_ov03_02243320(const void *palette, s32 from, s32 to); /* DWCi_SCREENlCopyPalette: one row */

/* step.c */
void func_ov03_02244EC8(s32 step); /* DWCi_STEPlChangeScr */

/* setting.c */
void func_ov03_0224434C(void); /* DWCi_SETTINGlEraseAll */

/* window.c: a question over the screen */
BOOL func_ov03_022469C4(void); /* DWCi_WINlIsInit */
s32 func_ov03_022469E0(void); /* DWCi_WINlGet: 0 = first button, 1 = second, else none yet */
void func_ov03_022469F4(void); /* DWCi_WINlEnd */
void func_ov03_02246A40(s32 msgIndex, s32 a1, s32 a2, s32 a3, s32 a4); /* DWCi_WINlInitEx */

/* the scenes: each is handed to 02233B00 */
void func_ov03_022355C8(void); /* DWCi_SceneOptErase */
void func_ov03_022358A0(void); /* sceneopterase1.c: erases the settings */
void func_ov03_02235DB0(void); /* DWCi_SceneOptInfo */
void func_ov03_02234840(void); /* DWCi_SceneEnd */
void func_ov03_02234954(void); /* DWCi_SceneInit */
void func_ov03_022350F8(void); /* DWCi_SceneMenu */
void func_ov03_022364EC(void); /* DWCi_SceneOptMenu */
void func_ov03_02241258(void); /* DWCi_SceneSetSelectAp */

/* Library functions in arm9 */
void sub_0200349c(const void *src, u32 offset, u32 size); /* GXS_LoadOBJ */
void sub_020034fc(const void *src, u32 offset, u32 size); /* GX_LoadOBJ */
void sub_02004b48(u32 milliseconds); /* OS_Sleep */
u16 sub_020065c8(void); /* OS_IsTickAvailable */
u16 sub_020069fc(void); /* OS_IsAlarmAvailable */
s32 sub_020a9c38(void *work); /* DWC_BM_Init */

/* Library function in arm9 */
void sub_020074f0(const void *src, void *dst, u32 size); /* MIi_CpuCopyFast */

/* ---- added by w5lo2: the one-touch setups of the DWC utility (aoss.c, aosslink.c, apc.c, atermset.c; THUMB code) ---- */

/* SDK objects that are only passed on; sizes from .bss and the stack frames */
typedef struct {
    u32 words[8];
} Ov03MessageQueue; /* OSMessageQueue */

typedef struct {
    u32 words[11];
} Ov03Alarm; /* OSAlarm */

/* wm.h, WMBssDesc: the description of an access point that a scan found */
typedef struct {
    u16 length;
    u16 rssi;
    u8 bssid[6]; /* 0x04 */
    u16 ssidLength; /* 0x0a */
    u8 ssid[0x20]; /* 0x0c */
    u16 capaInfo; /* 0x2c */
    u16 rateSetBasic;
    u16 rateSetSupport;
    u16 beaconPeriod;
    u16 dtimPeriod;
    u16 channel; /* 0x36 */
    u8 unk38[0xc0 - 0x38];
} Ov03BssDesc;

/* soc.h: addresses and ports are big endian */
typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} Ov03SockAddr; /* SOCSockAddrIn */

typedef struct {
    s32 fd;
    s16 events;
    s16 revents;
} Ov03PollFd; /* SOCPollFD */

typedef struct {
    u16 vendor;
    u16 version;
    void *(*alloc)(u32 name, s32 size);
    void (*free)(u32 name, void *p, s32 size);
    u32 flag;
    u32 addr; /* 0x10 */
    u32 netmask;
    u32 router;
    u32 dns1;
    u32 dns2;
    s32 timeWaitBuffer; /* 0x24 */
    s32 reassemblyBuffer;
    s32 mtu;
    s32 rwin;
    s32 unk34[2];
    const char *peerId; /* 0x3c */
    const char *password;
    const char *serviceName;
    const char *hostName;
    s32 unk4C[3];
} Ov03SocConfig; /* SOCConfig */

/* apc.c: the wrapper around the wireless connection manager; the callback is told one of these */
enum {
    OV03_WCM_UNKNOWN = 1,
    OV03_WCM_FAILED,
    OV03_WCM_TERMINATED, /* this one and the next only from the copy in atermset.c */
    OV03_WCM_SEARCH_AROUND,
    OV03_WCM_FOUND_AP,
    OV03_WCM_STARTED,
    OV03_WCM_SEARCHING = 8,
    OV03_WCM_SEARCH_FAILED,
    OV03_WCM_SEARCH_ENDED,
    OV03_WCM_END_SEARCH_FAILED,
    OV03_WCM_CONNECTED,
    OV03_WCM_CONNECT_FAILED,
    OV03_WCM_DISCONNECTED,
    OV03_WCM_DISCONNECT_FAILED,
    OV03_WCM_CLEANED_UP = 20
};
typedef void (*Ov03WcmCallback)(s32 event, s32 param);

s32 func_ov03_0222AA98(Ov03WcmCallback callback, void *work, u32 size); /* APC_Init */
s32 func_ov03_0222AB90(const void *ap, const void *wep, u32 option); /* APC_Connect */
s32 func_ov03_0222AC40(void); /* APC_End */
s32 func_ov03_0222ACA8(void); /* APC_Disconnect */
s32 func_ov03_0222ACE8(void); /* APC_SearchEnd */
s32 func_ov03_0222AD2C(const u8 *bssid, const u8 *essid, s32 length, u32 option); /* APC_SearchStart */
s32 func_ov03_0222AE40(u8 *dst, s32 max); /* APC_GetAPList */

/* aosslink.c: the access points for aoss.c */
typedef struct {
    u32 ssidLength;
    u8 ssid[0x20]; /* 0x04 */
    u32 channel; /* 0x24 */
    u32 noise[2];
    u8 bssid[6]; /* 0x30 */
    u32 rateCount; /* 0x38 */
    u8 rates[16];
    u32 beaconPeriod; /* 0x4c */
    u32 capability; /* 0x50: 1 = infrastructure, 2 = ad hoc */
} Ov03AossAp;

typedef struct {
    u32 count;
    Ov03AossAp aps[1];
} Ov03AossApList;

typedef struct {
    u32 connected;
    Ov03AossAp ap;
} Ov03AossLink;

typedef struct {
    u32 ssidLength;
    u8 ssid[0x20]; /* 0x04 */
    u32 authAlgo; /* 0x24 */
    u32 keyLength; /* 0x28 */
    u8 key[0x10]; /* 0x2c */
} Ov03AossTarget;

extern void *(*data_022522EC)(u32 size); /* aosslink.c, gAossApAlloc */
extern void (*data_022522F8)(void *p); /* aosslink.c, gAossApFree */
s32 func_ov03_0222A40C(s32 mode); /* AOSSi_Status */
void func_ov03_0222A428(u32 milliseconds); /* AOSSi_Sleep */
s32 func_ov03_0222A430(const Ov03AossTarget *target, Ov03AossLink *link); /* AOSSi_WLANConnect: 0 = connected */
s32 func_ov03_0222A614(Ov03AossApList **list); /* AOSSi_WLANGetBSSList: 0 = done */
s32 func_ov03_0222A7A4(void); /* AOSSi_Disconnect: 0 = done */

/* Library functions and data in arm9 */
extern u32 data_021f34a0; /* CPSMyIp */
s32 sub_020058a0(Ov03MessageQueue *queue, s32 *message, s32 block); /* OS_ReceiveMessage */
s32 sub_0200594c(Ov03MessageQueue *queue, s32 message, s32 block); /* OS_SendMessage */
void sub_020059f4(Ov03MessageQueue *queue, s32 *messages, s32 count); /* OS_InitMessageQueue */
void sub_0200679c(Ov03Alarm *alarm); /* OS_CancelAlarm */
void sub_02006834(Ov03Alarm *alarm, unsigned long long ticks, void (*handler)(s32 arg), s32 arg); /* OS_SetAlarm */
void sub_020069ec(Ov03Alarm *alarm); /* OS_CreateAlarm */
void sub_02084f54(void); /* WCM_ClearApList */
s32 sub_0208d7ec(Ov03PollFd *fds, u32 count, unsigned long long ticks); /* SOC_Poll */
s32 sub_0208d9f4(void); /* SOC_Cleanup */
s32 sub_0208da00(const Ov03SocConfig *config); /* SOC_Startup */
s32 sub_0208def8(s32 sock); /* SOC_Close */
s32 sub_0208df10(s32 sock, const void *buffer, s32 size, s32 flags, const Ov03SockAddr *to); /* SOC_SendTo */
s32 sub_0208dfc0(s32 sock, void *buffer, s32 size, s32 flags, Ov03SockAddr *from); /* SOC_RecvFrom */
s32 sub_0208e0e4(s32 sock, const Ov03SockAddr *addr); /* SOC_Bind */
s32 sub_0208e110(s32 domain, s32 type, s32 protocol); /* SOC_Socket */

/* the wireless connection manager WCM (types as in apc.c) */
typedef struct {
    s32 dma;
    void *apBuffer;
    s32 apBufferSize;
    s32 apBufferMode;
} Ov03WcmConfig;

typedef struct {
    s16 type;
    s16 result;
} Ov03WcmNotice;

#define OV03_WCM_ACCEPTED 3
#define OV03_WCM_WORK_SIZE 0x2300

s32 sub_02083f04(void); /* WCM_DisconnectAsync */
s32 sub_0208403c(void *ap, void *wep, u32 option); /* WCM_ConnectAsync */
s32 sub_0208450c(const u8 *bssid, const u8 *essid, u32 option); /* WCM_SearchAsync */
s32 sub_02084544(void); /* WCM_CleanupAsync */
s32 sub_02084650(Ov03WcmConfig *config, void (*notify)(Ov03WcmNotice *notice)); /* WCM_StartupAsync */
s32 sub_02084888(void); /* WCM_Finish */
s32 sub_020848fc(void *work, u32 size); /* WCM_Init */
void *sub_02084dd4(u16 index); /* WCM_PointApList */
s32 sub_02084e4c(s32 lock); /* WCM_LockApList */
s32 sub_02084ee8(void); /* WCM_CountApList */
extern const u8 data_0211BA28[6]; /* any BSSID */
extern const u8 data_0211BA30[0x20]; /* any ESSID */

/* threads and mutexes of the SDK; sizes from the SDK's structs, both only passed on */
typedef struct {
    u32 words[0x30];
} Ov03Thread; /* OSThread */

typedef struct {
    u32 words[6];
} Ov03Mutex; /* OSMutex */

s32 sub_02004a58(void); /* OS_IsThreadAvailable */
void sub_02004db8(Ov03Thread *thread); /* OS_WakeupThreadDirect */
s32 sub_02004ec0(Ov03Thread *thread); /* OS_IsThreadTerminated */
void sub_02004ed4(Ov03Thread *thread); /* OS_JoinThread */
void sub_02005104(Ov03Thread *thread, void (*func)(void *arg), void *arg, void *stack, u32 stackSize, u32 priority); /* OS_CreateThread */
void sub_02005b28(Ov03Mutex *mutex); /* OS_UnlockMutex */
void sub_02005b98(Ov03Mutex *mutex); /* OS_LockMutex */
unsigned long long sub_02006490(void); /* OS_GetTick */

s32 sub_0201a1c0(const void *a, const void *b, u32 size); /* memcmp */
u32 sub_0208d3b8(void); /* SOCL_GetHostID */
void sub_0208d8b4(u32 value, u8 *bytes); /* SOC_U32to4U8 */

#endif
