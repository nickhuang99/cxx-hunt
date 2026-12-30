// P0298R3 — std::byte (C++17)
#include <cstddef>
#include <cstdio>
#include <type_traits>

int main() {
    static_assert(std::is_same<std::underlying_type<std::byte>::type, unsigned char>::value,
                  "underlying type is unsigned char");
    static_assert(!std::is_arithmetic<std::byte>::value, "byte is not arithmetic");
    static_assert(!std::is_convertible<int, std::byte>::value, "no implicit conversion from int");
    static_assert(!std::is_convertible<std::byte, int>::value, "no implicit conversion to int");
    static_assert(sizeof(std::byte) == 1, "sizeof byte == 1");
    static_assert(std::is_trivially_copyable<std::byte>::value, "trivially copyable");

    std::byte b{0x0f};
    std::byte c = (b << 4) | std::byte{0x03};
    std::printf("%d\n", std::to_integer<int>(c));      // 0xf3 = 243
    // bitwise ops and compound assignment
    c &= std::byte{0x7f};
    c ^= std::byte{0x10};
    std::printf("%d %d\n", std::to_integer<int>(c), std::to_integer<int>(c >> 1));
    // value-initialisation of an array zeroes it
    std::byte arr[4] = {std::byte{1}, std::byte{2}};
    std::printf("%d %d %d\n",
                std::to_integer<int>(arr[0]), std::to_integer<int>(arr[1]),
                std::to_integer<int>(arr[3]));
    std::byte z = std::byte{1};
    std::printf("%d %d %d\n", (int)(z == std::byte{1}), (int)(z != std::byte{0}),
                (int)(std::byte{2} > z));
    return 0;
}
