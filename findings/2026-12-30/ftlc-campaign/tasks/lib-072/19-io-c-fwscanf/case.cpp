#include <cwchar>
#include <cstdio>
int main() {
    int a = 0;
    double d = 0;
    int r = std::swscanf(L"7 2.5", L"%d %lf", &a, &d);
    std::printf("r=%d a=%d d=%.1f\n", r, a, d);
    return 0;
}
