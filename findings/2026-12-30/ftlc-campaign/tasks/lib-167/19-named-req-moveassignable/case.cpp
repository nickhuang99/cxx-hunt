#include <type_traits>
#include <cstdio>
struct M { M& operator=(M&&) { return *this; } };
struct NM { const int c; NM& operator=(NM&&) { return *this; } };
int main() {
    std::printf("M=%d NM=%d int=%d\n", (int)std::is_move_assignable<M>::value,
                (int)std::is_move_assignable<NM>::value, (int)std::is_move_assignable<int>::value);
    return 0;
}
