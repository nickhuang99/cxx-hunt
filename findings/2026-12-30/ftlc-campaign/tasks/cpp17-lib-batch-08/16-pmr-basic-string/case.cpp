#include <string>
#include <memory_resource>
#include <iostream>
#include <type_traits>
int main() {
    static_assert(std::is_same<std::pmr::basic_string<char>,
        std::basic_string<char, std::char_traits<char>, std::pmr::polymorphic_allocator<char>>>::value, "alias");
    std::pmr::monotonic_buffer_resource pool(4096);
    std::pmr::basic_string<char> s("pmr-basic-string-long-enough-for-heap", &pool);
    std::pmr::basic_string<char> t = s;
    t += "-ext";
    std::cout << s.size() << "|" << t << "|" << (s.get_allocator().resource() == &pool)
              << "|" << (t.get_allocator().resource() == &pool) << "\n";
    std::pmr::basic_string<char> def;
    std::cout << "def=" << def.get_allocator().resource()->is_equal(*std::pmr::get_default_resource()) << "\n";
    std::pmr::basic_string<char> ln("small", &pool);   // SSO / small buffer path
    std::cout << "ln=" << ln << ln.size() << (ln.get_allocator().resource() == &pool) << "\n";
    return 0;
}
