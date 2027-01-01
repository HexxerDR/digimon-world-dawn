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

void DWCi_LSTlPushFront(Ov03List *list, void *node); /* DWCi_LSTlPushFront */
void DWCi_LSTlPushBack(Ov03List *list, void *node); /* DWCi_LSTlPushBack */
void DWCi_LSTlInsert(void *position, void *node); /* DWCi_LSTlInsert: in front of position */
void DWCi_LSTlErase(void *node); /* DWCi_LSTlErase */
void DWCi_LSTlDelete(Ov03List *list); /* DWCi_LSTlDelete */
Ov03List *DWCi_LSTlForm(void); /* DWCi_LSTlForm */

/* deque.c: stacks of pointers that hand out the items of a pool */
typedef struct {
    u16 capacity;
    u8 head;
    u8 tail;
    void *items[1];
} Ov03Stack;

void *DWCi_QUElPopBack(Ov03Stack *stack); /* DWCi_QUElPopBack: the last item, or 0 */
void DWCi_QUElPushBack(Ov03Stack *stack, void *item); /* DWCi_QUElPushBack */
Ov03Stack *DWCi_QUElFormEx(s32 count, void *first, s32 stride); /* DWCi_QUElFormEx */

/* heap.c */
void DWCi_HEAPlFree_(void *pointer); /* DWCi_HEAPlFree_: takes the address of the pointer and clears it */
void *DWCi_HEAPlAllocEx(s32 size, s32 align); /* DWCi_HEAPlAllocEx: cleared */
void *DWCi_HEAPlAlloc(s32 size, s32 align); /* DWCi_HEAPlAlloc */

/* task.c: list 0 runs in the main loop, list 1 in the VBlank interrupt */
typedef struct Ov03Task Ov03Task;
typedef void (*Ov03TaskFunc)(Ov03Task *task, void *arg);

void DWCi_TSKlDeleteEx(s32 list, Ov03Task *task); /* DWCi_TSKlDeleteEx */
Ov03Task *DWCi_TSKlForm(s32 list, Ov03TaskFunc callback, void *arg, u32 priority); /* DWCi_TSKlForm */
void DWCi_TSKlAct(s32 list); /* DWCi_TSKlAct */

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
void clearVram(void); /* clearVram */

