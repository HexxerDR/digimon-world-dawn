#ifndef SHARED_ARM9_ARGS_H
#define SHARED_ARM9_ARGS_H
/* Prototypes that some matched bodies contradict in the NUMBER of arguments: the body leaves an
   argument out (the value is still in r0, so the bytes agree) or passes one that the function does not take.
   With the right prototype such a body does not compile. The prototypes are kept apart so that a file can be merged
   before we have decided about those bodies. List of the bodies: . */
#include "types.h"

/* 02082478 reads r0 only (matched definition). Returns the task object with this id or 0. Object type differs per
   task, so void *. */
void *sub_02082478(u32 id);
/* Takes the task object, returns its id (matched definition). */
u32 sub_020824b8(void *task);

void *sub_02032b4c(s32 i); /* record of 0x164 bytes or 0, as 02032AE4; definition s32 */
/* 0203DB14 reads the text through r0 (matched definition). */
s32 sub_0203db14(u16 *text);
/* ROM: one parameter, r1 is overwritten at once. Result UNDECIDABLE: r0 holds what 0203D390 returned, but only on one of
   the two ways, and none of the 16 calls uses it; void as in the definition. */
void sub_0203d354(s32 file);
void sub_0203d524(void);
/* Lost parameter: 020DC300(s32) behind it. The one caller that writes an argument hands over a function. */
void sub_020d9a9c(void *fn);
/* Definition u8. ROM: 255 calls, none extends, some hand over a word = wide. */
void sub_0204f99c(s32 id);

/* ROM: ldr r0, =address / ldrh r0, [r0, #n] / bx lr. No argument, returns u16. */
u16 sub_02080abc(void);
u16 sub_02080aec(void);
u16 sub_0208117c(void);

#endif
