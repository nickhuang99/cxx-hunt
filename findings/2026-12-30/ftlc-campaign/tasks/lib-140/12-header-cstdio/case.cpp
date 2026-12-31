#include <cstdio>
#include <cstring>
int main() {
    char b[32];
    std::snprintf(b, sizeof b, "%d-%s", 3, "x");
    std::printf("%s len=%d\n", b, (int)std::strlen(b));
    return 0;
}
