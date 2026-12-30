// P2273R3: constexpr std::unique_ptr (C++23)
#include <memory>
#include <cstdio>

constexpr int test_ptr() {
    auto p = std::make_unique<int>(42);
    auto q = std::move(p);
    return (p == nullptr ? 100 : 0) + *q;
}
static_assert(test_ptr() == 142);

constexpr int test_arr() {
    auto p = std::make_unique<int[]>(3);
    p[0] = 1; p[1] = 2; p[2] = 3;
    int s = p[0] + p[1] + p[2];
    p.reset();
    return s + (p == nullptr ? 1 : 0);
}
static_assert(test_arr() == 7);

int main() {
    auto p = std::make_unique<int>(7);
    std::unique_ptr<int> q;
    q.swap(p);
    std::printf("cp=%d arr=%d q=%d p_null=%d\n", test_ptr(), test_arr(), *q, (int)(p == nullptr));
    return 0;
}
