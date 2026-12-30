// P0482R6 char8_t (C++20)
// [why] Adds a distinct UTF-8 character type char8_t and u8"" literals of type
// const char8_t[N] (cppreference language/types.html#char8_t; FTM
// __cpp_char8_t = 201811L).
#include <cstdio>
#include <string>
#include <type_traits>

int main() {
    char8_t c = u8'A';
    const char8_t* s = u8"héllo";
    std::u8string u = u8"abc";
    std::printf("%d %d %d %d ", (int)std::is_same_v<char8_t, unsigned char>,
                                 (int)std::is_same_v<decltype(u8"x"), const char8_t(&)[2]>,
                                 (int)std::is_same_v<decltype(c), char8_t>, (int)sizeof(c));
    std::printf("%zu %zu ", sizeof(u8"héllo") , u.size());
    std::printf("%d %d\n", (int)s[0], (int)u[1]);
#ifdef __cpp_char8_t
    std::printf("%ld\n", (long)__cpp_char8_t);
#else
    std::printf("noFTM\n");
#endif
    return 0;
}
