#include <iostream>
#include <system_error>

int main()
{
    std::error_code def;                                       // (1) 0, system_category()
    std::error_code ec(2, std::generic_category());            // (2) value + category
    std::error_code from_enum(std::io_errc::stream);           // (3) ErrorCodeEnum (io_errc has is_error_code_enum)

    std::cout << "default: value=" << def.value() << ", message='" << def.message() << "'\n"
              << "2/generic: value=" << ec.value() << ", message='" << ec.message() << "'\n"
              << "from io_errc::stream: value=" << from_enum.value()
              << ", message='" << from_enum.message() << "'\n";
}
