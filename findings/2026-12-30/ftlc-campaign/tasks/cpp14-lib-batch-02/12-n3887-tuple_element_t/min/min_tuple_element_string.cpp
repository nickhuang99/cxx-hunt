#include <tuple>
#include <string>
#include <cstdio>
// std::tuple_element is only specialized for tuple-like types (tuple/pair/array/...).
// The primary template has no member `type`: tuple_element_t<0, std::string> is ill-formed.
int main() {
    using S = std::tuple_element_t<0, std::string>;
    std::printf("%zu\n", sizeof(S));
    return 0;
}
