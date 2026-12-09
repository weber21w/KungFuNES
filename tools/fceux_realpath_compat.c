/* FCEUX 2.5.0 passes a 2048-byte buffer to glibc's fortified realpath,
 * which requires PATH_MAX even for short paths. Resolve into allocated
 * storage first, then enforce the caller's actual buffer size. */
#define _XOPEN_SOURCE 700
#include <errno.h>
#include <stdlib.h>
#include <string.h>

char *__realpath_chk(const char *path, char *output, size_t capacity)
{
    char *resolved = realpath(path, NULL);
    if (!output || !resolved)
        return resolved;

    size_t length = strlen(resolved) + 1;
    if (length > capacity) {
        free(resolved);
        errno = ENAMETOOLONG;
        return NULL;
    }
    memcpy(output, resolved, length);
    free(resolved);
    return output;
}
