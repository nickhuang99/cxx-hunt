// std::io_errc scoped enum + is_error_code_enum + make_error_code/condition (C++11)
#include <ios>
#include <system_error>
#include <type_traits>
#include <cstdio>
int main() {
    std::io_errc e = std::io_errc::stream;
    static_assert(!std::is_convertible<std::io_errc, int>::value, "scoped enum");
    static_assert(std::is_error_code_enum<std::io_errc>::value, "is_error_code_enum");
    int v = static_cast<int>(e);
    std::error_code ec = std::io_errc::stream;          // implicit via is_error_code_enum
    std::error_code m = std::make_error_code(std::io_errc::stream);
    std::error_code ec2 = std::make_error_code(std::io_errc::stream);
    std::printf("v=%d ec_val=%d m_val=%d eq=%d cat=%s\n", v, ec.value(), m.value(),
                (int)(ec == ec2), ec.category().name());
    std::printf("cat_is_iostream=%d cond_name=%s\n",
                (int)(ec.category() == std::iostream_category()),
                std::make_error_condition(std::io_errc::stream).category().name());
    return 0;
}
