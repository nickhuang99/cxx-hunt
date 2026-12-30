// P2443R1: views::chunk_by / chunk_by_view (split a range into blocks where pred(prev, cur) is true)
#include <ranges>
#include <vector>
#include <string>
#include <cstdio>

int main() {
    std::vector<int> v{1, 2, 3, 10, 11, 20};
    auto cb = v | std::views::chunk_by([](int a, int b) { return b == a + 1; });
    std::printf("cb: ");
    for (auto&& blk : cb) {
        for (int x : blk) std::printf("%d", x);
        std::printf(",");
    }
    std::printf("| ");
    // all-equal chunks: predicate ignores values
    std::string s = "aaabcccd";
    auto cb2 = s | std::views::chunk_by(std::equal_to<>{});
    for (auto&& blk : cb2) std::printf("%s;", std::string(blk.begin(), blk.end()).c_str());
    std::printf("| ");
    // predicate always false => each element its own chunk
    std::vector<int> w{1, 2};
    size_t n = 0;
    for (auto&& blk : w | std::views::chunk_by([](int, int) { return false; })) { (void)blk; ++n; }
    std::printf("each=%zu ", n);
    // forward_range requirement on inner blocks (begin/end on block)
    auto cb3 = v | std::views::chunk_by([](int a, int b) { return b == a + 1; });
    auto b0 = *cb3.begin();
    std::printf("first=%d\n", *std::ranges::begin(b0));
    return 0;
}
