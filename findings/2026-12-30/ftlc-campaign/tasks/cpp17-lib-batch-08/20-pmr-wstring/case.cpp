#include <string>
#include <string_view>
#include <memory_resource>
#include <iostream>
int main() {
    std::pmr::monotonic_buffer_resource pool(4096);
    std::pmr::wstring s(L"pmr-wstring-with-a-long-payload", &pool);
    s += L"!";
    std::wstring_view sv = s;
    std::wcout << L"sz=" << s.size() << L" f=" << int(s[0]) << L" r=" << (s.get_allocator().resource() == &pool)
               << L" eq=" << (sv == std::wstring_view(L"pmr-wstring-with-a-long-payload!")) << L"\n";
    auto pos = s.find(L"long");
    std::wcout << L"f=" << (pos == std::wstring::npos ? -1 : int(pos)) << L"\n";
    return 0;
}
