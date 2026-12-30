#include <string>
#include <iostream>
#include <cstring>
int main() {
    std::string s = "c-str";
    std::cout << "t=" << (s.c_str()[s.size()] == '\0') << " eq=" << (std::strcmp(s.c_str(), "c-str") == 0)
              << " d=" << (s.c_str() == s.data()) << "\n";
    s += "-more";
    std::cout << "m=" << s.c_str() << " " << std::strlen(s.c_str()) << "\n";
    std::string emb("a\0b", 3);
    std::cout << "e=" << emb.size() << std::strlen(emb.c_str()) << (emb.c_str()[3] == '\0') << "\n";
    std::string empty;
    std::cout << "z=" << (empty.c_str() != nullptr) << (empty.c_str()[0] == '\0') << "\n";
    const std::string cs = "const";
    const char* p = cs.c_str();
    std::cout << "c=" << p[0] << std::strlen(p) << "\n";
    s.clear();
    std::cout << "clear=" << (s.c_str()[0] == '\0') << "\n";
    return 0;
}
