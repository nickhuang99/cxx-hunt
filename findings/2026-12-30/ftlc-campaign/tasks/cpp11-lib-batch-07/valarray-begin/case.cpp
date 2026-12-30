// std::begin(std::valarray) (C++11 [valarray.begin]), cppreference numeric/valarray/begin2
#include <valarray>
#include <cstdio>
#include <iterator>
int main() {
    std::valarray<int> a; a.resize(4); a[0] = 10; a[1] = 20; a[2] = 30; a[3] = 40;
    int* b = std::begin(a);
    std::printf("first=%d\n", *b);
    std::printf("distance=%d\n", (int)std::distance(std::begin(a), std::end(a)));
    // mutable iterator: write through begin
    *std::begin(a) = 99;
    std::printf("mutated=%d\n", a[0]);
    // const overload
    const std::valarray<int>& ca = a;
    std::printf("const-first=%d\n", *std::begin(ca));
    // contiguous random-access: b[2], b + 3
    std::printf("random-access=%d %d\n", b[2], *(b + 3));
    // range-for via ADL begin/end
    int sum = 0; for (int x : a) sum += x;
    std::printf("range-for-sum=%d\n", sum);
    // boundary: empty valarray -> begin == end
    std::valarray<int> empty;
    std::printf("empty=%d\n", std::begin(empty) == std::end(empty));
    // single element
    std::valarray<int> one(1, 7);
    std::printf("one=%d %d\n", *std::begin(one), (int)(std::end(one) - std::begin(one)));
    return 0;
}
