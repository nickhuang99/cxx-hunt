#include <system_error>
#include <cstdio>
int main() {
    std::error_code z;
    std::error_code ec(std::errc::invalid_argument ? 22 : 0, std::generic_category());
    std::error_condition cond = ec.default_error_condition();
    printf("z=%d bool=%d val=%d cat=%d cond=%d\n", (int)(z.value() == 0), (int)(bool(ec)), ec.value(),
           (int)(ec.category() == std::generic_category()), (int)(cond == ec));
    return 0;
}
