// 17-join-with-iter-move: iter_move(join_with_view::iterator) (ADL-found, P2441R2)
#include <ranges>
#include <vector>
#include <string>
#include <cstdio>
int main() {
    std::vector<std::string> v{"abc", "de"};
    auto jw = v | std::views::join_with('-');
    auto it = jw.begin();
    // iter_move on a char& element yields char&& (prvalue char)
    auto&& r = std::ranges::iter_move(it);
    static_assert(std::same_as<decltype(r), char&&> || std::is_convertible_v<decltype(r), char>);
    std::printf("mv0=%c", (char)r);
    std::printf(" mv_type_trivial=%d", (int)std::is_trivially_copyable_v<std::remove_cvref_t<decltype(r)>>);
    it++;
    auto&& r1 = std::ranges::iter_move(it);   // moved from the PATTERN ("-")
    std::printf(" mv1=%c", (char)r1);
    // move-iterator view over the same range (iter_move invoked through ranges::move_iterator? no: transform)
    std::string out;
    for (auto&& c : jw) out.push_back(c);
    std::printf(" str=%s n=%zu\n", out.c_str(), out.size());
    return 0;
}
