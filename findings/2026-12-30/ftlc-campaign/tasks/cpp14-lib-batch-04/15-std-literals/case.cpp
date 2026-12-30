// 15 std::literals (C++14): inline namespace std::literals with chrono_literals/string_literals
#include <cstdio>
#include <chrono>
#include <string>
#include <complex>

int main() {
    using namespace std::literals;                        // brings all UDL namespaces
    using namespace std::literals::chrono_literals;
    using namespace std::literals::string_literals;
    using namespace std::literals::complex_literals;
    auto h = 2h;
    auto ms = 1500ms;
    auto s = 1s + 500ms;
    std::string str = "hi"s + "!"s;                       // operator""s for char
    std::wstring ws = L"w"s;
    const char* raw = "plain";
    auto cl = 2.0i;                                       // complex literal (C++14)
    auto cf = 3.0if;
    std::printf("h=%lld ms=%lld s=%lld str=%s n=%zu w=%zu cl=%.1f cf=(%.1f,%.1f)\n",
                (long long)h.count(), (long long)ms.count(), (long long)s.count(),
                str.c_str(), str.size(), ws.size(), cl.imag(), cf.real(), cf.imag());
    (void)raw;
    return 0;
}
