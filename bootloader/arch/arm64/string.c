/* string.c - String functions for bootloader */
#include <stddef.h>
#include "memory.h"

/* Simple strcmp implementation */
int strcmp(const char *s1, const char *s2) {
    while (*s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    return *(const unsigned char *)s1 - *(const unsigned char *)s2;
}

/* strlen implementation */
size_t strlen(const char *s) {
    size_t len = 0;
    while (*s++) len++;
    return len;
}

/* memcpy implementation */
void *memcpy(void *dest, const void *src, size_t n) {
    char *d = dest;
    const char *s = src;
    while (n--) *d++ = *s++;
    return dest;
}

/* memset implementation */
void *memset(void *s, int c, size_t n) {
    unsigned char *p = s;
    while (n--) *p++ = (unsigned char)c;
    return s;
}
