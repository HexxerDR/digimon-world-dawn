/* The farms: goods, training, talks, and all their screens. */
#ifndef SHARED_FARM_H
#define SHARED_FARM_H
#include "types.h"
#include "shared/common.h"

struct DigimonData;
struct SaveFarm;

/* ---- constants ---- */

/* Sizes of the farms and of the tables of goods */
enum {
    FARM_MEMBER_PLACES = 8,         /* SaveFarm.members */
    FARM_GOODS_PLACES = 8,          /* SaveFarm.goods */
    SAVE_GOODS_COUNT = 50,          /* SaveData.farmGoods */
    TERRAIN_COUNT = 17,             /* 0 is the terrain of a new farm, 1 to 16 are boards */
    BGM_BOARD_COUNT = 9,            /* the same */
    GOODS_KINDS = 86,
    TRAINING_KINDS = 48,
    NO_TRAINING = 0x2f              /* Goods_GetTraining: the goods bring no training pen */
};

/* Farm_CanExpand and Farm_Expand (the shop calls them DPU and memory) */
enum {
    FARM_EXPAND_MEMBERS = 0,
    FARM_EXPAND_SPACE = 1
};

/* The last rows of the table of goods are no goods but events of the farm; the names are those of gGoodsNames. All rows below them are
 * goods that the player can own */
enum {
    FARM_EVENT_DIGIMON_BOND = 0x4e,
    FARM_EVENT_GRATITUDE = 0x4f,
    FARM_EVENT_SMALL_FIND = 0x50,
    FARM_EVENT_NICE_FIND = 0x51,
    FARM_EVENT_TREASURE_FIND = 0x52,
    FARM_EVENT_FOOD_ALARM = 0x53,
    FARM_EVENT_DISCONTENT = 0x54,
    FARM_EVENT_ANGER = 0x55
};

/* Goods_DrawResult and Training_DrawResult */
enum {
    TRAINING_FAILED_BADLY = 0,
    TRAINING_FAILED = 1,
    TRAINING_SUCCESS = 2,
    TRAINING_GREAT_SUCCESS = 3
};

/* FarmEffect.kind: the high byte is the group (Effect_GetGroup), the low byte the number of the word in the system texts from 0x123 on */
enum {
    EFFECT_GROUP_VALUE = 1,
    EFFECT_GROUP_RESIST = 2,
    EFFECT_GROUP_EXP = 3,
    EFFECT_GROUP_FOOD = 4,
    EFFECT_GROUP_EVENT = 5
};

enum {
    EFFECT_MAX_HP = 0x101,
    EFFECT_MAX_MP = 0x102,
    EFFECT_ATTACK = 0x103,
    EFFECT_DEFENSE = 0x104,
    EFFECT_SPIRIT = 0x105,
    EFFECT_APTITUDE = 0x106,
    EFFECT_SPEED = 0x107,
    EFFECT_FRIENDSHIP = 0x108,
    EFFECT_RESIST_HOLY = 0x209,     /* 0x209 to 0x210: plus ELEMENT_... */
    EFFECT_RESIST_DARK = 0x20a,
    EFFECT_RESIST_FIRE = 0x20b,
    EFFECT_RESIST_EARTH = 0x20c,
    EFFECT_RESIST_WIND = 0x20d,
    EFFECT_RESIST_STEEL = 0x20e,
    EFFECT_RESIST_WATER = 0x20f,
    EFFECT_RESIST_THUNDER = 0x210,
    EFFECT_RESIST_ALL = 0x211,
    EFFECT_EXP_HOLY = 0x312,        /* 0x312 to 0x319: plus FAMILY_... */
    EFFECT_EXP_DARK = 0x313,
    EFFECT_EXP_DRAGON = 0x314,
    EFFECT_EXP_BEAST = 0x315,
    EFFECT_EXP_BIRD = 0x316,
    EFFECT_EXP_MACHINE = 0x317,
    EFFECT_EXP_AQUAN = 0x318,
    EFFECT_EXP_INSECT_PLANT = 0x319,
    EFFECT_EXP_ALL = 0x31a,
    EFFECT_FOOD = 0x41b,
    EFFECT_MONEY = 0x51c,           /* a member gives money: the finds and the gratitude */
    EFFECT_FOOD_ALARM = 0x51d,
    EFFECT_DISCONTENT = 0x51e,
    EFFECT_ANGER = 0x51f,
    EFFECT_KINDS_END = 0x520
};

