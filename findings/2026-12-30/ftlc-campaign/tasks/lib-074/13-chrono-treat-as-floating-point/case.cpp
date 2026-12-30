#include <chrono>
#include <cstdio>
int main() {
    bool a = std::chrono::treat_as_floating_point<double>::value;
    bool b = std::chrono::treat_as_floating_point<long long>::value;
    bool c = std::chrono::treat_as_floating_point<std::chrono::milliseconds::rep>::value;
    std::printf("a=%d b=%d c=%d\n", (int)a, (int)b, (int)c);
    return 0;
}
