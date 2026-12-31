#ifndef SHARED_OV06_H
#define SHARED_OV06_H
/* Functions of overlay 6 that another file of it, another overlay or arm9 calls (stage B), in address
   order. Name = name of the definition in src. Same words as in arm9_game_c.h.
   Declared elsewhere and not repeated here: 02285088 022850FC 02285174 02286030 02286090 02286138 02292DE8 02292E38
   0229623C 02296294 in overlays.h; 022861D4 022867B8 0228A2D4 0228A384 0228A3A0 0228A3CC 02290058 022900EC 0229010C
   02290138 in ov14.h.
   Not together with ov07.h in one file: both overlays lie at the same addresses. */
#include "types.h"

/* definition void; ROM: both ways out leave a result in r0 (022841D8 unless it is -1, else 02283E94), 0228F340 stores it */
s32 func_ov06_02283DE0(s32 id, s32 b);
s32 func_ov06_022845AC(void);
void func_ov06_022845C8(u16 a, s32 b, s32 c, s16 d); /* a: definition s16, ROM narrow u16 1 of 1 */
void func_ov06_02285FC4(s32 id); /* lost: id goes on to 02032AE4 */
void func_ov06_02285FE4(s32 a);
void func_ov06_02286834(s32 i);
void func_ov06_02286BD8(s32 a);
void func_ov06_02286C44(void);
void func_ov06_02288574(void *a, s32 b, s32 c, void *d, void *e); /* a, d, e: definition s32, stored; 02288650 reads through them */
void func_ov06_02289E34(void *a, s32 b); /* a: definition s32, stored; 02289F2C reads through it */
s32 func_ov06_02289E98(void);
void func_ov06_0228BBE0(u32 a, u8 b);
void func_ov06_0228BC7C(void *a, void *b, void *c); /* definition s32: it stores them; ROM: addresses in 13 of 15 calls */
void func_ov06_0228BCC0(s32 a, s32 b);
s32 func_ov06_0228BCDC(void);
void func_ov06_0228BCEC(void); /* K3: ov06 022962E8 hands over one; r0 is overwritten first */
s32 func_ov06_0228BD4C(void); /* K3, the same */
s32 func_ov06_0228BD68(void);
void func_ov06_0228BD78(s32 k);
void func_ov06_0228C7E8(s32 a, s32 b, s32 c);
void func_ov06_0228C860(void);
s32 func_ov06_0228C88C(void);
s32 func_ov06_0228C8A8(s32 id, s32 x, s32 y);
s32 func_ov06_0228C9F0(s32 mode, s16 *x, s16 *y);
s32 func_ov06_0228CAA0(void);
s32 func_ov06_0228CB04(void);
s32 func_ov06_0228CB8C(void);
s32 func_ov06_0228CC28(void);
s32 func_ov06_0228CC50(s32 n);
void func_ov06_0228CCFC(void);
void func_ov06_0228CDA8(void *a, void *b, s32 c); /* a, b: definition s32; ROM: computed and fixed addresses */
void func_ov06_0228CE1C(void);
void func_ov06_0228CE64(void *a, void *b); /* the same */
void func_ov06_0228CEBC(void);
s32 func_ov06_0228CEE0(s16 *out); /* stores two halfwords */
s32 func_ov06_0228CF50(s32 i); /* list entry or -1 */
s32 func_ov06_0228CF9C(s32 i); /* list entry or 0 */
void *func_ov06_0228CFE8(s32 n);
void func_ov06_0228E830(s32 a);
s32 func_ov06_0228E8BC(void);
s32 func_ov06_0228E8D8(void);
/* farm: SaveFarm, stored, 0228F340 reads members through it; digimon: DigimonData[0x28], stored. The one caller, arm9 020D2184,
   hands over the addresses &farms[i] and digimon of the save data */
void func_ov06_0228F164(void *farm, void *digimon);
s32 func_ov06_0228F1E4(void);
void func_ov06_0228FAAC(s32 a);
void func_ov06_0228FAFC(void);
s32 func_ov06_0228FB1C(void);
void func_ov06_0228FB2C(s32 a);
s32 func_ov06_0228FB98(void);
void func_ov06_02290128(void);
void func_ov06_02290DF0(void *a, s32 b, s32 c); /* a: definition s32, stored; 022921BC and 0229298C use it as a record. c is not read, but both callers load it */
void func_ov06_02290EA8(void);
s32 func_ov06_02290EC8(void);
s32 func_ov06_02290EE4(void);
s32 func_ov06_02290EF4(void);
s32 func_ov06_02290F30(void);
s32 func_ov06_02290F5C(void);
void func_ov06_0229310C(s32 a);
s32 func_ov06_02293160(void);
void func_ov06_02293170(void);
s32 func_ov06_02293190(void);
s32 func_ov06_022931AC(void);
void func_ov06_022935A0(void *a); /* definition s32, stored; goes to 020D2DD8, which reads through it */
s32 func_ov06_0229361C(void);
void func_ov06_022937F8(void *o);
void func_ov06_0229385C(void *a, s32 b); /* a: the word of 022935A0; goes to 020CD5F4 */
s32 func_ov06_02293908(void);
void func_ov06_022950D8(void);
void func_ov06_02295138(void);
s32 func_ov06_02295158(void);
void func_ov06_02295174(s32 x);
void func_ov06_02295684(s32 a, s32 *list, s32 n); /* list: words, compared signed */
s32 func_ov06_02295744(void);
s32 func_ov06_02295760(void);
s32 func_ov06_02295F2C(s32 a, s32 b); /* lost: result of 020824B8, its caller uses it */
void func_ov06_02295F84(s32 id); /* definition void *; goes on to 02082478 (task id) */
void *func_ov06_02295FB8(s32 id); /* lost: id goes on to 02082478. Result: a record, 022937F8 reads through it */

/* Tasks, only their addresses are used (most bodies declare them as u8 []) */
void func_ov06_02284628(void);
void func_ov06_022851F4(void);
void func_ov06_02285504(void);
void func_ov06_02285E1C(void);
void func_ov06_0228625C(void);
void func_ov06_02286EC4(void);
void func_ov06_02288650(void);
void func_ov06_02289014(void);
void func_ov06_02289F2C(void);
void func_ov06_0228A89C(void);
void func_ov06_0228BFF8(void);
void func_ov06_0228D280(void);
void func_ov06_0228EA5C(void);
void func_ov06_0228F340(void);
void func_ov06_0228FD34(void);
void func_ov06_0228FDE8(void);
void func_ov06_022902C0(void);
void func_ov06_02291294(void);
void func_ov06_02292E68(void);
void func_ov06_02292E84(void);
void func_ov06_02293238(void);
void func_ov06_02293278(void);
void func_ov06_0229369C(void);
void func_ov06_02293D34(void);
void func_ov06_022954FC(void);
void func_ov06_022955C8(void);
void func_ov06_02295A4C(void);
void func_ov06_022960E8(void);
void func_ov06_02296118(void);
void func_ov06_022962CC(void);
void func_ov06_022962E8(void *o); /* the definition has the parameter; whether the task system hands one over: not checked */

#endif
