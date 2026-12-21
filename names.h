#ifndef NAMES_H
#define NAMES_H

/* FNV-1a, one byte at a time so the scanner can hash a name as it reads it. */
#define NAME_HASH_START 2166136261U
#define NAME_HASH_STEP(hash, c) (((hash) ^ (unsigned char)(c)) * 16777619U)

int hashed_name_number(const char *text, int len, unsigned hash);
int name_number(const char *text, int len);

#endif
