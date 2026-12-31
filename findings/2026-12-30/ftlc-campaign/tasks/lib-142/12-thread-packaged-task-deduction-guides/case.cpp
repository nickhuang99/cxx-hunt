#include <future>
#include <cstdio>
int main() {
    std::packaged_task pt([](int x){ return x + 1; });   // deduces packaged_task<int(int)>
    auto f = pt.get_future();
    pt(41);
    std::printf("v=%d valid=%d\n", f.get(), (int)std::is_same<decltype(pt), std::packaged_task<int(int)>>::value);
    return 0;
}
