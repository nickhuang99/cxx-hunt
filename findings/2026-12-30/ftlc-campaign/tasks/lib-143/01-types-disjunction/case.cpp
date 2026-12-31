#include <type_traits>
#include <cstdio>
int main() {
    std::printf("ft=%d tf=%d ff=%d\n",
        (int)std::disjunction<std::false_type, std::true_type>::value,
        (int)std::disjunction<std::true_type, std::false_type>::value,
        (int)std::disjunction<std::false_type, std::false_type>::value);
    return 0;
}
