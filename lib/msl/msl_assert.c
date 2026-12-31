/* What assert calls when its condition is false (msl_assert.c of CodeWarrior's C library, compiled with -ipa file).
 * Public code: pokeheartgold, lib/MSL_C/src/msl_assert.c; here with the headers of the fossil-fighters project like the other
 * files of the C library, and the text 0211D104 in its place (there it is an assembly symbol). */
#include <abort_exit_arm_eabi.h>
#include <printf.h>

void __msl_assertion_failed(const char *condition, const char *file, const char *function, int line) {
    printf("Assertion (%s) failed in \"%s\", function \"%s\", line %d\n", condition, file, function, line);
    abort();
}