/* First parameter of Digimon_ChangeValue */
enum {
    VALUE_ATTACK = 0,
    VALUE_DEFENSE = 1,
    VALUE_SPIRIT = 2,
    VALUE_APTITUDE = 3,
    VALUE_SPEED = 4,
    VALUE_FRIENDSHIP = 5
};

/* FarmTraining_Start */
enum {
    FARM_TRAINING_SILENT = 0,           /* only the training */
    FARM_TRAINING_WITH_REPORT = 1       /* and the three screens with what came of it (training_digimon.c and its neighbours) */
};

/* Last parameter of DigimonInfo_OpenMain, ..OpenSub, ..OpenByIdMain; all callers use the first */
enum {
    DIGIMON_INFO_FULL = 0,
    DIGIMON_INFO_STATUS_ONLY = 1,       /* a window of half the width without the profile */
    DIGIMON_INFO_UNUSED = 2             /* the task has a case for it that sets up no window; nobody gives it */
};

/* FarmStats_Set: what it shows. FarmInfo_GetTab gives the same numbers: they are the rows of its panel */
enum {
    FARM_PAGE_DIGIMON = 0,
    FARM_PAGE_GOODS = 1,
    FARM_PAGE_TERRAIN = 2,              /* experience for each family by the Terrain Board */
    FARM_PAGE_BGM = 3,                  /* percent for each family by the BGM Board */
    FARM_PAGE_FOOD = 4,
    FARM_PAGE_GROWTH = 5,
    FARM_PAGE_EXP = 6,
    FARM_PAGES = 7,
    FARM_PAGE_NONE = -1
};

/* FarmStats_Open: first parameter */
enum {
    FARM_STATS_MAIN = 1,                /* main screen, else sub screen */
    FARM_STATS_CHOOSE_FARM = 2,         /* the help text stays "Select a Farm Island" */
    FARM_STATS_FOR_BGM = 4,             /* opened by the list of the BGM Boards */
    FARM_STATS_FOR_TERRAIN = 8,         /* opened by the list of the Terrain Boards */
    FARM_STATS_PARTNER = 0x10           /* the help text names the other player, whose farms these are */
};

/* FarmInfo_Open: first parameter. The buttons and keys work only if their flag is set */
enum {
    FARM_INFO_MAIN = 1,                 /* main screen, else sub screen */
    FARM_INFO_BACK = 2,
    FARM_INFO_OK = 4,
    FARM_INFO_OTHER_FARMS = 8,          /* the arrows at the edges */
    FARM_INFO_TABS = 0x10,              /* one of the seven rows can be chosen */
    FARM_INFO_OTHER_BACK_IMAGE = 0x20   /* the back button has image 0x170 */
};

/* FarmInfo_GetInput */
enum {
    FARM_INFO_NOTHING = 0,
    FARM_INFO_PREVIOUS_FARM = 1,
    FARM_INFO_NEXT_FARM = 2,
    FARM_INFO_CANCELLED = 3,
    FARM_INFO_CONFIRMED = 4
};

/* FarmInfo_SetActive */
enum {
    FARM_INFO_PAUSED = 0x64,
    FARM_INFO_ACTIVE = 0x65
};

/* BoardList_Open and BoardScreen_Open: which boards. Farm_GetBoardName has the names of the BGM Boards from TERRAIN_COUNT on */
enum {
    BOARDS_TERRAIN = 0,
    BOARDS_BGM = 1
};

/* FarmMap_Open: second parameter; FarmMap_ShowMembers: last parameter; FarmMap_ShowCursor: instead of an image */
enum {
    FARM_MAP_SUB = 1,                   /* sub screen, else main screen */
    FARM_MAP_IN_ORDER = 0,
    FARM_MAP_SHUFFLED = 1,              /* the members stand at places that are drawn */
    FARM_MAP_USUAL_CURSOR = -1
};

/* Numbers of the talks on the farm (DigimonTalk_Choose, DigimonTalk_Start). 0 to 0x49 are rows of the texts of a personality. The game
 * never chooses 0x1a to 0x1f (tamer rank), 0x2b, 0x3a to 0x3c (new farm), 0x3e, 0x45, 0x48 and 0x49 */