/* Library functions in arm9 that arm9_lib.h does not declare; types from the SDK headers */
s32 GX_DisableBankForSubOBJExtPltt(void); /* GX_DisableBankForSubOBJExtPltt: the GX_DisableBank... return the old bank */
s32 GX_DisableBankForSubBGExtPltt(void); /* GX_DisableBankForSubBGExtPltt */
s32 GX_DisableBankForSubOBJ(void); /* GX_DisableBankForSubOBJ */
s32 GX_DisableBankForSubBG(void); /* GX_DisableBankForSubBG */
s32 GX_DisableBankForLCDC(void); /* GX_DisableBankForLCDC */
s32 GX_DisableBankForARM7(void); /* GX_DisableBankForARM7 */
s32 GX_DisableBankForClearImage(void); /* GX_DisableBankForClearImage */
s32 GX_DisableBankForTexPltt(void); /* GX_DisableBankForTexPltt */
s32 GX_DisableBankForTex(void); /* GX_DisableBankForTex */
s32 GX_DisableBankForOBJExtPltt(void); /* GX_DisableBankForOBJExtPltt */
s32 GX_DisableBankForBGExtPltt(void); /* GX_DisableBankForBGExtPltt */
s32 GX_DisableBankForOBJ(void); /* GX_DisableBankForOBJ */
s32 GX_DisableBankForBG(void); /* GX_DisableBankForBG */
void GX_SetBankForSubOBJExtPltt(s32 bank); /* GX_SetBankForSubOBJExtPltt */
void GX_SetBankForSubBGExtPltt(s32 bank); /* GX_SetBankForSubBGExtPltt */
void GX_SetBankForSubOBJ(s32 bank); /* GX_SetBankForSubOBJ */
void GX_SetBankForSubBG(s32 bank); /* GX_SetBankForSubBG */
void GX_SetBankForLCDC(s32 bank); /* GX_SetBankForLCDC */
void GX_SetBankForARM7(s32 bank); /* GX_SetBankForARM7 */
void GX_SetBankForClearImage(s32 bank); /* GX_SetBankForClearImage */
void GX_SetBankForTexPltt(s32 bank); /* GX_SetBankForTexPltt */
void GX_SetBankForTex(s32 bank); /* GX_SetBankForTex */
void GX_SetBankForOBJExtPltt(s32 bank); /* GX_SetBankForOBJExtPltt */
void GX_SetBankForBGExtPltt(s32 bank); /* GX_SetBankForBGExtPltt */
void GX_SetBankForOBJ(s32 bank); /* GX_SetBankForOBJ */
void GX_SetBankForBG(s32 bank); /* GX_SetBankForBG */
void GXS_LoadOAM(const void *src, u32 offset, u32 size); /* GXS_LoadOAM */
void GX_LoadOAM(const void *src, u32 offset, u32 size); /* GX_LoadOAM */
u32 OS_ResetRequestIrqMask(u32 mask); /* OS_ResetRequestIrqMask: the masks return the old one */
u32 OS_DisableIrqMask(u32 mask); /* OS_DisableIrqMask */
u32 OS_EnableIrqMask(u32 mask); /* OS_EnableIrqMask */
u32 OS_SetIrqMask(u32 mask); /* OS_SetIrqMask */
void *OS_GetIrqFunction(u32 mask); /* OS_GetIrqFunction */
void OS_SetIrqFunction(u32 mask, void *function); /* OS_SetIrqFunction */
void DC_FlushRange(const void *start, u32 size); /* DC_FlushRange */
u32 OS_EnableInterrupts(void); /* OS_EnableInterrupts */
void MIi_CpuCopy32(const void *src, void *dst, u32 size); /* MIi_CpuCopy32 */
u32 PM_GetLEDPattern(u32 *pattern); /* PM_GetLEDPattern: 0 = done */
u32 PMi_SendLEDPatternCommand(s32 pattern); /* PMi_SendLEDPatternCommand */
s32 PM_SetLCDPower(s32 on); /* PM_SetLCDPower */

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
void DWCi_TSKlDelete(s32 list, Ov03Task *task); /* DWCi_TSKlDelete: after the list has run */
void DWCi_TSKlChangeFunc(Ov03Task *task, Ov03TaskFunc callback); /* DWCi_TSKlChangeFunc */

/* obj.c */
void DWCi_OBJlDelete(Ov03Oam *p); /* DWCi_OBJlDelete */

/* archive.c */
void *DWCi_ARClReadEx(const char *path, u32 *size, s32 align); /* DWCi_ARClReadEx */
void DWCi_ARClRelease(void *data); /* DWCi_ARClRelease */

/* cell.c: a run of sprite entries on its screen's list */
typedef struct Ov03Cell {
    struct Ov03Cell *prev;
    struct Ov03Cell *next;
    Ov03Oam *oam;
    u8 count;
} Ov03Cell;

/* index: one entry of the run, or all of them if it is negative */
void DWCi_CELLlGetPosition(Ov03Cell *cell, s32 index, s32 *x, s32 *y); /* DWCi_CELLlGetPosition */
void DWCi_CELLlSetPriority(Ov03Cell *cell, s32 index, s32 priority); /* DWCi_CELLlSetPriority */
void DWCi_CELLlSetPosition(Ov03Cell *cell, s32 index, s32 x, s32 y); /* DWCi_CELLlSetPosition */
void DWCi_CELLlSetPalette(Ov03Cell *cell, s32 index, s32 mode, s32 cParam); /* DWCi_CELLlSetPalette */
void DWCi_CELLlSetEffect(Ov03Cell *cell, s32 index, s32 effect, s32 rsParam); /* DWCi_CELLlSetEffect */
Ov03Oam *DWCi_CELLlGetObj(Ov03Cell *cell, s32 index); /* DWCi_CELLlGetObj */
void DWCi_CELLlDelete(Ov03Cell *cell); /* DWCi_CELLlDelete */
Ov03Cell *DWCi_CELLlForm(s32 screen, s32 count, s32 fromFront); /* DWCi_CELLlForm */

