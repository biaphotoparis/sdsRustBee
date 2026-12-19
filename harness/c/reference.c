#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "sds.h"

int main(int argc, char **argv) {
    if (argc < 2) return 1;
    FILE *in = fopen(argc>2 ? argv[2] : "/cases/cases","rb");
    FILE *out = fopen(argc>3 ? argv[3] : "/answers/answers","wb");
    if (!in || !out) return 2;
    const char *u = argv[1];
    for (uint32_t i=0;; ++i) {
        uint32_t len,n;
        unsigned char buf[1025];
        size_t got = fread(&len,1,4,in);
        if (!got && feof(in)) break;
        if (got!=4 || len<4 || len>1028 || !fread(&n,4,1,in) ||
            n>len-4 || fread(buf,1,len-4,in)!=len-4) return 3;
        uint32_t m = len-4-n;
        unsigned char *arg = buf+n;
        buf[n+m] = 0; /* C string operations need a terminator beyond the payload. */
        sds s = sdsnewlen(buf,n);
        if (!s) return 4;
        if (!strcmp(u,"sdstolower")) sdstolower(s);
        else if (!strcmp(u,"sdstoupper")) sdstoupper(s);
        else if (!strcmp(u,"sdscatlen")) s = sdscatlen(s,arg,m);
        else if (!strcmp(u,"sdscpylen")) s = sdscpylen(s,(char*)arg,m);
        else if (!strcmp(u,"sdscat")) s = sdscat(s,(char*)arg);
        else if (!strcmp(u,"sdscpy")) s = sdscpy(s,(char*)arg);
        else if (!strcmp(u,"sdstrim")) s = sdstrim(s,(char*)arg);
        else if (!strcmp(u,"sdsupdatelen")) sdsupdatelen(s);
        else if (!strcmp(u,"sdscatrepr")) s = sdscatrepr(s,(char*)arg,m);
        else if (!strcmp(u,"sdsmapchars") && m%2 == 0)
            s = sdsmapchars(s,(char*)arg,(char*)arg+m/2,m/2);
        else if (!strcmp(u,"sdsfromlonglong") && m==8) {
            int64_t value;
            memcpy(&value,arg,8);
            sdsfree(s);
            s = sdsfromlonglong(value);
        } else if (!strcmp(u,"sdscmp")) {
            sds other = sdsnewlen(arg,m);
            if (!other) return 4;
            int32_t result = sdscmp(s,other);
            sdsfree(other);
            sdsfree(s);
            s = sdsnewlen(&result,sizeof result);
        }
        else if (!strcmp(u,"sdsgrowzero") && m==4) {
            uint32_t size;
            memcpy(&size,arg,4);
            if (size>1024) return 5;
            s = sdsgrowzero(s,size);
        } else if (!strcmp(u,"sdsrange") && m==8) {
            int32_t pair[2];
            memcpy(pair,arg,8);
            sdsrange(s,pair[0],pair[1]);
        } else return 6;
        if (!s) return 7;
        n = sdslen(s);
        if (!fwrite(&i,4,1,out) || fputc(0,out)==EOF ||
            !fwrite(&n,4,1,out) || fwrite(s,1,n,out)!=n) return 8;
        sdsfree(s);
    }
    return fclose(out)!=0;
}
