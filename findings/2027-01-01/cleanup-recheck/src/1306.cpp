#include <tuple>
#include <string>
#include <cstdio>
int main() {
    using S = std::tuple_element_t<0, std::string>;
    std::printf("%zu\n", sizeof(S));
    return 0;
}