/* cellinfo.c */
Ov03Cell *DWCi_CEINlSetExCell(s32 screen, s32 cell, s32 fromFront); /* DWCi_CEINlSetExCell */
Ov03Oam *DWCi_CEINlSetExObj(s32 screen, s32 cell); /* DWCi_CEINlSetExObj */
void DWCi_CEINlSet(s32 screen, s32 cell, Ov03Oam *oam); /* DWCi_CEINlSet */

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

void DWCi_Coord2Rect(const Ov03Point *position, const Ov03Point *size, Ov03Rect *rect); /* DWCi_Coord2Rect */

/* input.c */
BOOL DWCi_TPlCheckTrigger(const Ov03Rect *rect); /* DWCi_TPlCheckTrigger */

/* font.c */
typedef struct Ov03Text Ov03Text;

void DWCi_FNTlRenewBg(Ov03Text *text); /* DWCi_FNTlRenewBg */
void DWCi_FNTlDrawRect(Ov03Text *text, s32 x, s32 y, s32 w, s32 h, s32 cl, u32 flags, const void *str); /* DWCi_FNTlDrawRect */
void DWCi_FNTlDraw(Ov03Text *text, s32 x, s32 y, s32 cl, u32 flags, const void *str); /* DWCi_FNTlDraw */
void DWCi_FNTlDeleteBgLcd(s32 screen); /* DWCi_FNTlDeleteBgLcd */
Ov03Text *DWCi_FNTlFormBgEx(s32 screen, s32 font); /* DWCi_FNTlFormBgEx */

/* message.c */
typedef struct {
    const u32 *offsets;
    u8 *text;
    void *file;
} Ov03Msg;

u16 *DWCi_MSGlGetEx(Ov03Msg *msg, s32 index, s32 slot, s32 value); /* DWCi_MSGlGetEx: value is written as a digit at slot */
u16 *DWCi_MSGlGet(Ov03Msg *msg, s32 index); /* DWCi_MSGlGet */
extern Ov03Msg *DWCiMsgCmn; /* sceneinit.c, gDWCUtilMsg: the messages of the utility's language */

/* button.c: the row of buttons at the bottom of the main screen */
void DWCi_BTNlDisable(void); /* DWCi_BTNlDisable */
void DWCi_BTNlEnable(void); /* DWCi_BTNlEnable */
BOOL DWCi_BTNlIsEnd(void); /* DWCi_BTNlIsEnd */
void DWCi_BTNlSetForce(s32 state); /* DWCi_BTNlSetForce */
void DWCi_BTNlSet(s32 state); /* DWCi_BTNlSet */
s32 DWCi_BTNlGet(void); /* DWCi_BTNlGet: -2 sliding in, -1 none, else the button pressed */
void DWCi_BTNlEnd(void); /* DWCi_BTNlEnd */
void DWCi_BTNlInit(s32 variant); /* DWCi_BTNlInit */

/* comment.c: a message on the sub screen */
BOOL DWCi_COMMENTlDelete(void); /* DWCi_COMMENTlDelete */
BOOL DWCi_COMMENTlDispEx(s32 msgIndex, s32 slot, s32 value); /* DWCi_COMMENTlDispEx */
void DWCi_COMMENTlInit(void); /* DWCi_COMMENTlInit */

