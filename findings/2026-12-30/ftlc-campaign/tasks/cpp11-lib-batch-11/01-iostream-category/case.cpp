// std::iostream_category() (C++11, [ios.base.err]) + ios_base::failure propagation
#include <ios>
#include <iostream>
#include <fstream>
#include <system_error>
#include <cstdio>
int main() {
    const std::error_category& c1 = std::iostream_category();
    const std::error_category& c2 = std::iostream_category();
    std::printf("name=%s same_obj=%d\n", c1.name(), (int)(&c1 == &c2));
    std::error_code ec = std::make_error_code(std::io_errc::stream);
    std::printf("ec_val=%d ec_cat_is_iostream=%d\n", ec.value(), (int)(ec.category() == std::iostream_category()));
    std::printf("neq_generic=%d\n", (int)(std::iostream_category() != std::generic_category()));
    std::ifstream f("/nonexistent-ftlc-xyz-12345");
    try {
        f.exceptions(f.failbit);
    } catch (const std::ios_base::failure& e) {
        std::printf("caught code_val=%d code_cat=%s eq_stream=%d\n",
                    e.code().value(), e.code().category().name(),
                    (int)(e.code() == std::io_errc::stream));
    }
    return 0;
}
