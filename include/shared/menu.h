/* The menus: bag, inventory, panels, name entry, notices. */
#ifndef SHARED_MENU_H
#define SHARED_MENU_H
#include "types.h"
#include "shared/save_data.h"

struct DigimonData;
struct DigimonPart;
struct NewEntryTask;

/* ---- constants ---- */

/* One number range for all things of the bag (Bag_AddItems). Below FIRST_ITEM_ID: goods of the farms, which are not in the bag */
enum {
    FIRST_ITEM_ID = 0x56,           /* used in the menu or in battle, in stacks */
    FIRST_EQUIP_ID = 0x8f,
    FIRST_KEY_ITEM_ID = 0x121,
    ITEM_IDS_END = 0x1a4,
    NO_ITEM = 0xffff,

    BAG_STACKS = 57,                /* one place for each item */
    BAG_STACK_MAX = 99,
    BAG_EQUIPS = 99,
    BAG_KEY_ITEMS = 131
};

/* Equipment: the weapons run from FIRST_EQUIP_ID to the first armor */
enum {
    FIRST_ARMOR_ID = 0xb1,
    FIRST_ACCESSORY_ID = 0xeb
};

/* Animation of the icon in front of a piece */
enum {
    EQUIP_ICON_WEAPON = 0,
    EQUIP_ICON_ARMOR = 1,
    EQUIP_ICON_ACCESSORY = 2,
    EQUIP_ICON_WORN = 3,
    EQUIP_ICON_NONE = 0xffff
};

/* NameEntry_SetUp: first parameter */
enum {
    NAME_ENTRY_PLAYER = 0,
    NAME_ENTRY_DIGIMON = 1,
    NAME_ENTRY_FRIEND = 2,          /* no question at the end */
    NAME_ENTRY_FARM = 3,            /* shown with the letter for "Farm" behind it */
    NAME_ENTRY_FRIEND_CODE = 4,     /* from here on only the digits can be reached */
    NAME_ENTRY_SECRET_CODE = 5
};

/* NameEntry_SetUp: second parameter, who waits for the end */
enum {
    NAME_ENTRY_FROM_SCRIPT = 0,     /* the script goes on when the screen is closed; a farm gets its name at once */
    NAME_ENTRY_FROM_MENU = 1,       /* the menu asks NameEntry_IsDone */
    NAME_ENTRY_DONE = 2             /* set at the end */
};

/* Numbers in the list of TextList_Create and TextList_SetEntries that are no text */
enum {
    TEXT_LIST_EMPTY = -1,
    TEXT_LIST_DASHES = -2,
    TEXT_LIST_GREY = -3             /* the row becomes grey, but the text is then looked up with -3: nothing uses it */
};

/* TextList_SetRowColor */
enum {
    TEXT_LIST_ROW_NORMAL = 0,
    TEXT_LIST_ROW_GREY = 1
};

/* WindowShrinkSetup.flags */
enum {
    SHRINK_CLEAR_TEXT = 2,          /* empty the text of the window first */
    SHRINK_CLOSE_WINDOW = 4         /* close the window at the end */
};

/* ---- types ---- */

/* Parameter of WindowSlide_Start */
typedef struct WindowSlideSetup {
    u8 window;
    u8 pad1;
    s16 goalX;              /* tiles */
    s16 goalY;
    s16 speed;              /* tiles per frame */
} WindowSlideSetup;

/* Parameter of WindowShrink_Start */
typedef struct WindowShrinkSetup {
    u8 window;
    u8 flags;               /* SHRINK_... */
} WindowShrinkSetup;

/* ---- parameters of the panels (menu_panels.c). Places in tiles, in the window; tile: the first one of the texts; flags: DRAW_ ---- */