/* common.c */
u32 DWCi_CMNlFontFlag(void); /* DWCi_CMNlFontFlag */
void DWCi_CMNlMsgNameDraw(const void *str, s32 msgIndex); /* DWCi_CMNlMsgNameDraw */
void DWCi_CMNlMsgDraw(s32 msgIndex); /* DWCi_CMNlMsgDraw */
void DWCi_CMNlButton(s32 variant); /* DWCi_CMNlButton */
void DWCi_CMNlStep(s32 variant); /* DWCi_CMNlStep */
s32 DWCi_CMNlLoadResource(const char *path, void (*upload)(const void *src, u32 offset, u32 size)); /* DWCi_CMNlLoadResource; s32 although it
 * returns nothing: 0223E678 matches only so; ACWW's version of the library has it like this too */
char *DWCi_Char(const char *path); /* DWCi_Char: with the language's letter as the sixth character */

/* main.c */
u8 DWCi_Language(void); /* DWCi_Language */
void DWCi_GetParam_(u32 *value0, u32 *value1); /* DWCi_GetParam_ */

/* step.c */
void DWCi_STEPlChange(s32 step); /* DWCi_STEPlChange */
void DWCi_STEPlBegin(s32 step); /* DWCi_STEPlBegin */

/* Library functions in arm9 */
s32 FX_ModS32(s32 a, s32 b); /* FX_ModS32 */
s32 FX_DivS32(s32 a, s32 b); /* FX_DivS32 */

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
extern const Ov03Rect DWCi_R_SCR; /* DWCi_R_SCR: the whole touch screen */

/* input.c; keys are the SDK's PAD_ bits */
BOOL DWCi_TPlCheckRelease(const Ov03Rect *rect); /* DWCi_TPlCheckRelease */
BOOL DWCi_TPlCheck(const Ov03Rect *rect); /* DWCi_TPlCheck */
BOOL DWCi_IPTlCheckRelease(u16 keys); /* DWCi_IPTlCheckRelease */
BOOL DWCi_IPTlCheckRepeat(u16 keys); /* DWCi_IPTlCheckRepeat */
BOOL DWCi_IPTlCheckTrigger(u16 keys); /* DWCi_IPTlCheckTrigger */

/* font.c: text in sprites */
void DWCi_FNTlDisp(Ov03Text *text, s32 x, s32 y, Ov03Cell *cell, s32 priority); /* DWCi_FNTlDisp */
void DWCi_FNTlDelete(Ov03Text *text); /* DWCi_FNTlDelete */
Ov03Text *DWCi_FNTlFormEx(s32 screen, s32 width, s32 height, s16 fromFront, s32 *objCount, s32 font); /* DWCi_FNTlFormEx */

/* setting.c: the connection being edited; only what is known so far */
typedef struct {
    u8 connection[0xf0];
    u8 netmask[4]; /* 0xf0 */
    u8 index; /* 0xf4 */
    u8 autoAddress; /* 0xf5 */
    u8 autoDns; /* 0xf6 */
} Ov03SettingsEdit;

Ov03SettingsEdit *DWCi_SETTIGNlGet(void); /* DWCi_SETTIGNlGet */

/* sound.c */
void DWCi_SNDlPlay(s32 seq); /* DWCi_SNDlPlay */

/* focus.c: button sprites on the main screen */
void DWCi_FOCUSlDelete(void); /* DWCi_FOCUSlDelete */
void DWCi_FOCUSlDisp4(s32 x0, s32 x1, s32 y0, s32 y1); /* DWCi_FOCUSlDisp4 */
void DWCi_FOCUSlDisp(s32 pair, s32 x0, s32 x1, s32 y); /* DWCi_FOCUSlDisp */
void DWCi_FOCUSlEnd(void); /* DWCi_FOCUSlEnd */
void DWCi_FOCUSlInit(void); /* DWCi_FOCUSlInit */

/* headline.c: the highlight on BG 1 of the main screen */
void DWCi_HLlLoadList(void); /* DWCi_HLlLoadList */
void DWCi_HLlLoadSet(void); /* DWCi_HLlLoadSet */
void DWCi_HLlLoad(s32 index); /* DWCi_HLlLoad */
void DWCi_HLlEnd(void); /* DWCi_HLlEnd */
void DWCi_HLlInit(void); /* DWCi_HLlInit */

