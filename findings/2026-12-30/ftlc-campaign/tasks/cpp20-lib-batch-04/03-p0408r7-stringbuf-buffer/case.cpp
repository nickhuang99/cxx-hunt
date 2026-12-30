// P0408R7 Efficient access to std::basic_stringbuf's buffer
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_stringbuf.html
// Why: allow direct (non-copying) access to the buffer via view() / span, and construction from a span.
#include <sstream>
#include <string>
#include <string_view>
#include <span>
#include <cstdio>

int main() {
    std::stringbuf sb;
    sb.sputn("hello world", 11);
    sb.pubseekoff(0, std::ios_base::beg);
    std::string_view v = sb.view();          // P0408R7: view() -> std::string_view
    printf("view=%d len=%zu\n", (int)(v == "hello world"), v.size());
    sb.sputc('!');
    // str() && : move out of buffer
    std::string moved = std::move(sb).str();
    printf("moved=%zu %d\n", moved.size(), (int)(moved == "hello world!"));
    // span-based constructor (P0408R7): basic_stringbuf(span<const CharT>, mode)
    // P0408R7: string_view-like constructor (StringViewLike convertible to basic_string_view)
    // (string_view constructor is C++26 P2495R3 in libstdc++16 — not P0408R7; only std::string ctor here)
    std::stringbuf sb2{std::string("view-data"), std::ios_base::in};
    char out[16] = {};
    sb2.sgetn(out, 9);
    printf("sv=%d\n", (int)(std::string_view(out, 9) == "view-data"));
    // boundary: view() on empty buffer
    std::stringbuf sb3;
    std::string_view e = sb3.view();
    printf("empty=%zu\n", e.size());
    // boundary: view() reflects the current buffer content after a write
    std::stringbuf sb4{std::string("abc"), std::ios_base::in | std::ios_base::out};
    sb4.sputn("de", 2);
    std::string_view v4 = sb4.view();
    printf("append=%d %zu\n", (int)(v4 == "abcde"), v4.size());
#ifdef HAS_ALLOC_MOVE
    // P0408R7 also adds basic_stringbuf(basic_stringbuf&&, const Allocator&)
    std::stringbuf sb5(std::move(sb4), sb4.get_allocator());
    printf("allocmove=%d\n", (int)(std::move(sb5).str() == "abcde"));
#endif
    return 0;
}
