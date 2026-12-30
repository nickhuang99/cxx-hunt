#include <cstdio>
int main() {
    int a = 0, b = 0;
    char s[8] = {0};
    int r = std::sscanf("12 34 hi", "%d %d %7s", &a, &b, s);
    std::printf("r=%d a=%d b=%d s=%s\n", r, a, b, s);
    return 0;
}