/* icon.c: the signal strength */
void DWCi_ICONlEnd(void); /* DWCi_ICONlEnd */
void DWCi_ICONlInit(s32 set); /* DWCi_ICONlInit */

/* keyboard.c */
BOOL DWCi_KBlIsInit(void); /* DWCi_KBlIsInit */
void DWCi_KBlSetInput(u8 enabled); /* DWCi_KBlSetInput */
void DWCi_KBlSetErase(u8 enabled); /* DWCi_KBlSetErase */
u8 DWCi_KBlGet(void); /* DWCi_KBlGet */
void DWCi_KBlEnd(void); /* DWCi_KBlEnd */
void DWCi_KBlInit(void); /* DWCi_KBlInit */

/* keyboard10.c: the number pad */
BOOL DWCi_KB10lIsInit(void); /* DWCi_KB10lIsInit */
void DWCi_KB10lSetShift(u8 enabled); /* DWCi_KB10lSetShift */
void DWCi_KB10lSetInput(u8 enabled); /* DWCi_KB10lSetInput */
void DWCi_KB10lSetErase(u8 enabled); /* DWCi_KB10lSetErase */
u8 DWCi_KB10lGet(void); /* DWCi_KB10lGet */
void DWCi_KB10lEnd(void); /* DWCi_KB10lEnd */
void DWCi_KB10lInit(void); /* DWCi_KB10lInit */

/* main.c */
u32 DWCi_Entry(void); /* DWCi_Entry: the screen the utility starts with */
void DWCi_EndUtility(void); /* DWCi_EndUtility */
BOOL DWCi_Flag(u32 mask); /* DWCi_Flag */
void DWCi_GetParam2_(s32 *value2, s32 *value3); /* DWCi_GetParam2_ */
void DWCi_SetParam2_(s32 value2, s32 value3); /* DWCi_SetParam2_ */
void DWCi_SetParam_(u32 value0, u32 value1); /* DWCi_SetParam_ */
void DWCi_ChangeScene(void (*update)(void)); /* DWCi_ChangeScene */

/* heap.c */
void DWCi_HEAPlFree2(void *p); /* DWCi_HEAPlFree2 */
void DWCi_HEAPlEnd(void); /* DWCi_HEAPlEnd */
void DWCi_HEAPlInit(void *work); /* DWCi_HEAPlInit */

/* what main.c starts and ends */
void DWCi_ARClEnd(void); /* DWCi_ARClEnd */
void DWCi_ARClInit(void); /* DWCi_ARClInit */
void DWCi_CELLlEnd(void); /* DWCi_CELLlEnd */
void DWCi_CELLlInit(void); /* DWCi_CELLlInit */
void DWCi_EFFlEnd(void); /* DWCi_EFFlEnd */
void DWCi_EFFlInit(void); /* DWCi_EFFlInit */
void DWCi_FNTlEnd(void); /* DWCi_FNTlEnd */
void DWCi_FNTlInit(void); /* DWCi_FNTlInit */
void DWCi_IPTlEnd(void); /* DWCi_IPTlEnd */
void DWCi_IPTlInit(void); /* DWCi_IPTlInit */
void DWCi_ITRlEnd(void); /* DWCi_ITRlEnd */
void DWCi_ITRlIntr(void); /* DWCi_ITRlIntr */
void DWCi_OBJlEnd(void); /* DWCi_OBJlEnd */
void DWCi_OBJlInit(void); /* DWCi_OBJlInit */
void DWCi_OVRlInit(void); /* DWCi_OVRlInit */
void DWCi_TSKlEnd(void); /* DWCi_TSKlEnd */
void DWCi_TSKlInit(void); /* DWCi_TSKlInit */
void DWCi_SNDlEnd(void); /* DWCi_SNDlEnd */
void DWCi_SNDlInit(void); /* DWCi_SNDlInit */

/* input.c */
void DWCi_IPTlCheckFold(void); /* DWCi_IPTlCheckFold: sleeps while the console is closed */
void DWCi_IPTlRead(void); /* DWCi_IPTlRead */

