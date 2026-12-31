#include "types.h"

/* DWCi_GT2PingCallback (NitroDWC dwc_main.c): tail call to DWCi_PingCallback. Merged into the function-list
   entry of 0x0209C338 (DWCi_GT2ClosedCallback). */
void func_020A88A8(void *connection, int latency);

void func_arm9_0209C6B4(void *connection, int latency)
{
    func_020A88A8(connection, latency);
}
