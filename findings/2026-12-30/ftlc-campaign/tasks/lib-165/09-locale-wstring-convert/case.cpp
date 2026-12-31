#include <locale>
#include <codecvt>
#include <string>
#include <cstdio>
int main() {
    std::wstring_convert<std::codecvt_utf8<wchar_t> > cv;
    std::string b = cv.to_bytes(L"hi");
    std::wstring w = cv.from_bytes(b);
    std::printf("b=%s len=%zu w=%d\n", b.c_str(), b.size(), (int)w.size());
    return 0;
}
