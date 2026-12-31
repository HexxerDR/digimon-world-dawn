/* The console of the C library: characters go to and come from the debugger by a software interrupt (semihosting). The first
 * two functions are asm by origin (a software interrupt, no C for it).
 * Public code: pokeheartgold, lib/MSL_C/src/msl_semihosting.c and msl_console_io.c, one object in pokediamond
 * (RUNTIME_ARM_semihosted_console_io). Changes:
 * - types.h is the one of the fossil-fighters project, like in the other files of the C library; no force_active, no nitro/code32.h.
 * - sys_exit (020296B8, called by _ExitProcess) stands inside sys_readc, because the ROM's function list has the two as one
 *   function (020296A4, 24 bytes hexadecimal), as in our own C. The bytes are the same.
 * - each asm function has nofralloc, so that the compiler adds no return behind the last instruction. */
#include "types.h"

void sys_writec(const char *c);
int sys_readc(void);

asm void sys_writec(const char *c) {
    nofralloc
    str lr, [sp, #-4]!
    mov r1, r0
    mov r0, #3
    swi 0x123456
    ldr pc, [sp], #4
}

asm int sys_readc(void) {
    nofralloc
    str lr, [sp, #-4]!
    mov r1, #0
    mov r0, #7
    swi 0x123456
    ldr pc, [sp], #4
    // 020296B8: sys_exit
    mov r1, #0
    mov r0, #0x18
    swi 0x123456
    mov pc, lr
}

int __read_console(int handle, u8 *buf, u32 *length, void *data) {
    u32 i, size = *length;
    for (i = 0; i < size; i++) {
        if ((buf[i] = sys_readc()) == 13 || buf[i] == 10) {
            *length = i + 1;
            break;
        }
    }
    return 0;
}

int __write_console(int handle, const char *buffer, u32 *count, void *ref) {
    u32 i;
    u32 size = *count;
    for (i = 0; i < size; i++) {
        sys_writec(buffer + i);
    }
    return 0;
}

int __close_console(u32 handle) {
    return 0;
}
