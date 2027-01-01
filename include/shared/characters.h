/* The characters that walk about on the maps, their pictures, flags, poses and paths. */
#ifndef SHARED_CHARACTERS_H
#define SHARED_CHARACTERS_H
#include "types.h"

struct MapCharacter;

/* ---- constants ---- */

/* Slots of characters on each screen */
enum {
    MAX_CHARACTERS = 0x30
};

/* Flags of a character, for Character_SetFlagsMain, Character_AddFlagsMain, Character_ClearFlagsMain and their Sub partners */
enum {
    CHARACTER_IN_USE = 1,               /* set by the functions that make a character */
    CHARACTER_HAS_CAMERA = 2,           /* the map follows it */

    CHARACTER_ROLE = 0xf0,              /* the bits of the role, one of the next seven */
    CHARACTER_PLAYER = 0x10,
    CHARACTER_FOLLOWER_1 = 0x20,        /* the first behind the player */
    CHARACTER_FOLLOWER_2 = 0x30,
    CHARACTER_FOLLOWER_3 = 0x40,
    CHARACTER_STANDING = 0x50,
    CHARACTER_WANDERING = 0x60,
    CHARACTER_ON_SCREEN = 0x70,         /* not on a map but on the screen of a menu or scene, which moves it itself; no code asks for it */

    CHARACTER_COLLIDES = 0x100,         /* the map and the other characters stop it */
    CHARACTER_IGNORES_MAP = 0x200,      /* only the other characters do */
    CHARACTER_IGNORES_OTHERS = 0x400,   /* only the map does; it is not in the way of the others either */
    CHARACTER_HIDDEN = 0x1000,          /* not drawn */
    CHARACTER_STEP_EFFECTS = 0x2000,    /* areas and the effects of its steps count for it as for the player */
    CHARACTER_KEEP_POSE = 0x4000,       /* the pose does not follow the walk */
    CHARACTER_ANIM_OFF = 0x8000,        /* the animation stands still */
    CHARACTER_ACTION_OFF = 0x10000,     /* it does nothing by itself */
    CHARACTER_NOT_SOLID = 0x20000,      /* CHARACTER_COLLIDES has no effect */
    CHARACTER_NO_SHADOW = 0x40000,
    CHARACTER_ACTIVE_OFFSCREEN = 0x80000,       /* a standing one goes on while it is outside the screen */
    CHARACTER_HAS_SCRIPT = 0x100000     /* set by char_talk_sub */
};

/* Colour for Character_BlinkMain and Character_BlinkSub */
enum {
    BLINK_LIGHT = 0x421                 /* one step each of red, green and blue: the character gets lighter and darker again */
};

/* Sides of a character (Character_SetSides); two together = slanting */
enum {
    SIDE_UP = 1,
    SIDE_LEFT = 2,
    SIDE_DOWN = 4,
    SIDE_RIGHT = 8
};

/* Poses of a character (Character_SetPose): numbers of the animations in its file. Some kinds have more than these */
enum {
    POSE_UP = 0,
    POSE_UP_RIGHT = 1,
    POSE_RIGHT = 2,
    POSE_DOWN_RIGHT = 3,
    POSE_UP_LEFT = 4,
    POSE_LEFT = 5,
    POSE_DOWN_LEFT = 6,
    POSE_DOWN = 7,
    POSE_WALK = 8,                      /* added to one of the others: it walks that way */
    POSE_FRONT = 0x10,                  /* seen from the front, one picture: the Digimon that is being talked to */

    /* only the Digimon have these */
    POSE_CHEER = 0x11,                  /* hops with raised arms: its level rises, it is the selected form, it can wear the piece of the shop */
    POSE_STILL_DOWN_LEFT = 0x15         /* the last of four that stand still in the slanted directions; in the battle: it has no HP */
};

/* Character_WalkTo and its sisters: mode and speed */
enum {
    WALK_EIGHT_WAYS = 0,        /* level, upright or slanting, never anything between */
    WALK_STRAIGHT = 1,          /* the straight line to the goal */

    WALK_AT_ONCE = -1           /* speed: is at the goal in the next frame */
};

/* ---- types ---- */

/* The start of a MapCharacter (characters.c): the whole pixels of its place */
typedef struct CharacterPlace {
    u8 pad0[2];
    s16 x;
    u8 pad4[2];
    s16 y;
} CharacterPlace;

/* The files of each kind of character: one table of 906 rows of four numbers (map_spawns.c). The code reaches each column through an
   address of its own, so there are four names for it: in gCharacterAnimIds, gCharacterPaletteIds and gCharacterMaskIds the field "file" is
   the column of that name; only for gCharacterImageIds the other fields are right too */
typedef struct CharacterFiles {
    u16 file;
    u16 animFile;
    u16 paletteFile;
    u16 maskFile;
} CharacterFiles;

/* A character that stands on a map from the start. Each map has a list, which ends with kind 0xffff */
typedef struct MapSpawn {
    u16 kind;
    s16 x;
    s16 y;
    s16 pose;           /* POSE_... */
    u16 order;          /* as in Character_SetOrderMain */
    u16 mapPriority;    /* as in Character_SetMapPriorityMain */
    u8 palette;
    u8 pad;
} MapSpawn;

