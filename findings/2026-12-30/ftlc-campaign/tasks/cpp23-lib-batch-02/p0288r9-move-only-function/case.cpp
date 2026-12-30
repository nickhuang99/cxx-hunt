// P0288R9: std::move_only_function
#include <functional>
#include <cstdio>
#include <memory>
#include <vector>
#include <utility>

int main() {
    std::move_only_function<int(int)> f = [](int x) { return x * 2; };
    std::unique_ptr<int> up = std::make_unique<int>(5);
    std::move_only_function<int()> g = [up = std::move(up)]() { return *up + 1; };
    auto h = std::move(f);
    std::vector<std::move_only_function<int(int)>> v;
    v.push_back([](int x) { return x + 10; });
    v.push_back([](int x) { return x * 3; });
    std::move_only_function<int(int)> empty;
    int r1 = h(3);
    int r2 = g();
    int r3 = v[0](5);
    int r4 = v[1](5);
    static_assert(noexcept(std::move_only_function<void()>(std::declval<std::move_only_function<void()>>())));
    static_assert(!std::is_copy_constructible_v<std::move_only_function<void()>>);
    std::printf("r=%d %d %d %d moved_from_empty=%d default_empty=%d has=%d\n",
                r1, r2, r3, r4, (int)(bool)f, (int)(bool)empty, (int)(bool)v[0]);
    return 0;
}
