#include <any>
#include <string>
#include <cstdio>
int main() {
    std::any a = 7;
    std::printf("int=%d has=%d\n", std::any_cast<int>(a), (int)a.has_value());
    a = std::string("s");
    std::printf("str=%s type_ok=%d\n", std::any_cast<std::string&>(a).c_str(), (int)(a.type() == typeid(std::string)));
    return 0;
}
