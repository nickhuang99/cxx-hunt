#include <type_traits>
#include <cstdio>
int main() {
    std::printf("u=%d b=%d s=%d\n",
        (int)std::is_unbounded_array_v<int[]>,
        (int)std::is_unbounded_array_v<int[3]>,
        (int)std::is_unbounded_array_v<int>);
    return 0;
}
