/*
 * OpenOrbis/FreeBSD compatibility bridge for the OpenOrbis libc++ archive.
 * The PS4 libc exposes the thread-local errno pointer as __error(), while
 * libc++ references the glibc-compatible spelling __errno_location().
 */
#include <unistd.h>

/* Exported by libkernel on the FreeBSD-based Orbis ABI. */
extern int *__error(void);

int *__errno_location(void)
{
    return __error();
}
