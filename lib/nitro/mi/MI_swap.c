/* MI_swap of the NitroSDK: swap a word. The SDK's own assembly.
 * Public code: pret/pokediamond, arm9/lib/NitroSDK/src/MI_swap.c. Unchanged. */
#include "nitro/types.h"
#include "MI_swap.h"

#include "code32.h"

/*
 * Exchange 32 bits of data between register and memory.
 *
 * The SDK also defines an 8-bit version of this routine,
 * but it is not linked in pokediamond.
 */

asm u32 MI_SwapWord(register u32 setData, register vu32 * destp)
{
    swp setData, setData, [destp]
    bx lr
}
