#include <string_view>
#include <iostream>
#include <type_traits>
constexpr std::string_view c1("hello", 5);
constexpr std::string_view c2("hello");
constexpr std::string_view c3;
static_assert(c1.size() == 5 && c1[1] == 'e', "counted ptr ctor");
static_assert(c2.size() == 5 && c2.data() != nullptr, "ptr ctor");
static_assert(c3.size() == 0 && c3.data() == nullptr && c3.empty(), "default ctor");
int main() {
    std::string_view def;
    std::cout << "def=" << (def.data() == nullptr) << (def.size() == 0) << "\n";
    const char buf[] = {'a', '\0', 'b', 'c'};
    std::string_view sv(buf, 4);
    std::cout << "b1=" << sv.size() << sv[0] << sv[1] << sv[2] << sv[3] << "\n";
    std::string_view copy(sv);
    std::cout << "cpy=" << (copy.data() == sv.data()) << (copy == sv) << "\n";
    std::cout << "dtor=" << std::is_trivially_copyable<std::string_view>::value
              << " sz=" << (sizeof(std::string_view) == 2 * sizeof(void*)) << "\n";
    const char* np = nullptr;
    std::string_view nul(np, 0);           // count==0 with null pointer is valid
    std::cout << "nul=" << nul.size() << nul.empty() << (nul.data() == nullptr) << "\n";
    return 0;
}
