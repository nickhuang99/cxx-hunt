#include <cstdio>
template <class... T> int count(T...) { return (int)sizeof...(T); }
template <class... T> int sum(T... v) { return (... + v); }
int main() {
    std::printf("n0=%d n3=%d sum=%d\n", count(), count(1, 2, 3), sum(1, 2, 3, 4));
    return 0;
}
