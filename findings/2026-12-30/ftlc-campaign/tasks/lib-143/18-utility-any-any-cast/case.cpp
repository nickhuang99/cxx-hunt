#include <any>
#include <cstdio>
int main() {
    std::any a = 5;
    int* p = std::any_cast<int>(&a);
    std::printf("v=%d null=%d\n", *p, (int)(std::any_cast<double>(&a) == nullptr));
    try { (void)std::any_cast<double>(std::any(5)); }
    catch (const std::bad_any_cast&) { std::printf("bad_any_cast\n"); }
    return 0;
}