enum {
    TALK_NONE = -1,
    TALK_SMALL_TALK_COUNT = 16,         /* 0 to 0xf */
    TALK_FRIENDSHIP_LOW = 0x10,
    TALK_FRIENDSHIP_MIDDLE = 0x11,
    TALK_FRIENDSHIP_HIGH = 0x12,
    TALK_STRESS_NONE = 0x13,
    TALK_STRESS_LITTLE = 0x14,
    TALK_STRESS_MUCH = 0x15,
    TALK_STRESS_FULL = 0x16,
    TALK_HUNGRY = 0x17,
    TALK_FOOD_ENOUGH = 0x18,
    TALK_FOOD_PLENTY = 0x19,
    TALK_PLAY_TIME = 0x20,
    TALK_DIGIMON_COUNT = 0x21,
    TALK_GIFT = 0x22,
    TALK_QUIZ_ROOKIE = 0x23,            /* one quiz for each stage, the prize is higher with each */
    TALK_QUIZ_CHAMPION = 0x24,
    TALK_QUIZ_ULTIMATE = 0x25,
    TALK_QUIZ_MEGA = 0x26,
    TALK_QUESTION = 0x27,               /* the answer changes the friendship */
    TALK_CAN_DIGIVOLVE = 0x28,
    TALK_CANNOT_DIGIVOLVE = 0x29,
    TALK_INTRODUCTION = 0x2a,
    TALK_OWN_INTRODUCTION = 0x2c,       /* 0x2c to 0x37: for the twelve species of a personality that have their own */
    TALK_ANGER = 0x38,
    TALK_DISCONTENT = 0x39,
    TALK_NEW_MEMBER_SAME_FAMILY = 0x3d,
    TALK_NEW_MEMBER = 0x3f,
    TALK_GOODS_HP_MP = 0x40,
    TALK_GOODS_EXP = 0x41,
    TALK_GOODS_ATTACK = 0x42,
    TALK_GOODS_DEFENSE = 0x43,
    TALK_GOODS_SPEED = 0x44,
    TALK_GOODS_FRIENDSHIP = 0x46,
    TALK_GOODS_FOOD = 0x47,
    TALK_EGG_NOT_READY = 0x4d,          /* no texts of a personality from here on */
    TALK_EGG_READY = 0x4e
};

/* The first screen of the farm computer. FarmPcMenu_GetResult, FarmPcChoice_GetInput */
enum {
    FARM_PC_NOTHING = 0,
    FARM_PC_CHOSEN = 1,
    FARM_PC_CANCELLED = 2
};

/* FarmPcMenu_Open, FarmPcMenu_GetChoice, FarmPcChoice_Open, FarmPcChoice_GetChoice */
enum {
    FARM_PC_FARMS = 0,                  /* "Change Farm Island settings." */
    FARM_PC_DIGIMON = 1                 /* "Change out Digimon." */
};

/* FarmPcChoice_SetActive */
enum {
    FARM_PC_CHOICE_PAUSED = 100,
    FARM_PC_CHOICE_ACTIVE = 101
};

/* GoodsList_GetResult; for the first three the player has said yes, but the list has not changed anything itself */
enum {
    GOODS_LIST_WAITING = 0,
    GOODS_LIST_SET = 1,                 /* the goods shall come onto the farm */
    GOODS_LIST_REMOVE = 2,              /* off the farm */
    GOODS_LIST_DESTROY = 3,
    GOODS_LIST_BACK = 4
};

/* GoodsList_Open, GoodsList_GetOrder; what is equal is sorted by the others */
enum {
    GOODS_BY_FARM = 0,                  /* own farm first, goods on no farm last */
    GOODS_BY_SIZE = 1,                  /* large ones first */
    GOODS_BY_NAME = 2,
    GOODS_ORDERS = 3
};

/* TrainingGoodsList_SetMode, TrainingFoodPanel_SetMode */
enum {
    TRAINING_LIST_PAUSED = 1,       /* takes no input, no OK and no back button */
    TRAINING_LIST_ACTIVE = 2
};

