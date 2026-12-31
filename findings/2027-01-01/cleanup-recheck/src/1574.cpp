#include <memory>
int main() {
    auto a = std::make_shared<int>(1);
    auto c = std::make_shared<long>(3);
    bool eq = (a == c);
    bool lt = (a < c);
    auto sp = (a <=> c);
    return (int)eq + (int)lt + (int)(sp == 0);
}
