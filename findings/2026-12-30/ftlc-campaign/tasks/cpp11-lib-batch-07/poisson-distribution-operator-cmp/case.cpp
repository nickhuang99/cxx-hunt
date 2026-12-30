// operator==, operator!= (poisson_distribution) (C++11 [rand.dist.pois.poisson]), cppreference numeric/random/poisson distribution/operator cmp
#include <random>
#include <cstdio>
int main() {
    std::poisson_distribution<int> a(4.0), b(4.0), c(4.5);
    std::printf("eq=%d\n", a == b);
    std::printf("ne=%d\n", a != c);
    std::printf("not-eq-same=%d\n", a != b);
    std::printf("eq-diff=%d\n", a == c);
    // param reset makes objects equal
    c.param(std::poisson_distribution<int>::param_type(4.0));
    std::printf("after-param-eq=%d %d\n", a == c, a.mean() == c.mean());
    // param_type itself compares
    std::poisson_distribution<int>::param_type p1(4.0), p2(4.0), p3(2.0);
    std::printf("param-type=%d %d %d\n", p1 == p2, p1 != p3, p1 == p3);
    // mean() accessor and copy equality
    std::poisson_distribution<int> copy(a);
    std::printf("copy-eq=%d mean-ok=%d\n", copy == a, a.mean() == 4.0);
    // not-reflexive-negative: equality is symmetric
    std::printf("sym=%d\n", (a == b) == (b == a) && (a != c) == (c != a));
    return 0;
}