/* sub.c */
void DWCi_SetLedNormal(void); /* DWCi_SetLedNormal */
void DWCi_SetLedWireless(void); /* DWCi_SetLedWireless */
void DWCi_RepairVram(void); /* DWCi_RepairVram */
void DWCi_ClearVram(void); /* DWCi_ClearVram */

/* effect.c: fades of a screen (type 2: from white, 3: to white) */
BOOL DWCi_EFFlWait(s32 frames); /* DWCi_EFFlWait: 0 = a fade is still running */
BOOL DWCi_EFFlFade(s32 type, s32 screen, s32 planes, s32 frames); /* DWCi_EFFlFade: 0 = still running */
s32 DWCi_EFFlCheck(s32 screen); /* DWCi_EFFlCheck: 0 = nothing is running */

/* graphics.c: screen 0 is the main one; planes: bits 0 to 3 the backgrounds, bit 4 the sprites */
void DWCi_GXlInvisible(s32 screen, s32 planes); /* DWCi_GXlInvisible */
void DWCi_GXlVisible(s32 screen, s32 planes); /* DWCi_GXlVisible */

/* cellinfo.c: the cells of a screen */
void DWCi_CEINlRelease(s32 screen); /* DWCi_CEINlRelease */
void DWCi_CEINlRead(s32 screen, const char *path); /* DWCi_CEINlRead */

/* task.c */
void DWCi_TSKlOperate(s32 list, s32 operation); /* DWCi_TSKlOperate */

/* message.c */
void DWCi_MSGlRelease(Ov03Msg *msg); /* DWCi_MSGlRelease */
Ov03Msg *DWCi_MSGlRead(const char *path); /* DWCi_MSGlRead */
void DWCi_MSGlEnd(void); /* DWCi_MSGlEnd */
void DWCi_MSGlInit(void); /* DWCi_MSGlInit */

/* libaoss.c */
s32 DWCi_AOSSlStart(void); /* DWCi_AOSSlStart */
void DWCi_AOSSlEnd(BOOL saveKeys); /* DWCi_AOSSlEnd */
void DWCi_AOSSlInit(void); /* DWCi_AOSSlInit */

/* move.c: what the callback is told */
enum { OV03_MOVE_ENTERED, OV03_MOVE_CHILD_LEFT, OV03_MOVE_DONE, OV03_MOVE_ENDED, OV03_MOVE_FAILED };
typedef void (*Ov03MoveCallback)(s32 event);

const void *DWCi_MOVlGetChild(void); /* DWCi_MOVlGetChild: the SDK's MBUserInfo */
void DWCi_MOVlAdmitChild(void); /* DWCi_MOVlAdmitChild */
void DWCi_MOVlChangeCallback(Ov03MoveCallback callback); /* DWCi_MOVlChangeCallback */
BOOL DWCi_MOVlIsEnd(void); /* DWCi_MOVlIsEnd */
void DWCi_MOVlEnd(void); /* DWCi_MOVlEnd */
void DWCi_MOVlInit(Ov03MoveCallback callback); /* DWCi_MOVlInit */

/* rakuraku.c */
void DWCi_RAKUlSetResult(void); /* DWCi_RAKUlSetResult */
s32 DWCi_RAKUlGetState(void); /* DWCi_RAKUlGetState */
void DWCi_RAKUlEnd(void); /* DWCi_RAKUlEnd */
void DWCi_RAKUlInit(void); /* DWCi_RAKUlInit */

/* setting.c */
void DWCi_SETTINGlSetAoss(const void *keys); /* DWCi_SETTINGlSetAoss */
void DWCi_SETTINGlSetRaku(const void *result); /* DWCi_SETTINGlSetRaku */
void DWCi_SETTIGNlEnd(void); /* DWCi_SETTIGNlEnd */
void DWCi_SETTIGNlInit(void); /* DWCi_SETTIGNlInit */

/* screen.c */
void DWCi_SCREENlCopyPalette(const void *palette, s32 from, s32 to); /* DWCi_SCREENlCopyPalette: one row */