/* ProfilePanel_Open */
typedef struct ProfilePanelSetup {
    u8 window;
    u8 pad1;
    s16 x;                  /* 0x02 */
    s16 y;                  /* 0x04 */
    u16 pad6;
    struct DigimonData *digimon; /* 0x08 */
    u16 labelPalette;       /* 0x0C */
    u16 elementPalette;     /* 0x0E */
    u16 unread10;           /* 0x10: the callers do not set it either */
    u16 friendshipPalette;  /* 0x12 */
    u16 unreadPalette;      /* 0x14: guess, only copied */
    u16 textColors[5];      /* 0x16: for Text_StartColor */
    s16 priority;           /* 0x20 */
    s16 bg;                 /* 0x22 */
    s16 tile;               /* 0x24 */
    u16 font;               /* 0x26 */
    u16 flags;              /* 0x28 */
} ProfilePanelSetup;

/* StatusPanel_Open */
typedef struct StatusPanelSetup {
    u8 window;              /* 0x00 */
    u8 pad1;
    s16 x;                  /* 0x02 */
    s16 y;                  /* 0x04 */
    s16 nameX;              /* 0x06 */
    s16 nameY;              /* 0x08 */
    u8 padA[2];
    struct DigimonData *digimon; /* 0x0C: 0 = shows an empty panel */
    u16 labelPalette;       /* 0x10 */
    u16 hpLabelPalette;     /* 0x12: IMAGE_HP_LABELS, the labels HP, MP and Lv */
    u16 iconPalette;        /* 0x14 */
    u16 gaugePalette;       /* 0x16 */
    u16 textColors[5];      /* 0x18 */
    s16 priority;           /* 0x22 */
    s16 bg;                 /* 0x24 */
    s16 tile;               /* 0x26 */
    u16 font;               /* 0x28: of the five values */
    u16 flags;              /* 0x2A */
    u8 showBonuses;         /* 0x2C: open a StatBonusPanel beside it */
} StatusPanelSetup;

/* MovePanel_Open */
typedef struct MovePanelSetup {
    u8 window;
    u8 pad1;
    s16 x;
    s16 y;
    s16 nameX;
    s16 nameY;
    u16 moveId;             /* 0x0A */
    u16 labelPalette;
    u16 rangePalette;
    u16 elementPalette;     /* 0x10 */
    s16 bg;
    s16 tile;
    u16 font;
    u16 flags;              /* 0x18 */
} MovePanelSetup;

/* MoveListPanel_Open */
typedef struct MoveListPanelSetup {
    u8 window;
    u8 pad1;
    s16 x;
    s16 y;
    struct DigimonData *digimon; /* 0x08 */
    u16 unreadPalette;      /* 0x0C: guess, only copied */
    u16 headerPalette;
    u16 arrowPalette;       /* 0x10 */
    u16 elementPalette;
    u16 rangePalettes[6];   /* 0x14: one for each row, because the dots have different colours */
    s16 bg;                 /* 0x20 */
    s16 tile;
    u16 font;
    u16 flags;              /* 0x26 */
} MoveListPanelSetup;

/* TraitPanel_Open */
typedef struct TraitPanelSetup {
    u8 window;
    u8 pad1;
    s16 x;
    s16 y;
    s16 nameX;
    s16 nameY;
    u16 traitId;            /* 0x0A */
    s32 traitSpecies;       /* 0x0C: species the Digimon was when it got the trait; the panel does not show it */
    u16 spritePalette;      /* 0x10: guess, only copied */
    s16 priority;           /* 0x12: guess, only copied */
    s16 bg;                 /* 0x14: only copied */
    s16 tile;
    u16 font;
    u16 flags;              /* 0x1A */
} TraitPanelSetup;

/* TraitListPanel_Open */
typedef struct TraitListPanelSetup {
    u8 window;
    u8 pad1;
    s16 x;
    s16 y;
    u8 pad6[2];
    struct DigimonData *digimon; /* 0x08 */
    u16 titlePalette;
    s16 bg;
    s16 tile;               /* 0x10 */
    u16 font;
    u16 flags;
} TraitListPanelSetup;

