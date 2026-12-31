// Metrowerks runtime: process exit through semihosting.
//
// Public code: fossil-fighters, libs/runtime/src/exit_process.c. One change: sys_exit (020296B8) has its name from
// pokediamond, RUNTIME_ARM_semihosted_console_io.s, instead of an address.

extern void sys_exit(void);

void _ExitProcess(void) {
    sys_exit();
}