/* Which places of the collision map a standing character takes */
typedef struct MapMask {
    s32 width;
    s32 height;
    u8 bits[1];         /* the length is in the file */
} MapMask;

/* Animation file of a map character. An animation (a pose) ends with a frame whose picture and time are 0xffff, the file with 0xfffe */
typedef struct MapAnimFrame {
    s16 x;              /* 0x00: the place of the character inside the picture */
    s16 y;
    u16 width;          /* 0x04: size of its box for collisions */
    u16 height;
    u16 flip;           /* 0x08: 1 = left and right, 2 = top and bottom, 3 = both */
    u16 picture;        /* 0x0a: number in the MapImage */
    u16 time;           /* 0x0c: frames */
} MapAnimFrame;

typedef struct MapAnimFile {
    u16 shape;          /* 0x00: 0 to 11, size of the pictures, see Character_CreateMain */
    u16 shadow;         /* 0x02: number of the shadow (kind 0x382 + shadow), 0xffff = none */
    s16 halfWidth;      /* 0x04: of the picture, in pixels */
    s16 height;         /* 0x06: 0 = not given */
    u16 stepEffect;     /* 0x08: what appears under the feet, 0 or 1 = two sorts, 2 = nothing */
    MapAnimFrame frames[1]; /* 0x0a */
} MapAnimFile;

/* Pictures of a map character, 4 bits for each pixel */
typedef struct MapImage {
    s32 frames;         /* number of pictures */
    s32 frameSize;      /* bytes of one */
    u8 pixels[4];       /* 0x08: the length is in the file */
} MapImage;

/* A loaded palette */

typedef struct SizedFile {
    u16 size;
    u16 pad;
    void *data;
} SizedFile;

/* ---- variables ---- */

extern const CharacterFiles gCharacterAnimIds[906];     /* index into gCharacterAnims */
extern const CharacterFiles gCharacterPaletteIds[906];  /* index into gCharacterPalettes */
extern const CharacterFiles gCharacterMaskIds[906];     /* index into gCharacterMasks, 0xffff = none */
extern const CharacterFiles gCharacterImageIds[906];    /* index into gCharacterImages */
extern const MapSpawn *gMapSpawns[265];                 /* by map */
/* The loaded files, and how many characters use each one */
extern u8 gCharacterImageRows[890];                     /* palette row for which the picture was loaded, 0xff = none */
extern s8 gCharacterAnimUsers[890];
extern s8 gCharacterPaletteUsers[906];
extern s8 gCharacterImageUsers[890];
extern MapMask *gCharacterMasks[890];
extern MapAnimFile *gCharacterAnims[890];
extern MapImage *gCharacterImages[890];
extern SizedFile gCharacterPalettes[906];

/* ---- functions, by the file that defines them ---- */

