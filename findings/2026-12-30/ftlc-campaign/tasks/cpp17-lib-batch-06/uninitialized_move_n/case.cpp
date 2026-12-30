// std::uninitialized_move_n (C++17) — 返回 pair<InputIt, ForwardIt>。
#include <memory>
#include <string>
#include <cstdio>
#include <utility>

struct Box {
    int id; std::string s;
    Box(int i, std::string v) : id(i), s(std::move(v)) {}
    Box(const Box&) = delete;
    Box(Box&& o) noexcept : id(o.id), s(std::move(o.s)) { std::printf("move %d\n", id); }
    ~Box() { std::printf("dtor %d\n", id); }
};

int main() {
    const int N = 3;
    Box src[N] = { Box(1,"a"), Box(2,"b"), Box(3,"c") };
    alignas(Box) unsigned char buf[sizeof(Box)*N];
    Box* dst = reinterpret_cast<Box*>(buf);
    auto res = std::uninitialized_move_n(src, N, dst);
    std::printf("in_rem=%d out_count=%d\n",
                (int)(res.first - src), (int)(res.second - dst));
    for (int i = 0; i < N; ++i) std::printf("%d:%s ", dst[i].id, dst[i].s.c_str());
    std::printf("\n");
    std::destroy(dst, dst + N);
    // count = 0
    auto res0 = std::uninitialized_move_n(src, 0, dst);
    std::printf("zero_in=%d zero_out=%d\n",
                (int)(res0.first - src), (int)(res0.second - dst));
    return 0;
}
