#include <string>
#include <cstdio>
int main() {
    int a = std::stoi("42");
    std::string s = std::to_string(7);
    std::wstring w = std::to_wstring(8);
    std::printf("a=%d s=%s w=%d\n", a, s.c_str(), (int)w.size());
    return 0;
}