/* TrainingGoodsList_GetAnswer, TrainingFoodPanel_GetAnswer; good for one frame */
enum {
    TRAINING_LIST_NOTHING = 0,
    TRAINING_LIST_OK = 1,
    TRAINING_LIST_BACK = 2
};

/* ---- types ---- */

/* What goods or a training do. The four numbers are what the value changes by, one for each TRAINING_... */
typedef struct FarmEffect {
    u16 kind;           /* 0x00: EFFECT_..., group and number */
    s16 failedBadly;
    s16 failed;
    s16 success;        /* 0x06 */
    s16 greatSuccess;   /* 0x08 */
    s16 max;            /* no rise above this one ("MAX/to"), -1 = the largest value there is */
} FarmEffect; /* 0x0c */

/* ---- variables ---- */

extern void *gExtraDigimon;     /* a Digimon that Digimon_Find returns while the farm is in the memory */

/* ---- functions, by the file that defines them ---- */

/* farm/farm_terrains.c */
/* farm: SaveFarm, digimon: DigimonData, goods: SaveItem; what ends in List, and farms, is a whole list of them */
u16 *Digimon_GetNameOrNone(void *digimon);
s32 Text_Compare(void *first, void *second); /* two texts of halfwords */
s16 Terrain_GetPicture(s32 terrain);
s16 Terrain_GetMap(s32 terrain);
s16 Terrain_GetMaxMembers(s32 terrain);
s32 Terrain_GetMemberPos(s32 terrain, s32 place, s16 *pos);
s16 Terrain_GetMaxGoods(s32 terrain);
s32 Terrain_GetGoodsPos(s32 terrain, s32 place, s16 *pos);
s32 Terrain_GetEventPos(s32 terrain, void *pos); /* pos: two halfwords */
s32 Terrain_GetExp(s32 terrain, s32 family);
void *BgmBoard_GetBonuses(s32 board); /* row of 8 bytes */

/* farm/farms.c */
void Farm_ClearAll(void);
s32 Farm_Count(void);
void *Farm_Get(s32 index);
s32 Farm_Create(void); /* sets up the next farm, returns its place */
void Farm_SetName(void *farm, const u16 *name);
u16 *Farm_GetName(void *farm);
s32 Farm_CanExpand(struct SaveFarm *farm, s32 what); /* FARM_EXPAND_... */
s32 Farm_Expand(struct SaveFarm *farm, s32 what);
s32 Farm_AddBgmBoard(struct SaveFarm *farm, s32 board);
s32 Farm_GetBgmBoards(void *farm);
s32 Farm_AddTerrainBoard(struct SaveFarm *farm, s32 board);
s32 Farm_GetTerrainBoards(void *farm);
void Farm_SetBgmBoard(void *farm, s32 board);
s32 Farm_GetBgmBoard(void *farm);
s32 Farm_CountBgmBoards(void *farm);
void Farm_SetTerrain(void *farm, s32 terrain);
s32 Farm_GetTerrain(void *farm);
s32 Farm_CountTerrainBoards(void *farm);
s32 Farm_GetMaxMembers(void *farm);
s32 Farm_CountMembers(void *farm);
s32 Farm_AddMember(void *farm, s32 digimonId);
s32 Farm_RemoveMember(s32 digimonId);
void *Farm_FindByMember(s32 digimonId);
s32 Farm_FindIndexByMember(s32 digimonId, void *farms);
s32 Farm_AddGoods(void *farm, s32 goodsId);
s32 Farm_RemoveGoods(s32 goodsId);
void *Farm_FindByGoods(s32 goodsId);
s32 Farm_GetMaxSpace(void *farm);
s32 Farm_GetUsedSpace(void *farm, void *goodsList);
s32 Farm_CountGoods(void *farm);
void *Digimon_FindInList(void *digimonList, s32 id);
s32 Farm_HasAnyDigimon(void);
s32 Digimon_IsAnyInTraining(void);
void *Goods_Find(void *goodsList, s32 id);
s32 Goods_GetSpaceById(void *goodsList, s32 id);
s32 Goods_GetNameNumberById(void *goodsList, s32 id);
s32 Goods_Add(u16 kind); /* returns the id of the new ones or 0 */
s32 Goods_Remove(s32 id);
s32 Farm_GetFood(void *farm, void *goodsList);
s32 Farm_GetFoodNeed(void *farm, void *digimonList, s32 *counts, s32 *needs);
s32 Farm_GetGrowthRates(void *farm, void *digimonList, void *goodsList, void *rates); /* rates: words */
s32 Farm_GetFoodLevel(void *farm, void *digimonList, void *goodsList);
s32 Farm_GetExp(void *farm, void *goodsList, void *exp); /* exp: words */
s32 Farm_HasEnoughFood(s32 index);
/* before: 0, or a block that gets a copy of SaveData.digimon before the farms train them */
void Farm_TrainAll(void *before);
void *Place_GetData(u16 map); /* row of the table of places */
s16 *Encounter_GetTable(u16 map);
void *Encounter_GetDrops(u16 dropTable);
s32 Encounter_GetWantedCount(void);

