#include <type_traits>
#include <cstdio>
struct MoveOnly { MoveOnly(); MoveOnly(MoveOnly&&); MoveOnly(const MoveOnly&) = delete; };
int main() {
    std::printf("moveonly=%d int=%d\n", (int)std::is_move_constructible<MoveOnly>::value,
                (int)std::is_move_constructible<int>::value);
    return 0;
}
