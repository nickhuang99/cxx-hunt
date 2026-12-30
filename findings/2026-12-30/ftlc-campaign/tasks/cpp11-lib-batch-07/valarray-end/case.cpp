// std::end(std::valarray) (C++11 [valarray.end]), cppreference numeric/valarray/end2
#include <valarray>
#include <cstdio>
#include <iterator>
int main() {
    std::valarray<int> a; a.resize(4); for (int i = 0; i < 4; ++i) a[i] = i * 3;
    int* e = std::end(a);
    std::printf("last=%d\n", *(e - 1));
    std::printf("size=%d\n", (int)(e - std::begin(a)));
    std::printf("end-is-past-last=%d\n", e == std::begin(a) + a.size());
    // mutable via end
    *(std::end(a) - 1) = 77;
    std::printf("mutated-last=%d\n", a[3]);
    // const overload
    const std::valarray<int>& ca = a;
    std::printf("const-last=%d\n", *(std::end(ca) - 1));
    // boundary: empty -> end == begin
    std::valarray<int> empty;
    std::printf("empty=%d\n", std::end(empty) == std::begin(empty));
    // std::distance / std::iterator_traits
    std::printf("total=%d\n", (int)std::distance(std::begin(a), std::end(a)));
    // works with valarray<long> and valarray<double>
    std::valarray<double> ad(2.5, 2);
    std::printf("double-val=%d\n", *(std::end(ad) - 1) == std::begin(ad)[1] && *(std::end(ad) - 1) == 2.5);
    return 0;
}
