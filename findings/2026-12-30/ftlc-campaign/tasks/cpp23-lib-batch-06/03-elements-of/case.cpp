// P1206R7: std::ranges::elements_of — tag to pass a range as a sequence of elements
#include <ranges>
#include <vector>
#include <memory>
#include <cstdio>
#include <iterator>

static void append(std::vector<int>& out, int x) { out.push_back(x); }

template <class R>
static void append(std::vector<int>& out, std::ranges::elements_of<R> e) {
    std::ranges::copy(e.range, std::back_inserter(out));
}

int main() {
    std::vector<int> out;
    std::vector<int> sub{4, 5, 6};
    append(out, 1);
    append(out, std::ranges::elements_of{sub});          // CTAD -> elements_of<vector<int>&>
    append(out, 7);
    // explicit type argument form, and allocator member (default-initialised std::allocator<std::byte>)
    std::vector<int> sub2{8, 9};
    std::ranges::elements_of<std::vector<int>&> eo{sub2};
    append(out, eo);
    static_assert(std::is_same_v<decltype(eo.allocator), std::allocator<std::byte>>);
    for (int x : out) std::printf("%d", x);
    std::printf(" n=%zu\n", out.size());
    return 0;
}
