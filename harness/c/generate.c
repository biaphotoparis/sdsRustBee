#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint64_t state = 1;
static uint32_t draw(void) {
    state ^= state << 13;
    state ^= state >> 7;
    state ^= state << 17;
    return state >> 32;
}

int main(int argc, char **argv) {
    char seed[128];
    if (argc < 3 || !fgets(seed, sizeof seed, stdin)) return 1;
    for (char *p = seed; *p; ++p) state = state * 131 + *p;
    state |= 1;
    FILE *f = fopen(argc > 3 ? argv[3] : "/cases/cases", "wb");
    if (!f) return 2;
    const char *u = argv[1];
    const uint32_t sizes[] = {0,1,2,31,32,255,256,512};
    for (int i = 0; i < atoi(argv[2]); ++i) {
        uint8_t bytes[1024];
        uint32_t n = i < 8 ? sizes[i] : 8 + draw()%505;
        uint32_t m = 0;
        for (size_t j=0; j<sizeof bytes; ++j)
            bytes[j] = i < 8 ? (uint8_t)j : draw();
        if (!strcmp(u,"sdsrange")) {
            int32_t pair[2] = {(int)(draw()%1201)-600, (int)(draw()%1201)-600};
            if (i%4 == 0) pair[0] = 0, pair[1] = -1;
            if (i%4 == 1) pair[0] = -2, pair[1] = -1;
            if (i%4 == 2) pair[0] = draw()%(n+1), pair[1] = draw()%(n+1);
            memcpy(bytes+n,pair,8);
            m = 8;
        } else if (!strcmp(u,"sdsgrowzero")) {
            uint32_t target = i < 8 ? sizes[7-i] : draw()%1025;
            memcpy(bytes+n,&target,4);
            m = 4;
        } else if (!strcmp(u,"sdsfromlonglong")) {
            const int64_t limits[] = {INT64_MIN, INT64_MAX, 0, 1, -1, 10, -10, 10000000000LL};
            n = 0;
            m = 8;
            if (i < 8) memcpy(bytes,&limits[i],8);
        } else if (!strcmp(u,"sdsupdatelen")) {
            if (n && i%3 == 0) bytes[draw()%n] = 0;
            if (n && i%3 == 1) bytes[n-1] = 0;
        } else if (!strcmp(u,"sdsmapchars")) {
            m = i < 8 ? 2*(unsigned)i : 2*(draw()%257);
            if (n && m >= 4) {
                bytes[n] = bytes[0];
                if (i%2) bytes[n+1] = bytes[0];
            }
        } else if (!strcmp(u,"sdscmp")) {
            m = draw()%513;
            if (i%4 == 0) m = n;
            if (i%4 == 1 && n) m = n-1;
            if (i%4 != 3) memcpy(bytes+n,bytes,n<m?n:m);
            if (i%4 == 2 && n && m) bytes[n+(n<m?n:m)-1] ^= 0xff;
        } else if (!strcmp(u,"sdscat") || !strcmp(u,"sdscpy") ||
                   !strcmp(u,"sdstrim") || !strcmp(u,"sdscatrepr")) {
            m = i < 8 ? sizes[7-i] : draw()%513;
            if (m && i%3 == 0) bytes[n+m/2] = 0;
            if (!strcmp(u,"sdstrim") && n && m) {
                bytes[n] = 'a';
                bytes[0] = 'a';
                if (i%2) bytes[n-1] = 'a';
                if (i == 3) memset(bytes,'a',n);
            }
        } else if (!strcmp(u,"sdscatlen") || !strcmp(u,"sdscpylen")) {
            m = i < 8 ? sizes[7-i] : draw()%513;
        }
        uint32_t len = 4+n+m;
        if (!fwrite(&len,4,1,f) || !fwrite(&n,4,1,f) ||
            fwrite(bytes,1,n+m,f) != n+m) return 3;
    }
    return fclose(f) != 0;
}
