#ifndef SHARED_OVERLAYS_H_H
#define SHARED_OVERLAYS_H_H
/* Functions of overlays 3, 8, 9, 11 and 12 that the arm9 files of merge wave 3 call and no other shared header declares
  . The overlays share their addresses, so the module stands in every name; the caller tells which one is
   meant. */
#include "types.h"

/* overlay 3; arm9 020DDE88 calls it with a heap block. It returns only when the program of overlay 3 ends */
s32 func_ov03_02233FD8(void *heap, s32 b, s32 size); /* heap: definition s32; ROM: result of 020DBDA0, goes back to 020DBE10 */

/* overlay 8, called by 020CB9C8. o: its task object */
void func_ov08_02287108(void *o);
void func_ov08_02287308(void *o);
void func_ov08_02287698(void *o);

/* overlay 9: four scenes of start, end and step; arm9 020D9FEC, 020DA0A0, 020DA154 and 020DA208 run one each and hand over
   their task object (+0x7a = 0 to 3). K3: the object stays in r0 at all twelve calls and every body reads it. Step: not
   0 = the scene is over */
void func_ov09_02283DE0(void *o);
void func_ov09_02283F84(void *o);
s32 func_ov09_02283FD4(void *o);
void func_ov09_02285630(void *o);
void func_ov09_02285838(void *o);
s32 func_ov09_02285888(void *o);
void func_ov09_022864A4(void *o);
void func_ov09_022866AC(void *o);
s32 func_ov09_022866FC(void *o);
void func_ov09_02287B08(void *o);
void func_ov09_02287D18(void *o);
s32 func_ov09_02287D6C(void *o); /* definition long */

/* overlay 11; 020CBA20 calls this 022A4CA0: it tests the result, and only the one of overlay 11 returns something */
u8 func_ov11_022A4CA0(void);

/* overlay 12 */
void func_ov12_022A4CA0(void); /* start; 020E16C4 calls this one (its next call is 022A5998) */
void func_ov12_022A51B4(s32 mode);
u8 func_ov12_022A5998(void); /* 1 = over */

#endif
