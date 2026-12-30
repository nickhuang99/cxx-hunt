#include <spanstream>
#include <streambuf>
#include <cstdio>
int main(){
    char buf[16] = {};
    std::spanbuf sb; // basic_spanbuf<char>
    static_assert(std::is_same_v<std::spanbuf, std::basic_spanbuf<char>>);
    std::span<char> sp(buf, sizeof buf);
    sb.span(sp);                       // init underlying buffer (in|out)
    auto n = sb.sputn("hello", 5);
    std::span<char> got = sb.span();   // obtained span
    std::printf("%ld %ld %.*s\n", (long)n, (long)got.size(), (int)got.size(), got.data());
    // seekoff: read back with defined statement order
    std::spanbuf rb; char in[] = "12 34";
    rb.span(std::span<char>(in, 5));
    std::streambuf* p = &rb;
    int a = p->sgetc();
    int b = p->snextc();
    int c = p->sgetc();
    std::printf("%d %d %d\n", a, b, c);
    std::spanbuf sw1, sw2; sw1.swap(sw2);
}
