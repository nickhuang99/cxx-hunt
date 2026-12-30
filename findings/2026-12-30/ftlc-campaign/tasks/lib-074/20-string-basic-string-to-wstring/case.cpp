#include <string>
#include <cwchar>
#include <cstdio>
int main() {
    std::wstring a = std::to_wstring(42);
    std::wstring b = std::to_wstring(-1.5);
    std::wprintf(L"a=%ls b=%ls\n", a.c_str(), b.c_str());
    return 0;
}
