// std::destroy_n (C++17) — 返回 first + n。
#include <memory>
#include <cstdio>

struct T { int id; T(int i):id(i){} ~T(){ std::printf("~%d\n", id); } };

int main() {
    alignas(T) unsigned char buf[sizeof(T)*3];
    T* t = reinterpret_cast<T*>(buf);
    for (int i = 0; i < 3; ++i) new (t + i) T(i + 1);
    T* ret = std::destroy_n(t, 3);
    std::printf("ret_off=%d\n", (int)(ret - t));
    T* r0 = std::destroy_n(t, 0);
    std::printf("zero_off=%d\n", (int)(r0 - t));
    return 0;
}
