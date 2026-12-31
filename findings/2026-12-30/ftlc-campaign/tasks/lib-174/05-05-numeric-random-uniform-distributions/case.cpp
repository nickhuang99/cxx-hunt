#include <random>
#include <cstdio>
int main() {
    std::uniform_int_distribution<int> ui(1, 6);
    std::uniform_real_distribution<double> ur(0.0, 1.0);
    std::mt19937 g(3);
    int a = ui(g); double b = ur(g);
    std::printf("ui_in=%d ur_in=%d\n", (int)(a >= 1 && a <= 6), (int)(b >= 0.0 && b <= 1.0));
    return 0;
}
