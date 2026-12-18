#include <stddef.h>

/* The C standard specifies the sign of memcmp, not its magnitude.
 * Fix a conforming bytewise implementation for sdscmp so the serialized
 * integer is identical across CPUs and C libraries. */
int sds_byte_compare(const void *lhs, const void *rhs, size_t count) {
    const unsigned char *a = lhs, *b = rhs;
    for (size_t i = 0; i < count; ++i)
        if (a[i] != b[i]) return (int)a[i] - (int)b[i];
    return 0;
}
