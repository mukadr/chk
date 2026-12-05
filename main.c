#include <stdio.h>
#include <stdlib.h>
#include "parser.h"

/* Read the whole file into a NUL-terminated buffer. */
static char *read_file(const char *path)
{
    FILE *fp;
    char *buf;
    long size;

    fp = fopen(path, "rb");
    if (fp == NULL) {
        perror(path);
        exit(1);
    }
    fseek(fp, 0, SEEK_END);
    size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    buf = malloc(size + 1);
    if (buf == NULL) {
        fprintf(stderr, "chk: out of memory\n");
        exit(1);
    }
    if (fread(buf, 1, size, fp) != (size_t)size) {
        perror(path);
        exit(1);
    }
    buf[size] = '\0';
    fclose(fp);
    return buf;
}

int main(int argc, char **argv)
{
    char *src;

    if (argc != 2) {
        fprintf(stderr, "usage: chk <file>\n");
        return 1;
    }

    src = read_file(argv[1]);
    parse(argv[1], src);
    free(src);

    return 0;
}