/* EquipPanel_Open */
typedef struct EquipPanelSetup {
    u8 window;
    u8 pad1;
    s16 x;
    s16 y;
    u16 equipId;            /* 0x06 */
    u16 kindPalette;
    u16 familyPalette;
    s16 bg;                 /* 0x0C */
    s16 tile;
    u16 font;
    u16 flags;
} EquipPanelSetup;

/* WornEquipPanel_Open */
typedef struct WornEquipPanelSetup {
    u8 window;              /* 0x00 */
    u8 pad1;
    s16 x;                  /* 0x02 */
    s16 y;                  /* 0x04 */
    u8 pad6[2];
    struct DigimonData *digimon; /* 0x08 */
    u16 palette;            /* 0x0C: of all sprites */
    u16 unreadPalette;      /* 0x0E: guess, only copied */
    s16 bg;                 /* 0x10: only copied */
    s16 tile;               /* 0x12 */
    u16 font;               /* 0x14 */
    u16 flags;              /* 0x16 */
} WornEquipPanelSetup;

/* ItemPanel_Open */
typedef struct ItemPanelSetup {
    u8 window;
    u8 pad1;
    s16 x;
    s16 y;
    s16 nameX;
    s16 nameY;
    u16 itemId;
    u16 rangeLabelPalette;  /* of the word Range */
    u16 iconPalette;
    u16 rangePalette;
    s16 bg;
    s16 tile;
    u16 font;
    u16 flags;
} ItemPanelSetup;

/* ItemListPanel_Open */
typedef struct ItemListPanelSetup {
    u8 window;              /* 0x00 */
    u8 pad1;
    s16 x;                  /* 0x02 */
    s16 y;                  /* 0x04 */
    u16 iconPalette;        /* 0x06 */
    u16 rangePalettes[6];   /* 0x08: one for each row */
    u16 unusedPalette;      /* 0x14: written like a seventh, but ItemListPanel_Open does not read it */
    s16 bg;                 /* 0x16 */
    s16 tile;               /* 0x18 */
    u16 font;               /* 0x1A */
    u16 flags;              /* 0x1C */
    s16 first;              /* 0x1E: the item in the first row */
} ItemListPanelSetup;

/* KeyItemPanel_Open */
typedef struct KeyItemPanelSetup {
    u8 window;
    u8 pad1;
    s16 x;
    s16 y;
    u16 itemId;
    u16 iconPalette;
    s16 bg;
    s16 tile;
    u16 font;
    u16 flags;
} KeyItemPanelSetup;

/* KeyItemListPanel_Open */
typedef struct KeyItemListPanelSetup {
    u8 window;
    u8 pad1;
    s16 x;
    s16 y;
    u16 iconPalette;
    u16 unusedPalette;      /* KeyItemListPanel_Open does not read it */
    s16 bg;
    s16 tile;
    u16 font;
    u16 flags;
    s16 first;
} KeyItemListPanelSetup;

/* HpMpPanel_Open */
typedef struct HpMpPanelSetup {
    u8 window;
    u8 pad1;
    s16 x;
    s16 y;
    u8 pad6[2];
    struct DigimonData *digimon; /* 0x08 */
    u16 labelPalette;
    u16 familyPalette;
    u16 gaugePalette;
    s16 bg;
    s16 tile;
    u16 flags;
} HpMpPanelSetup;