/* farm/farm_goods.c */
s32 Goods_GetNameNumber(s32 kind);
s32 Goods_GetSpace(s32 kind);
s32 Goods_GetRank(s32 kind);
s32 Goods_GetTraining(s32 kind);
void *Goods_GetEffect(s32 kind); /* FarmEffect */
void *Goods_GetChances(s32 kind);
void *Goods_GetPrice(s32 kind);
void *Goods_GetPictures(s32 kind);
s32 Goods_GetPicturePos(s32 kind, s16 *pos);
void *Goods_GetScripts(s32 kind);
s32 Training_GetNameNumber(s32 kind);
s32 Training_GetPicture(s32 kind);
void *Training_GetEffect(s32 kind); /* FarmEffect */
void *Training_GetChances(s32 kind);
void *Training_GetSuccessShow(s32 kind);
s32 Effect_GetGroup(s32 effect);
s32 Goods_DrawResult(s32 kind); /* TRAINING_... */
s32 Training_DrawResult(s32 kind);
/* before and after get the old and the new value (0 = not wanted) */
void Digimon_ChangeMaxHp(struct DigimonData *digimon, s32 change, s32 max, s32 *before, s32 *after);
void Digimon_ChangeMaxMp(struct DigimonData *digimon, s32 change, s32 max, s32 *before, s32 *after);
void Digimon_ChangeValue(s32 which, struct DigimonData *digimon, s32 change, s32 max, s32 *before, s32 *after); /* VALUE_... */
void Digimon_ChangeResist(s32 element, struct DigimonData *digimon, s32 change, s32 max, s32 *before, s32 *after);
void Digimon_AddFarmExp(s32 family, struct DigimonData *digimon, s32 exp);

/* farm/farm_pc.c */
void FarmPc_Start(void);
s32 FarmPc_IsOver(void);
void ScreenPicture_LoadFull(s32 main, s32 layer, s32 graphic, s32 palette);
void ScreenPicture_Free(u32 main, s32 layer);
s32 Text_DrawSystemLines(void *textIds, s32 count, s32 flags, Box8 box, s32 tile);
s32 Window_DrawSystemLines(u8 window, void *textIds, s32 count, s32 flags, Box8 box, s32 tile);
s32 Text_DrawInBox(void *text, s32 flags, Box8 box, s32 tile);
s32 Window_DrawTextInBox(u8 window, void *text, s32 flags, Box8 box, s32 font, s32 tile);
s32 Digimon_GetCharacterInList(void *digimonList, s32 id);
u8 BgmBoard_GetMusic(s32 board);
s32 Farm_CollectTrainings(void *farm, s32 *trainings);
u16 *Digimon_GetPlaceName(void *digimon); /* or 0 */

/* farm/farm_training.c */
void FarmTraining_Start(s32 kind); /* FARM_TRAINING_... */
s32 FarmTraining_IsOver(void);

/* farm/digimon_talk.c */
/* talk: TALK_... */
s32 DigimonTalk_Choose(s32 digimonId, s32 farmId);
s32 DigimonTalk_IsRunning(void);
void DigimonTalk_Start(u16 character, s32 digimonId, s32 farmId, s16 talk);
void DigimonTalk_Task(void);
/* layout: DIGIMON_INFO_... */
void DigimonInfo_OpenMain(void *digimon, u8 palette, s16 layout);
void DigimonInfo_OpenSub(void *digimon, u8 palette, s16 layout);
void DigimonInfo_OpenByIdMain(s32 digimonId, u8 palette, s16 layout);
void DigimonInfo_TaskMain(void);
void DigimonInfo_TaskSub(void);
void DigimonInfo_CharacterTask(void);
void DigimonInfo_ShowByIdMain(s32 digimonId);
void DigimonInfo_ReloadMain(s32 digimonId);
void DigimonInfo_ShowMain(void *digimon);
void DigimonInfo_CloseMain(void);
void DigimonInfo_CloseSub(void);
void DigimonCompare_Open(s32 digimonId, u8 palette, u8 iconPalette, s16 unread, s32 before);
void DigimonCompare_Task(void);
void DigimonCompare_Close(void);
void DigimonCompare_Show(s32 digimonId);

