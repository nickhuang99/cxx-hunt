#include <cstdio>

struct Text {
    const char* s;
    Text(const char* p) : s(p) {}
    operator const char*() const { return s; }
};
Text operator+(const Text& a, char) { return a; }

struct Offset { operator int() const { return 3; } };

int main() {
    const char* p = "abcdef";
    const char* q = p + Offset();
    puts(q);
}
