// P2255R2: reference_constructs_from_temporary / reference_converts_from_temporary
#include <type_traits>
#include <cstdio>

int main() {
    std::printf("A=%d B=%d C=%d D=%d E=%d F=%d\n",
        (int)std::reference_constructs_from_temporary_v<const int&, int>,
        (int)std::reference_converts_from_temporary_v<const int&, int>,
        (int)std::reference_converts_from_temporary_v<const long&, int>,
        (int)std::reference_constructs_from_temporary_v<const int&, int&>,
        (int)std::reference_converts_from_temporary_v<const int&, int&>,
        (int)std::reference_converts_from_temporary_v<const long&, long>);
    static_assert(std::reference_constructs_from_temporary_v<const int&, int>);
    static_assert(!std::reference_constructs_from_temporary_v<const int&, int&>);
    static_assert(std::reference_constructs_from_temporary_v<const long&, int>);
    static_assert(std::reference_converts_from_temporary_v<const long&, int>);
    static_assert(!std::reference_converts_from_temporary_v<const int&, int&>);
    return 0;
}
