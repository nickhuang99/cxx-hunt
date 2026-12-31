#include <chrono>
#include <cstdio>
int main() {
    using namespace std::chrono;
    printf("%d%d%d%d\n", (int)treat_as_floating_point<double>::value, (int)treat_as_floating_point<float>::value,
           (int)treat_as_floating_point<int>::value, (int)treat_as_floating_point<long long>::value);
    return 0;
}
