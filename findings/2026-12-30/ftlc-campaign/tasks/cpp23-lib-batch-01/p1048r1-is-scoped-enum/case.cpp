// P1048R1 std::is_scoped_enum
#include <type_traits>
#include <cstdio>
enum Plain { A };
enum class Scoped { B };
enum struct Scoped2 { C };
int main() {
    std::printf("%d %d %d %d %d\n", std::is_scoped_enum_v<Plain>, std::is_scoped_enum_v<Scoped>,
                std::is_scoped_enum_v<Scoped2>, std::is_scoped_enum_v<int>, std::is_scoped_enum<int>::value);
    static_assert(std::is_scoped_enum_v<Scoped> && !std::is_scoped_enum_v<Plain>);
}
