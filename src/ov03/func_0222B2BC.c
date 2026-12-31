#include "types.h"

/* Thumb. Fills a 12-byte stack record with func_ov03_0222B2F0 and hands it to the function
   pointer stored in a global. */
extern void func_ov03_0222B2F0(void *rec);
extern void (*data_0225252C)(void *rec);

void func_ov03_0222B2BC(void)
{
    u32 rec[3];
    func_ov03_0222B2F0(rec);
    data_0225252C(rec);
}
