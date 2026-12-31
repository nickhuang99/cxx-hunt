#include <string>
#include <cstdio>
int main() {
    const char* s = "abcabc";
    std::size_t n = std::char_traits<char>::length(s);
    int cmp = std::char_traits<char>::compare(s, "abc", 3);
    const char* p = std::char_traits<char>::find(s, n, 'b');
    std::printf("len=%zu cmp=%d find_idx=%d\n", n, cmp, (int)(p - s));
    return 0;
}
