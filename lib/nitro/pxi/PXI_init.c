/* PXI_init: starts the PXI.
 * Our own C. */
void PXI_InitFifo(void);

/* 0x02008D00 */
void PXI_Init(void)
{
    PXI_InitFifo();
}
