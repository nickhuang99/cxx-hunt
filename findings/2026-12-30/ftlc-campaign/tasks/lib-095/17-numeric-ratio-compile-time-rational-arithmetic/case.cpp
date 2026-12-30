#include <ratio>
#include <cstdio>
int main() {
    typedef std::ratio<6, 8> R;
    std::printf("num=%ld den=%ld eq=%d\n", (long)R::num, (long)R::den, (int)std::ratio_equal<R, std::ratio<3,4>>::value);
    return 0;
}
