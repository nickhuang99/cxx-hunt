// std::bad_any_cast (C++17): thrown by std::any_cast<T>(any&) value form on type mismatch; derives from std::bad_cast
#include <any>
#include <cstdio>
#include <typeinfo>
#include <string>
int main() {
    std::any a = 3.5;
    int caught = 0, by_base = 0;
    try { (void)std::any_cast<int>(a); } catch (const std::bad_any_cast& e) { caught = 1; printf("what=%s\n", e.what()); }
    try { (void)std::any_cast<std::string>(a); } catch (const std::bad_cast&) { by_base = 1; }
    printf("caught=%d by_base=%d ptr_null=%d\n", caught, by_base,
           (int)(std::any_cast<int>(&a) == nullptr));
    std::any_cast<double&>(a) = 4.5;
    printf("now=%.1f\n", std::any_cast<double&>(a));
    return 0;
}