/* Parameter of TextList_Create: a list of texts that scrolls */
typedef struct TextListSetup {
    u16 **texts;            /* 0x00 */
    void *order;            /* 0x04: halfwords, the number of the text for each row, or TEXT_LIST_EMPTY, TEXT_LIST_DASHES */
    u8 bg;                  /* 0x08 */
    u8 width;               /* 0x09: tiles of a row */
    s16 tile;               /* 0x0A */
    u16 font;               /* 0x0C */
    s16 unusedE;            /* 0x0E: always -1; TextList_Create copies it, and nobody reads the copy */
    s16 visible;            /* 0x10: rows that are shown at the same time */
    s16 total;              /* 0x12 */
    const void *places;     /* 0x14: x and y of each row, two halfwords, in tiles */
    u16 flags;              /* 0x18: DRAW_ */
    u16 isWhite;            /* 0x1A: 1 = the normal colour is white */
    s16 first;              /* 0x1C: first row that is shown */
    void *lines;            /* 0x20: memory of the caller, one Text of windows.c (0x28 bytes) for each row that is shown */
    u8 window;              /* 0x24: 0xff = no window, on the background */
    u8 rowColors[8];        /* 0x25: TEXT_LIST_ROW_... */
} TextListSetup;

/* ---- functions, by the file that defines them ---- */

/* menu/main_menu.c */
void MainMenu_Start(void);
s32 MainMenu_IsOpen(void);

/* menu/name_entry.c */
void NameEntry_Start(void);
s32 NameEntry_IsDone(void);
void NameEntry_OuterTask(void);
void NameEntry_UseMainScreen(void);
void NameEntry_UseSubScreen(void);
void NameEntry_SetUp(u8 mode, u8 caller, u8 maxLength, void *text); /* NAME_ENTRY_... */
void NameEntry_SetPalettes(u8 bgPalette, u8 spritePalette);
u32 NameEntry_GetDigimonId(void);
void NameEntry_SetDigimonId(u32 digimonId);

/* menu/bag.c */
s32 Bag_AddItems(u16 item, s16 count);
u8 Bag_HasRoom(u32 item, s32 count);
u8 Bag_HasItem(u16 item);
s32 Bag_CountFreeEquipSlots(void);
void *Bag_AddEquip(u16 kind); /* ItemSlot or 0 */
s32 Bag_RemoveEquip(s32 equipId);
void *Bag_GetEquipOf(s32 digimonId, s32 place); /* ItemSlot or 0 */
void *Bag_TakeOffEquip(s32 digimonId, s32 place);
void *Bag_ChangeStack(u16 item, s16 change); /* BagStack or 0 */
void *Bag_GetStack(u16 item);
s16 Bag_CountStacks(void);
s16 Bag_CountEquip(void);
s16 Bag_CountKeyItems(void);
/* These write the numbers or places of what is there into list and return how many */
s16 Bag_ListStacks(s16 *list, BagStack *stacks);
s16 Bag_ListEquipKinds(void *list, ItemSlot *equip);
s16 Bag_ListEquip(ItemSlot **list, ItemSlot *equip);
s16 Bag_ListKeyItems(s16 *list, u16 *keyItems);
u16 Bag_GetEquipKindOf(s32 digimonId, u8 place);
s32 Bag_Equip(s32 digimonId, s32 equipId, s32 place);
u32 Bag_CanEquip(s32 digimonId, s32 equipId);

/* menu/text_list.c */
void TextList_InitAll(void);
s32 TextList_Create(void *desc); /* TextListDesc of text_list.c; returns the number of the list */
void TextList_Delete(s32 id);
void TextList_SetTop(s32 id, s32 top);
void TextList_Redraw(s32 id);
void TextList_SetRowColor(s32 id, s16 row, u8 color); /* TEXT_LIST_ROW_... */
void TextList_SetEntries(s32 id, u16 *entries);
u16 **Species_MakeNameTable(void); /* table of texts for a TextListDesc */
u16 *Species_MakeRunningNumbers(void *names); /* names: the table of Species_MakeNameTable */

