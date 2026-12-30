#include <string>
#include <string_view>
#include <memory_resource>
#include <iostream>
int main() {
    std::pmr::monotonic_buffer_resource pool(4096);
    std::pmr::u16string s(u"pmr-u16string-with-a-long-payload", &pool);
    s += u"!";
    std::u16string_view sv = s;
    std::cout << "sz=" << s.size() << " f=" << int(s[0]) << " r=" << (s.get_allocator().resource() == &pool)
              << " eq=" << (sv == std::u16string_view(u"pmr-u16string-with-a-long-payload!")) << "\n";
    auto pos = s.find(u"long");
    std::cout << "f=" << (pos == std::u16string::npos ? -1 : int(pos)) << "\n";
    return 0;
}