/* field/characters.c */
void Character_InitAll(void);
void Character_StartMain(void);
void Character_StartSub(void);
void Character_StartSizedMain(s32 tiles);
void Character_StartSizedSub(s32 tiles);
void Character_StopMain(void);
void Character_StopSub(void);
/* slot: place of the character on its screen, 0 to MAX_CHARACTERS - 1 */
s32 Character_CreateMain(u16 kind, s16 x, s16 y, u16 palette);
s32 Character_CreateSub(u16 kind, s16 x, s16 y, u16 palette);
void Character_CreateAtMain(u16 kind, s32 x, s32 y, u16 palette, u32 slot);
void Character_CreateAtSub(u16 kind, s32 x, s32 y, u16 palette, u32 slot);
void Character_SetDrawModeMain(u32 slot, u32 mode);
void Character_SetDrawModeSub(u32 slot, u32 mode);
void Character_SetFlagsMain(u32 slot, u32 flags); /* CHARACTER_... */
void Character_SetFlagsSub(u32 slot, u32 flags);
void Character_AddFlagsMain(u32 slot, u32 flags);
void Character_AddFlagsSub(u32 slot, u32 flags);
void Character_ClearFlagsSub(u32 slot, u32 mask);
void Character_RemoveAllMain(void);
void Character_RemoveAllSub(void);
void Character_RemoveMain(u32 slot);
void Character_RemoveSub(u32 slot);
/* They return a MapCharacter (characters.c) or 0 */
void *Character_GetMain(u32 slot);
void *Character_GetSub(u32 slot);
void *Character_FindByFlagsMain(u32 mask);
void *Character_FindByFlagsSub(u32 mask);
void Character_SetSides(struct MapCharacter *character, u8 sides); /* SIDE_... */
void Character_SetFrame(struct MapCharacter *character, s32 frame);
void Character_SetPose(void *character, s32 pose); /* POSE_... */
void Character_StartStandingMain(s32 slot);
void Character_StartStandingSub(s32 slot);
void Character_WanderMain(s32 slot, s32 width, s32 height);
void Character_WanderSub(s32 slot, s32 width, s32 height);
void Character_StopWanderMain(s32 slot);
void Character_StopWanderSub(s32 slot);
void Character_ResumeWanderMain(s32 slot);
void Character_ResumeWanderSub(s32 slot);
void Character_EndWanderMain(s32 slot);
void Character_EndWanderSub(s32 slot);
void Character_WalkToMain(s32 slot, u8 mode, s16 x, s16 y, s8 speed); /* WALK_... */
void Character_WalkToSub(s32 slot, u8 mode, s16 x, s16 y, s8 speed);
void Character_WalkByMain(s32 slot, u8 mode, s32 dx, s32 dy, s8 speed);
void Character_WalkBySub(s32 slot, u8 mode, s32 dx, s32 dy, s8 speed);
u8 Character_IsWalkDoneMain(s32 slot);
u8 Character_IsWalkDoneSub(s32 slot);
void Character_StopWalkSub(s32 slot);
void Character_BeginPathMain(u16 slot, s16 loops, u8 list);
void Character_BeginPathSub(u16 slot, s16 loops, u8 list);
u8 Character_IsPathDoneMain(s32 slot);
u8 Character_IsPathDoneSub(s32 slot);
void CharacterPath_EndMain(void);
void CharacterPath_EndSub(void);
/* Steps of a path, which Character_BeginPathMain and its sister start */
void CharacterPath_AddWalkMain(u8 mode, s16 x, s16 y, s8 speed);
void CharacterPath_AddWalkSub(u8 mode, s16 x, s16 y, s8 speed);
void CharacterPath_AddTimedWalkMain(u8 mode, s16 x, s16 y, s8 frames);
void CharacterPath_AddTimedWalkSub(u8 mode, s16 x, s16 y, s8 frames);
void CharacterPath_AddWalkByMain(u8 mode, s16 dx, s16 dy, s8 speed);
void CharacterPath_AddWalkBySub(u8 mode, s16 dx, s16 dy, s8 speed);
void CharacterPath_AddWaitWalkMain(void);
void CharacterPath_AddWaitWalkSub(void);
void CharacterPath_AddWaitMain(s16 frames);
void CharacterPath_AddWaitSub(s16 frames);
void CharacterPath_AddSidesMain(u8 sides);
void CharacterPath_AddSidesSub(u8 sides);
void CharacterPath_AddTurnOnMain(void);
void CharacterPath_AddTurnOnSub(void);
void CharacterPath_AddTurnOffMain(void);
void CharacterPath_AddTurnOffSub(void);
void CharacterPath_AddPoseMain(s16 pose);
void CharacterPath_AddPoseSub(s16 pose);
void CharacterPath_AddAnimOnMain(void);
void CharacterPath_AddAnimOnSub(void);
void CharacterPath_AddAnimOffMain(void);
void CharacterPath_AddAnimOffSub(void);
void CharacterPath_AddFrameMain(s16 frame);
void CharacterPath_AddFrameSub(s16 frame);
void Character_StopPathMain(s32 slot);
void Character_StopPathSub(s32 slot);
void Character_BlinkMain(s32 slot, u16 color);
void Character_BlinkSub(s32 slot, u16 color);
void Character_StopBlinkMain(s32 slot);
void Character_StopBlinkSub(s32 slot);
void Character_SaveAll(void);
void Character_RestoreAll(void);
void Character_RestoreTrail(void);
void Camera_FollowCharacterMain(s32 slot, s32 speed);
void Camera_FollowCharacterSub(s32 slot, s32 speed);
void Camera_LeaveCharacterMain(s32 slot);
void Camera_LeaveCharacterSub(s32 slot);
void Character_TurnOnMain(s32 slot);
void Character_TurnOnSub(s32 slot);
void Character_TurnOffMain(s32 slot);
void Character_TurnOffSub(s32 slot);
void Character_AnimOnMain(s32 slot);
void Character_AnimOnSub(s32 slot);
void Character_AnimOffMain(s32 slot);
void Character_AnimOffSub(s32 slot);
void Character_ActionOnMain(s32 slot);
void Character_ActionOnSub(s32 slot);
void Character_ActionOffMain(s32 slot);
void Character_ActionOffSub(s32 slot);
void Character_ShowMain(s32 slot);
void Character_ShowSub(s32 slot);
void Character_HideMain(s32 slot);
void Character_HideSub(s32 slot);
void Character_SolidOnMain(s32 slot);
void Character_SolidOnSub(s32 slot);
void Character_SolidOffMain(s32 slot);
void Character_SolidOffSub(s32 slot);
void Character_ShadowOnMain(s32 slot);
void Character_ShadowOnSub(s32 slot);
void Character_ShadowOffMain(s32 slot);
void Character_ShadowOffSub(s32 slot);
void Character_SetMapPriorityMain(s32 slot, u16 place);
void Character_SetMapPrioritySub(s32 slot, u16 place);
void Character_SetOrderMain(s32 slot, u16 order);
void Character_SetOrderSub(s32 slot, u16 order);

#endif
