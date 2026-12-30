// 18-join-with-iter-swap: iter_swap(join_with_view::iterator, join_with_view::iterator) (P2441R2)
#include <ranges>
#include <vector>
#include <string>
#include <cstdio>
int main() {
    std::vector<std::string> v{"abc", "def"};
    auto jw = v | std::views::join_with('-');
    auto a = jw.begin();
    auto b = a;
    ++b; ++b; ++b; ++b;   // 'd' (after "abc", '-', 'd')
    std::printf("before:%c%c", *a, *b);
    std::ranges::iter_swap(a, b);
    std::printf(" after:%c%c", *a, *b);
    std::string s;
    for (char c : jw) s.push_back(c);
    std::printf(" all=%s", s.c_str());
    // direct unqualified ADL call as well
    std::ranges::iter_swap(jw.begin(), ++jw.begin());
    std::printf(" again=%s", ([&]{ std::string q; for (char c : jw) q.push_back(c); return q; })().c_str());
    std::printf("\n");
    return 0;
}
