// 17-pmr_new_object — polymorphic_allocator::new_object  (P0339R6 / [mem.poly.allocator.mem])
// -std=c++20 -O0 three-way: ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7
#include <memory_resource>
#include <cstdio>
#include <string>
int main() {
    alignas(std::string) unsigned char buf[1024];
    std::pmr::monotonic_buffer_resource mr(buf, sizeof buf);
    std::pmr::polymorphic_allocator<std::string> a(&mr);
    std::string* s = a.new_object<std::string>("hello");
    int* ip = a.new_object<int>(42);
    std::pmr::polymorphic_allocator<int> ai(&mr);
    int* ip2 = ai.new_object<int>(7);
    std::printf("s=%s ip=%d ip2=%d\n", s->c_str(), *ip, *ip2);
    ai.delete_object(ip);
    ai.delete_object(ip2);
    a.delete_object(s);
    std::printf("ok\n");
}
