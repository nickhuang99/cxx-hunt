#include <cstring>
#include <cstdio>
int main() {
    char b[8] = {0};
    std::strcpy(b, "abc");
    printf("%d %d %u\n", (int)std::strlen(b) == 3, (int)(std::strcmp(b, "abc") == 0), (unsigned)std::strlen(b));
    return 0;
}
