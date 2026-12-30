// P2251R1: span & basic_string_view are TriviallyCopyable
#include <span>
#include <string_view>
#include <cstring>
#include <cstdio>
#include <type_traits>

int main() {
    static_assert(std::is_trivially_copyable_v<std::span<int>>);
    static_assert(std::is_trivially_copyable_v<std::span<const int, 3>>);
    static_assert(std::is_trivially_copyable_v<std::string_view>);
    static_assert(std::is_trivially_destructible_v<std::span<int>>);
    int arr[3] = {1, 2, 3};
    std::span<int> s(arr);
    std::span<int> s2;
    std::memcpy(&s2, &s, sizeof s);
    std::string_view sv = "abc";
    std::string_view sv2;
    std::memcpy(&sv2, &sv, sizeof sv);
    std::printf("span=%d %zu sv=%c %zu\n", (int)(s2.data() == arr), s2.size(), sv2[1], sv2.size());
    return 0;
}
