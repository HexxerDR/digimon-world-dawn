#ifndef SHARED_OV07_H
#define SHARED_OV07_H
/* Functions of overlay 7 that another file of it or arm9 calls (stage B), in address order. Name = name of
   the definition in src. 02290138 (called by ov14) is declared nowhere here: ov14.h has the function of overlay 6 at that
   address. Not together with ov06.h in one file: both overlays lie at the same addresses.
   022A4784 (state of file ov07_02288af4) is not declared: 02292A4C uses it only to reach 022A4798, 022A47B0 and 022A4810,
   which are objects of its own file. */
#include "types.h"
#include "shared/globals.h" /* DigimonData */

/* Stands in the file that defines the function. 0228BD78 is not declared: only its own file calls the function of overlay 7,
   the calls in arm9 mean the one of overlay 6 */
struct Ov07Work;

void func_ov07_02283DE0(struct Ov07Work *o);
u8 func_ov07_02283EBC(void);
void func_ov07_02283EDC(void);
void func_ov07_02288AF4(DigimonData *digimon); /* arm9 020CBA9C hands over &SaveData.digimon[n] */
u8 func_ov07_02289340(void);
u8 func_ov07_022920CC(void);
void func_ov07_022920EC(void);
u8 func_ov07_02293828(void);
void func_ov07_02293848(void);
void func_ov07_0229409C(void); /* task, only its address is used */
void func_ov07_0229AE90(s32 a);
u8 func_ov07_0229B0A8(void);
u8 func_ov07_0229DC28(void);
void func_ov07_0229DE7C(void);

#endif
