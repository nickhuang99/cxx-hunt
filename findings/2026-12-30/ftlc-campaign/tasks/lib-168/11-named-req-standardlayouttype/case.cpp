#include <type_traits>
#include <cstddef>
#include <cstdio>
struct SL { int a; char b; int c; };
struct NotSL { int a; private: int b; };
int main() {
    std::printf("sl=%d notsl=%d off_b=%d\n", (int)std::is_standard_layout<SL>::value,
                (int)std::is_standard_layout<NotSL>::value, (int)offsetof(SL, b));
    return 0;
}
