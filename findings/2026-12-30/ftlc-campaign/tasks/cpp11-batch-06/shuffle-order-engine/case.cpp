// shuffle_order_engine (C++11 [rand.adapt.shuf])
#include <random>
#include <cstdio>
int main() {
    typedef std::shuffle_order_engine<std::minstd_rand0, 10> E;
    E e(99);
    std::printf("k-ok=%d minmax-ok=%d\n", E::table_size == 10, e.min() == e.base().min());
    E a(1), b(1);
    std::printf("copy-eq=%d\n", a == b);
    unsigned out = a();
    std::printf("inrange=%d\n", out >= E::min() && out <= E::max());
    // shuffle-order output must differ from the raw base stream
    std::minstd_rand0 raw(1);
    unsigned r0 = raw(), r1 = raw(), r2 = raw();
    unsigned o0 = b(), o1 = b(), o2 = b();
    std::printf("differs-from-base=%d\n", !(o0 == r0 && o1 == r1 && o2 == r2));
    a.discard(20);
    std::printf("after-discard-ok=%d\n", a != b);
    return 0;
}
