// Which function_name() does Clang see in each evaluation of the default argument?
#include <source_location>

void saw_empty_name() {}
void saw_function_name() {}

struct probe {
    consteval probe(std::source_location loc) {
        if (*loc.function_name() == '\0') saw_empty_name(); else saw_function_name();
    }
};
int g(probe = std::source_location::current()) { return 0; }

template <class T>
struct S {
    S(int) {}
    S(double) {}
    int m = g();
};
S<int> a(1);
S<int> b(1.0);