/* menu/menu_panels.c */
void Help_Show(s32 textId, void *textRecord, s32 bg, s32 tile, u16 font, u16 flags);
void Help_ShowSmall(u16 textId, void *textRecord, s32 bg, s32 tile, u16 font, u16 flags);
void Help_ClearSmall(u8 bg, u32 flags);
/* result: word that gets the value of the button that was touched or whose keys were pressed */
void MenuButtons_Start(void *result, s32 value0, s16 keys0, s16 value1, u16 keys1);
void MenuButtons_StartOne(void *result, s32 value, s16 keys);
void MenuButtons_End(void);
void MenuPanels_Init(void);
void MenuPanels_Start(void);
void MenuPanels_Stop(void);
void WindowSlide_Start(void *setup); /* WindowSlideSetup */
s32 WindowSlide_IsDone(u8 window);
void WindowShrink_Start(void *setup); /* WindowShrinkSetup */
s32 WindowShrink_IsDone(u8 window);
void PanelGraphic_LoadMain(s8 graphic, s8 palette);
void PanelGraphic_LoadSub(s8 graphic, s8 palette);
void PanelGraphic_ReleaseMain(void);
void PanelGraphic_ReleaseSub(void);
s32 PanelWindow_Open(s32 kind, s32 flags, s32 x, s32 y);
void ProfilePanel_Open(s16 index, void *setup);
s32 ProfilePanel_GetTileCount(void);
void ProfilePanel_Close(s16 index);
void ProfilePanel_DeleteSprites(s16 index);
void ProfilePanel_SetDigimon(s16 index, struct DigimonData *digimon);
void ProfilePanel_SetTextColors(s16 index, u16 personality, u16 growth, u16 traits, u16 unused1, u16 unused2);
void StatusPanel_Open(s16 index, void *setup);
s32 StatusPanel_GetTileCount(s32 index); /* index is not read */
void StatusPanel_Close(s16 index);
void StatusPanel_DeleteSprites(s16 index);
void StatusPanel_SetDigimon(s16 index, void *digimon);
void MovePanel_Open(s16 index, void *setup);
void MovePanel_Close(s16 index);
void MovePanel_DeleteSprites(s16 index);
void MovePanel_SetMove(s16 index, u16 moveId);
void MoveListPanel_Open(s16 index, void *setup);
void MoveListPanel_Close(s16 index);
void MoveListPanel_DeleteSprites(s16 index);
void MoveListPanel_RemakeIcons(s16 index);
void MoveListPanel_SetDigimon(s16 index, struct DigimonData *digimon);
void MoveListPanel_ToggleView(s16 index, struct DigimonData *digimon);
void TraitPanel_Open(s16 index, void *setup);
void TraitPanel_Close(s16 index);
void TraitPanel_DeleteSprites(s16 index); /* does nothing */
void TraitPanel_SetTrait(s16 index, u16 traitId, s32 traitSpecies); /* traitSpecies is not read */
void TraitListPanel_Open(s16 index, void *setup);
void TraitListPanel_Close(s16 index);
void TraitListPanel_DeleteSprites(s16 index);
void TraitListPanel_SetDigimon(s16 index, struct DigimonData *digimon);
void EquipPanel_Open(s16 index, void *setup);
s32 Equip_GetIconAnim(u16 equipId); /* EQUIP_ICON_... */
void EquipPanel_Close(s16 index);
void EquipPanel_DeleteSprites(s16 index);
void EquipPanel_SetEquip(s16 index, u16 equipId);
void WornEquipPanel_Open(s16 index, void *setup);
void WornEquipPanel_Close(s16 index);
void WornEquipPanel_DeleteSprites(s16 index);
void WornEquipPanel_SetDigimon(s16 index, struct DigimonData *digimon);
void ItemPanel_Open(s16 index, void *setup);
void ItemPanel_Close(s16 index);
void ItemPanel_DeleteSprites(s16 index);
void ItemPanel_SetItem(s16 index, u16 itemId);
void ItemListPanel_Open(s16 index, void *setup);
void ItemListPanel_Close(s16 index);
void ItemListPanel_DeleteSprites(s16 index);
void ItemListPanel_Refresh(s16 index, s32 kind, s32 first);
s16 *ItemListPanel_GetItems(s16 index); /* the list that Bag_ListStacks filled, or 0 */
void KeyItemPanel_Open(s16 index, void *setup);
void KeyItemPanel_Close(s16 index);
void KeyItemPanel_DeleteSprites(s16 index);
void KeyItemPanel_SetItem(s16 index, u16 itemId);
void KeyItemListPanel_Open(s16 index, void *setup);
void KeyItemListPanel_Close(s16 index);
void KeyItemListPanel_DeleteSprites(s16 index);
void KeyItemListPanel_Refresh(s16 index, s32 kind, s16 first);
s16 *KeyItemListPanel_GetItems(s16 index); /* the list that Bag_ListKeyItems filled, or 0 */
void HpMpPanel_Open(s16 index, void *setup);
void HpMpPanel_Close(s16 index);
void HpMpPanel_DeleteSprites(s16 index);
void HpMpPanel_SetDigimon(s16 index, struct DigimonData *digimon);
void ItemCountPanel_Open(u8 windowId, u16 x, s16 y, s32 flags, s16 tile, u16 iconImage, u16 iconPalette, u16 *name, s32 count);
void ItemCountPanel_SetItem(u16 *name, s32 count);
void ItemCountPanel_Close(void);
s32 Touch_IsInRects(const s16 *rects, s32 count);
void PartyBoard_Open(s16 x, s16 y, u16 palette);
void PartyBoard_SwapSlots(s32 slotA, s32 slotB);
void PartyBoard_SetPriority(s32 member, u16 priority);
u16 PartyBoard_GetMember(s32 slot);
void PartyBoard_Close(void);
void PartyBoard_RunGauges(u16 member, s16 fromHp, s16 fromMp);
void PartyBoard_SetPos(s16 x, s16 y);
void PartyBoard_GetTargets(void *targets, u32 zones, s32 reserve);
s32 Text_GetLength(u16 *text);
void ValueMove_Start(s32 index, s16 *variable, s16 target, s16 step); /* ValueMove_Step adds step to the variable until it is at target */
s32 ValueMove_Step(s32 index);

