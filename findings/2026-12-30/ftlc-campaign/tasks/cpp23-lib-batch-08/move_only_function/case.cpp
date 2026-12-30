#include <functional>
#include <memory>
#include <cstdio>
#include <vector>
#include <type_traits>
int main(){
    auto up = std::make_unique<int>(5);
    std::move_only_function<int(int)> f = [p = std::move(up)](int x){ return *p + x; };
    static_assert(!std::is_copy_constructible_v<decltype(f)>);
    static_assert(std::is_move_constructible_v<decltype(f)>);
    std::move_only_function<int(int)> g = std::move(f);
    int r = g(3);
    std::vector<std::move_only_function<int()>> v;
    v.emplace_back([](){ return 7; });
    std::move_only_function<int(int)> h = [](int){return 1;};
    h = nullptr;
    std::printf("%d %d %d\n", r, v[0](), (int)!h);
}
