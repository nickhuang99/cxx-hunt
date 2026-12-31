#include <stdio.h>
static const char s[] = "\x80\x41";
__attribute__((noinline)) static const char *rt(void) { return __builtin_strchr(s, 128); }
static const char *const k = __builtin_strchr(s, 128);   /* constant-folded */
int main(void) {
    printf("constant: %s, run time: %s\n", k ? "s" : "NULL", rt() ? "s" : "NULL");   /* constant: NULL, run time: s */
}