/* step.c */
void DWCi_STEPlChangeScr(s32 step); /* DWCi_STEPlChangeScr */

/* setting.c */
void DWCi_SETTINGlEraseAll(void); /* DWCi_SETTINGlEraseAll */

/* window.c: a question over the screen */
BOOL DWCi_WINlIsInit(void); /* DWCi_WINlIsInit */
s32 DWCi_WINlGet(void); /* DWCi_WINlGet: 0 = first button, 1 = second, else none yet */
void DWCi_WINlEnd(void); /* DWCi_WINlEnd */
void DWCi_WINlInitEx(s32 msgIndex, s32 a1, s32 a2, s32 a3, s32 a4); /* DWCi_WINlInitEx */

/* the scenes: each is handed to 02233B00 */
void DWCi_SceneOptErase(void); /* DWCi_SceneOptErase */
void DWCi_SceneOptErase1(void); /* sceneopterase1.c: erases the settings */
void DWCi_SceneOptInfo(void); /* DWCi_SceneOptInfo */
void DWCi_SceneEnd(void); /* DWCi_SceneEnd */
void DWCi_SceneInit(void); /* DWCi_SceneInit */
void DWCi_SceneMenu(void); /* DWCi_SceneMenu */
void DWCi_SceneOptMenu(void); /* DWCi_SceneOptMenu */
void DWCi_SceneSetSelectAp(void); /* DWCi_SceneSetSelectAp */

/* Library functions in arm9 */
void GXS_LoadOBJ(const void *src, u32 offset, u32 size); /* GXS_LoadOBJ */
void GX_LoadOBJ(const void *src, u32 offset, u32 size); /* GX_LoadOBJ */
void OS_Sleep(u32 milliseconds); /* OS_Sleep */
u16 OS_IsTickAvailable(void); /* OS_IsTickAvailable */
u16 OS_IsAlarmAvailable(void); /* OS_IsAlarmAvailable */
s32 DWC_BM_Init(void *work); /* DWC_BM_Init */

/* Library function in arm9 */
void MIi_CpuCopyFast(const void *src, void *dst, u32 size); /* MIi_CpuCopyFast */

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
    u8 cfpAndGameInfo[0xc0 - 0x38];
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
    s32 r2[2];
    const char *peerId; /* 0x3c */
    const char *password;
    const char *serviceName;
    const char *hostName;
    s32 dhcpAndUdpBuffers[3];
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

s32 APC_Init(Ov03WcmCallback callback, void *work, u32 size); /* APC_Init */
s32 APC_Connect(const void *ap, const void *wep, u32 option); /* APC_Connect */
s32 APC_End(void); /* APC_End */
s32 APC_Disconnect(void); /* APC_Disconnect */
s32 APC_SearchEnd(void); /* APC_SearchEnd */
s32 APC_SearchStart(const u8 *bssid, const u8 *essid, s32 length, u32 option); /* APC_SearchStart */
s32 APC_GetAPList(u8 *dst, s32 max); /* APC_GetAPList */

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

extern void *(*aosslink_AOSSi_Alloc)(u32 size); /* aosslink.c, gAossApAlloc */
extern void (*AOSSi_Free)(void *p); /* aosslink.c, gAossApFree */
s32 AOSSi_Status(s32 mode); /* AOSSi_Status */
void AOSSi_Sleep(u32 milliseconds); /* AOSSi_Sleep */
s32 AOSSi_WLANConnect(const Ov03AossTarget *target, Ov03AossLink *link); /* AOSSi_WLANConnect: 0 = connected */
s32 AOSSi_WLANGetBSSList(Ov03AossApList **list); /* AOSSi_WLANGetBSSList: 0 = done */
s32 AOSSi_Disconnect(void); /* AOSSi_Disconnect: 0 = done */

