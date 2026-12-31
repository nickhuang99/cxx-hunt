#include <memory>
int main() {
    std::unique_ptr<int> a(new int(1));
    std::unique_ptr<long> c(new long(3));
    bool eq = (a == c);          // ill-formed: int* == long*
    bool lt = (a < c);           // ill-formed
    auto sp = (a <=> c);         // ill-formed
    return (int)eq + (int)lt + (int)(sp == 0);
}
