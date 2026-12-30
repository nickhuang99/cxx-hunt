#include <string>
#include <string_view>
#include <memory_resource>
#include <iostream>
int main() {
    std::pmr::monotonic_buffer_resource pool(4096);
    std::pmr::u32string s(U"pmr-u32string-with-a-long-payload", &pool);
    s += U"!";
    std::u32string_view sv = s;
    std::cout << "sz=" << s.size() << " f=" << int(s[0]) << " r=" << (s.get_allocator().resource() == &pool)
              << " eq=" << (sv == std::u32string_view(U"pmr-u32string-with-a-long-payload!")) << "\n";
    auto pos = s.find(U"long");
    std::cout << "f=" << (pos == std::u32string::npos ? -1 : int(pos)) << "\n";
    return 0;
}
