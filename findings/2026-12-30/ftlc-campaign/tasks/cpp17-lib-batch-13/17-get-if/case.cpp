// std::get_if (C++17): pointer-based, returns nullptr on mismatch or null variant pointer, no throw
#include <variant>
#include <cstdio>
#include <string>
int main() {
    std::variant<int, std::string> v = 5;
    int* p = std::get_if<int>(&v);
    printf("p=%d str_null=%d\n", p ? *p : -1, (int)(std::get_if<std::string>(&v) == nullptr));
    *p = 9;
    printf("after=%d\n", std::get<int>(v));
    v = std::string("s");
    std::string* sp = std::get_if<1>(&v);
    printf("s=%s idx0_null=%d\n", sp ? sp->c_str() : "-", (int)(std::get_if<0>(&v) == nullptr));
    printf("null_variant=%d\n", (int)(std::get_if<int>(static_cast<std::variant<int, std::string>*>(nullptr)) == nullptr));
    const std::variant<int, std::string> cv = 3;
    const int* cp = std::get_if<int>(&cv);
    printf("const=%d %d\n", cp ? *cp : -1, (int)std::is_const_v<std::remove_pointer_t<decltype(cp)>>);
    return 0;
}
