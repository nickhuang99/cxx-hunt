#include <type_traits>
#include <cstdio>
int f(double);
struct F { int operator()(int); };
int main() {
    std::printf("f=%d F=%d\n",
        (int)std::is_same<std::result_of<decltype(f)&(int)>::type, int>::value,
        (int)std::is_same<std::result_of<F&(double)>::type, int>::value);
    return 0;
}