/* farm/farm_view.c */
void FarmView_Open(s32 farm);
void FarmView_Close(void);
void FarmView_Task(void);

/* farm/farm_event.c */
void FarmEvent_Start(void *farm, s32 goodsKind, s32 result, void *digimon, void *goodsCharacters);
void FarmEvent_Task(void);

/* farm/farm_boards.c */
void BoardList_Task(void);
void BoardScreen_Open(void *farm, s32 boards); /* BOARDS_... */
s32 BoardScreen_IsClosed(void);
void BoardScreen_Task(void);

/* farm/farm_stats.c */
void FarmStats_Open(s32 flags, s32 palette, u16 *ownerName); /* FARM_STATS_...; ownerName: the other player with FARM_STATS_PARTNER, else 0 */
s32 FarmStats_IsClosed(void);
s32 FarmStats_Close(s32 atOnce, s32 unread);
void FarmStats_Set(s32 page, void *farm, void *digimon, void *goods); /* FARM_PAGE_... */
void FarmStats_Task(void);

/* farm/farm_info.c */
void FarmInfo_Open(u32 flags, u8 palette); /* FARM_INFO_... */
void FarmInfo_Set(void *farm, void *digimon, void *goods);
void FarmInfo_SetPage(s32 page, s32 pages);
s32 FarmInfo_GetTab(void);
void FarmInfo_Close(void);
s32 FarmInfo_IsClosed(void);
s32 FarmInfo_GetInput(void);
void FarmInfo_SetActive(s32 mode);
void FarmInfo_Task(void);

/* farm/farm_map.c */
void FarmMap_Open(s32 terrain, s32 flags, s32 palette);
void FarmMap_Close(void);
s32 FarmMap_IsClosed(void);
s32 FarmMap_ShowCursor(s32 image, s32 x, s32 y);
s32 FarmMap_GetCursorPos(s32 onScreen, s16 *x, s16 *y);
s32 FarmMap_HideCursor(void);
s32 FarmMap_StartTour(void);
s32 FarmMap_StopTour(void);
s32 FarmMap_GetSelected(void);
s32 FarmMap_HoldMember(s32 place);
void FarmMap_ReleaseMember(void);
void FarmMap_ShowMembers(void *ids, void *digimon, s32 shuffled);
void FarmMap_HideMembers(void);
void FarmMap_ShowGoods(void *ids, void *goods);
void FarmMap_HideGoods(void);
s32 FarmMap_GetCursorScreenPos(s16 *out); /* out: two halfwords */
s32 FarmMap_GetMemberCharacter(s32 place); /* or -1 */
s32 FarmMap_GetMemberId(s32 place); /* or 0 */
void *FarmMap_LookAtGoods(s32 place);
void FarmMap_Task(void);

/* farm/farm_menu.c */
void FarmMenu_Open(s32 choice);
s32 FarmMenu_IsClosed(void);
s32 FarmMenu_GetChoice(void);
void FarmMenu_Task(void);

/* farm/farm_talk.c */
void FarmTalk_Open(void *farm, void *digimonList);
s32 FarmTalk_IsClosed(void);
void FarmTalk_Task(void);

/* farm/farm_pc_choice.c */
void FarmPcChoice_Open(s32 choice);
void FarmPcChoice_Close(void);
s32 FarmPcChoice_GetInput(void);
void FarmPcChoice_SetActive(s32 mode);
s32 FarmPcChoice_GetChoice(void);
void FarmPcChoice_End(void);
void FarmPcChoice_Task(void);

