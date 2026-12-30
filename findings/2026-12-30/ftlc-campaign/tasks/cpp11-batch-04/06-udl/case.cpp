// 06-udl — positive penetrating case (N2765, -std=c++11 [lex.ext])
// Exercises: user-defined literals with underscore suffix: floating (long double),
// integer (unsigned long long), template<char...> numeric UDL, string UDL
// (const char*, size_t), declared in a namespace and brought in by using.
#include <cstdio>
#include <cstddef>
#include <string>

namespace units {
    long double operator"" _km(long double x) { return x * 1000.0L; }
    unsigned long long operator"" _k(unsigned long long x) { return x * 1024ULL; }
    template <char... Cs> unsigned long long operator"" _dec() {
        const char s[] = {Cs..., '\0'};
        unsigned long long r = 0;
        for (int i = 0; s[i]; ++i) r = r * 10 + (unsigned long long)(s[i] - '0');
        return r;
    }
    const char* operator"" _raw(const char* s, std::size_t n) { return s + (n ? 0 : 0); }
}
std::string operator"" _str(const char* s, std::size_t n) { return std::string(s, n); }

int main() {
    using units::operator"" _km; using units::operator"" _k;
    using units::operator"" _dec; using units::operator"" _raw;
    long double d = 2.5_km;
    unsigned long long b = 2_k;
    std::string s = "abc"_str;
    unsigned long long v = 42_dec;
    const char* r = "hi"_raw;
    std::printf("d %.1Lf bytes %llu s %s v %llu r %s\n", d, b, s.c_str(), v, r);
    return 0;
}
