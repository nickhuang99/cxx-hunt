// probe_named_form.cpp — the conversion works implicitly and via static_cast; only the NAME `operator T` is missing.
#include <string>
#include <string_view>
#include <iostream>
int main() {
    std::string s = "abc";
    std::string_view v1 = s;
    std::string_view v2 = static_cast<std::string_view>(s);
    std::wstring w = L"wide";
    std::wstring_view wv = static_cast<std::wstring_view>(w);
    std::cout << v1 << v2 << (v1.data() == s.data()) << wv.size() << (wv.data() == w.data()) << "\n";
    return 0;
}
