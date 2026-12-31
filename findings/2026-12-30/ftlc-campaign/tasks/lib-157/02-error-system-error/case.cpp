#include <system_error>
#include <cstdio>
#include <string>
int main() {
    std::system_error e(std::make_error_code(std::errc::invalid_argument));
    std::system_error e2(std::make_error_code(std::errc::out_of_range), "ctx");
    printf("code=%d val=%d hasctx=%d what=%d\n", (int)(e.code() == std::make_error_code(std::errc::invalid_argument)),
           e.code().value(), (int)(std::string(e2.what()).find("ctx") != std::string::npos), (int)(std::string(e.what()).size() > 0));
    return 0;
}
