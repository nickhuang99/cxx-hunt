#include <type_traits>
#include <cstdio>
int main() {
    typedef std::integral_constant<int, 7> K;
    std::printf("value=%d type=%d conv=%d\n", K::value, (int)std::is_same<K::value_type, int>::value, (int)K() == 7);
    return 0;
}
