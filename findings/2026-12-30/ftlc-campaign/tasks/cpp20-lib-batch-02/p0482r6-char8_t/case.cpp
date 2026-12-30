#include <string>
#include <string_view>
#include <type_traits>
#include <cstdint>
#include <iostream>

static_assert(std::is_same_v<char8_t, char8_t>);
static_assert(sizeof(char8_t) == 1);
static_assert(std::is_unsigned_v<char8_t>);
static_assert(!std::is_same_v<char8_t, char>);
enum class CE : char8_t { e };
static_assert(std::is_same_v<std::underlying_type_t<CE>, char8_t>);

int main() {
    char8_t c = u8'A';
    std::u8string s = u8"h\u00e9llo";
    std::u8string_view sv = s;
    std::cout << "c=" << unsigned(c) << " size=" << s.size() << " view=" << sv.size() << " bytes=";
    for (unsigned char ch : s) std::cout << std::hex << unsigned(ch) << ",";
    std::cout << std::dec;
    std::u8string appended = s;
    appended += u8"!";
    appended.append(sv.substr(0, 2));
    std::cout << " appended=" << appended.size();
    std::u16string u16 = u"ab"; std::u32string u32 = U"ab";
    std::cout << " u16=" << u16.size() << " u32=" << u32.size();
#ifdef __cpp_char8_t
    std::cout << " macro=" << __cpp_char8_t;
#else
    std::cout << " macro=none";
#endif
#ifdef __cpp_lib_char8_t
    std::cout << " lib=" << __cpp_lib_char8_t;
#else
    std::cout << " lib=none";
#endif
    std::cout << "\n";
    return 0;
}