/* farm/goods_info.c */
void GoodsInfo_Open(void *farm, s32 backgroundPalette, s32 spritePalette, s32 characterPalette);
void GoodsInfo_Close(void);
s32 GoodsInfo_IsClosed(void);
void GoodsInfo_UpdateFarm(void);
void GoodsInfo_Show(s32 kind);
void GoodsInfo_Task(void);

/* farm/goods_list.c */
void GoodsList_Open(void *farm, s32 order, s32 lastGoodsId); /* GOODS_BY_... */
void GoodsList_Close(void);
s32 GoodsList_IsClosed(void);
s32 GoodsList_GetResult(void);
s32 GoodsList_GetKind(void);
s32 GoodsList_GetGoodsId(void);
s32 GoodsList_GetOrder(void);
void GoodsList_Task(void);

/* farm/farm_goods_screen.c */
void FarmGoodsScreen_Open(void *farm);
s32 FarmGoodsScreen_IsClosed(void);
void FarmGoodsScreen_End(void);
void FarmGoodsScreen_Task(void);

/* farm/farm_pc_menu.c */
void FarmPcMenu_Open(s32 choice);
s32 FarmPcMenu_GetResult(void);
void FarmPcMenu_Close(void);
s32 FarmPcMenu_IsClosed(void);
s32 FarmPcMenu_GetChoice(void);
void FarmPcMenu_End(void);
void FarmPcMenu_Task(void);

/* farm/training_screen.c */
void TrainingScreen_Open(void *farm);
s32 TrainingScreen_IsClosed(void);
void TrainingScreen_Task(void);
void TrainingScreen_AddStress(void *digimon);

/* farm/pen_training.c */
void PenTraining_Open(void *farm, s32 training);
s32 PenTraining_IsClosed(void);
void PenTraining_Task(void);

/* farm/training_info.c */
void TrainingInfo_Open(void);
void TrainingInfo_Close(void);
s32 TrainingInfo_IsClosed(void);
void TrainingInfo_Show(s32 training);
void TrainingInfo_End(void);
void TrainingInfo_Task(void);

/* farm/training_list.c */
void TrainingList_Open(s32 training, s32 *trainings, s32 count);
s32 TrainingList_IsClosed(void);
s32 TrainingList_GetChoice(void);
void TrainingList_Task(void);
s32 StressGauge_Create(s32 character, s32 digimonId); /* returns the id of its task */
void StressGauge_Delete(s32 taskId);
void *StressGauge_GetDigimon(s32 taskId);
void StressGauge_End(void);
void StressGauge_Task(void);

/* farm/farm_browser.c */
void FarmBrowser_Open(void);
s32 FarmBrowser_IsClosed(void);
void FarmBrowser_End(void);
void FarmBrowser_Task(void *unread);

/* farm/training_digimon.c */
/* digimon: all Digimon as they were before the training, as Farm_TrainAll kept them; 0 = those of the save data */
void TrainingDigimon_Open(void *digimon);
s32 TrainingDigimon_GetAnswer(void);
void TrainingDigimon_Task(void);

/* farm/main_menu_farm.c */
void MainMenuFarm_Open(void);
s32 MainMenuFarm_IsClosed(void);

/* farm/training_farms.c */
void TrainingFarms_Open(void);
s32 TrainingFarms_GetAnswer(void);
void TrainingFarms_Task(void);

/* farm/training_goods_list.c */
void TrainingGoodsList_Open(u8 palette, u8 spritePalette);
void TrainingGoodsList_Close(void);
s32 TrainingGoodsList_IsClosed(void);
s32 TrainingGoodsList_GetAnswer(void);
void TrainingGoodsList_SetMode(s32 mode);
s32 TrainingGoodsList_GetGoods(void);
void TrainingGoodsList_Task(void);

/* farm/training_food.c */
void TrainingFood_Open(void);
s32 TrainingFood_GetAnswer(void);
void TrainingFood_Task(void);

/* farm/training_food_panel.c */
void TrainingFoodPanel_Open(s32 palette, s32 spritePalette);
void TrainingFoodPanel_Close(void);
s32 TrainingFoodPanel_IsClosed(void);
s32 TrainingFoodPanel_GetAnswer(void);
void TrainingFoodPanel_SetMode(s32 mode);
s32 TrainingFoodPanel_GetFarm(void);
void TrainingFoodPanel_Task(void);

#endif