/* menu/place_menu.c */
/* thread: number of the script thread that waits */
void PlaceMenu_Open(u32 thread);
void PlaceNotice_Open(u32 thread, s16 map);

/* menu/inventory.c */
u8 Inventory_IsClosed(void);
void Inventory_Open(void);

/* menu/tamer_info.c */
u8 TamerInfo_IsClosed(void);
void TamerInfo_Open(void);

/* menu/script_notice.c */
/* thread: number of the script thread that waits */
void AreaSave_Start(u8 thread, s16 area); /* saves the game; area: where the player will arrive */
void Notice_Open(u8 thread, u16 kind, s32 x, s32 y);
void Notice_Close(u8 thread, u16 unused);
void Notice_SetText(u8 thread, s32 number, s32 firstChoice, s32 flags); /* firstChoice: line on which the cursor starts */

/* menu/new_entry_screens.c */
/* The three screens for new things that have no room: _Init once, _Run every frame until the task's field done is set, then _End.
   MoveScreen_Task, EquipScreen_Task and GoodsScreen_Task of the main program call them */
void MoveScreen_Init(struct NewEntryTask *task, struct DigimonPart *digimon); /* digimon: DigimonData, the one that learns the moves */
void MoveScreen_End(struct NewEntryTask *task);
void MoveScreen_Run(struct NewEntryTask *task);
void EquipScreen_Init(struct NewEntryTask *task);
void EquipScreen_End(struct NewEntryTask *task);
void EquipScreen_Run(struct NewEntryTask *task);
void GoodsScreen_Init(struct NewEntryTask *task);
void GoodsScreen_End(struct NewEntryTask *task);
void GoodsScreen_Run(struct NewEntryTask *task);
/* Script commands item_show and learned_moves_show. thread: the script thread that sleeps until it is over, 0xff = none */
void NewItemShow_Start(u8 thread, u16 item);
void NewMovesShow_Start(u8 thread);

#endif
