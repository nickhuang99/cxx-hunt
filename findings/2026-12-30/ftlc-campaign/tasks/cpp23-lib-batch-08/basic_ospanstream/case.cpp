#include <spanstream>
#include <type_traits>
#include <cstdio>
#include <cstring>
int main(){
    static_assert(std::is_same_v<std::ospanstream, std::basic_ospanstream<char>>);
    char buf[8] = {};
    std::ospanstream os(std::span<char>(buf, sizeof buf));
    os << "12345" << ' ' << 67;
    std::span<char> s = os.span();
    std::printf("[%.*s] n=%ld fail=%d eof=%d\n", (int)s.size(), s.data(), (long)s.size(), (int)os.fail(), (int)os.eof());
    os << "overflow-more";   // exceeds fixed buffer -> truncation/fail state
    std::printf("after-overflow fail=%d n=%ld\n", (int)os.fail(), (long)os.span().size());
}
