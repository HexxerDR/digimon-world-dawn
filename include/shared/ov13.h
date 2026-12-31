#ifndef SHARED_OV13_H
#define SHARED_OV13_H
/* Functions of overlay 13 that arm9 calls (stage C), in address order. Name = name of the definition in src.
   022A4CA0 is also the first address of other overlays: arm9 020CC2E4 is the caller that means this one. */
#include "types.h"

/* The first nine are three groups of start, step and end; arm9 020CC2E4, 020CC398 and 020CC444 run them. o: their task
   object, its fields stand in the file */
void func_ov13_022A4CA0(void *o, void *mon); /* mon: 021F7C34, kept at o + 0x5c */
void func_ov13_022A4F5C(void *o);
void func_ov13_022A4FAC(void *o);
void func_ov13_022A6D18(void *o); /* K3: the definition has three more; the caller sets r0 only and r1 is overwritten at once */
void func_ov13_022A6E78(void *o);
void func_ov13_022A6EC8(void *o);
void func_ov13_022A85D0(void *o);
void func_ov13_022A8848(void *o);
void func_ov13_022A8898(void *o);
void func_ov13_022A9E74(u8 a, u16 b); /* a: definition s32; ROM narrow 1 of 1 */
void func_ov13_022A9FC4(u8 a); /* the same */

#endif
