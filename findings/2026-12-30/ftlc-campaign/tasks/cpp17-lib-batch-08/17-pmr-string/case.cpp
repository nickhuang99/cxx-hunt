#include <string>
#include <memory_resource>
#include <iostream>

int main() {
    std::pmr::monotonic_buffer_resource pool(4096);
    std::pmr::string s("pmr-string-with-a-long-enough-payload", &pool);
    std::cout << "s=" << s.size() << " " << s.substr(0, 3) << " " << s.find("payload") << "\n";
    s.append(3, '!');
    std::cout << "a=" << s.size() << " r=" << (s.get_allocator().resource() == &pool) << "\n";
    std::pmr::string moved = std::move(s);
    std::cout << "m=" << moved.size() << "\n";
    return 0;
}
