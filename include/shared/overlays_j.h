#ifndef SHARED_OVERLAYS_J_H
#define SHARED_OVERLAYS_J_H
/* Functions of overlays 12, 15 and 17 that the script commands (arm9_0203e12c, queue O10 of merge wave 4) call and no other
   shared header declares. The overlays share their addresses; the module stands in every name. */
#include "types.h"

/* overlay 15, loaded by 0202A610(15). thread: number of the script thread that waits */
void func_ov15_022A4CA0(u8 thread, s16 b); /* b: 02041B24 hands over the s16 of 02049800; kept at +0x26, which 022A4D20 reads with ldrsh */
void func_ov15_022A4EB4(u8 thread, u16 b, s32 c, s32 d); /* b: ROM narrow 1 of 1 */
void func_ov15_022A5690(u8 thread, u16 b);
void func_ov15_022A56DC(u8 thread, s32 b, s32 c, s32 d);

/* overlay 17, loaded by 0202A610(13). Both stand in the table 0211DA7C of arm9_0203e12c */
void func_ov17_022A4CA0(void *thread);
void func_ov17_022A6648(void *thread); /* its only caller 0203F360 calls all four through the table with r0 = thread; the body does not read it */

/* overlay 12, loaded by 0202A610(10): a pair of the tables 0211DA8C and 0211DAA0 */
void func_ov12_022A5710(void);
u8 func_ov12_022A56F4(void);

#endif