/* Library functions and data in arm9 */
extern u32 CPSMyIp; /* 0 until there is an address */
s32 OS_ReceiveMessage(Ov03MessageQueue *queue, s32 *message, s32 block); /* OS_ReceiveMessage */
s32 OS_SendMessage(Ov03MessageQueue *queue, s32 message, s32 block); /* OS_SendMessage */
void OS_InitMessageQueue(Ov03MessageQueue *queue, s32 *messages, s32 count); /* OS_InitMessageQueue */
void OS_CancelAlarm(Ov03Alarm *alarm); /* OS_CancelAlarm */
void OS_SetAlarm(Ov03Alarm *alarm, unsigned long long ticks, void (*handler)(s32 arg), s32 arg); /* OS_SetAlarm */
void OS_CreateAlarm(Ov03Alarm *alarm); /* OS_CreateAlarm */
void WCM_ClearApList(void); /* WCM_ClearApList */
s32 SOC_Poll(Ov03PollFd *fds, u32 count, unsigned long long ticks); /* SOC_Poll */
s32 SOC_Cleanup(void); /* SOC_Cleanup */
s32 SOC_Startup(const Ov03SocConfig *config); /* SOC_Startup */
s32 SOC_Close(s32 sock); /* SOC_Close */
s32 SOC_SendTo(s32 sock, const void *buffer, s32 size, s32 flags, const Ov03SockAddr *to); /* SOC_SendTo */
s32 SOC_RecvFrom(s32 sock, void *buffer, s32 size, s32 flags, Ov03SockAddr *from); /* SOC_RecvFrom */
s32 SOC_Bind(s32 sock, const Ov03SockAddr *addr); /* SOC_Bind */
s32 SOC_Socket(s32 domain, s32 type, s32 protocol); /* SOC_Socket */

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

s32 WCM_DisconnectAsync(void); /* WCM_DisconnectAsync */
s32 WCM_ConnectAsync(void *ap, void *wep, u32 option); /* WCM_ConnectAsync */
s32 WCM_SearchAsync(const u8 *bssid, const u8 *essid, u32 option); /* WCM_SearchAsync */
s32 WCM_CleanupAsync(void); /* WCM_CleanupAsync */
s32 WCM_StartupAsync(Ov03WcmConfig *config, void (*notify)(Ov03WcmNotice *notice)); /* WCM_StartupAsync */
s32 WCM_Finish(void); /* WCM_Finish */
s32 WCM_Init(void *work, u32 size); /* WCM_Init */
void *WCM_PointApList(u16 index); /* WCM_PointApList */
s32 WCM_LockApList(s32 lock); /* WCM_LockApList */
s32 WCM_CountApList(void); /* WCM_CountApList */
extern const u8 WCM_Bssid_Any[6]; /* any BSSID */
extern const u8 WCM_Essid_Any[0x20]; /* any ESSID */

/* threads and mutexes of the SDK; sizes from the SDK's structs, both only passed on */
typedef struct {
    u32 words[0x30];
} Ov03Thread; /* OSThread */

typedef struct {
    u32 words[6];
} Ov03Mutex; /* OSMutex */

s32 OS_IsThreadAvailable(void); /* OS_IsThreadAvailable */
void OS_WakeupThreadDirect(Ov03Thread *thread); /* OS_WakeupThreadDirect */
s32 OS_IsThreadTerminated(Ov03Thread *thread); /* OS_IsThreadTerminated */
void OS_JoinThread(Ov03Thread *thread); /* OS_JoinThread */
void OS_CreateThread(Ov03Thread *thread, void (*func)(void *arg), void *arg, void *stack, u32 stackSize, u32 priority); /* OS_CreateThread */
void OS_UnlockMutex(Ov03Mutex *mutex); /* OS_UnlockMutex */
void OS_LockMutex(Ov03Mutex *mutex); /* OS_LockMutex */
unsigned long long OS_GetTick(void); /* OS_GetTick */

s32 memcmp(const void *a, const void *b, u32 size); /* memcmp */
u32 SOCL_GetHostID(void); /* SOCL_GetHostID */
void SOC_U32to4U8(u32 value, u8 *bytes); /* SOC_U32to4U8 */

#endif
