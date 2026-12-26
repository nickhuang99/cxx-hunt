#include <chrono>
#include <format>
#include <iostream>

int main()
{
    using namespace std::chrono;

    day d{15};

    // day carries only the day-of-month number, so %d is the only specifier
    // it can format.
    std::cout << std::format("{:%d}", d) << '\n';          // 15

    // Any specifier that asks for information a day does not have (%b month
    // name, %B, %a weekday) throws std::format_error.  A literal format string
    // like std::format("{:%b}", d) is rejected at compile time by the consteval
    // format_string check; supplying the specifier at run time reaches the
    // run-time check.
    for (const char* spec : { "{:%b}", "{:%B}", "{:%a}" })
    {
        try {
            std::string out = std::vformat(spec, std::make_format_args(d));
            std::cout << spec << " -> " << out << '\n';
        } catch (const std::format_error& e) {
            std::cout << spec << " -> format_error: " << e.what() << '\n';
        }
    }

    // Contrast: month has a locale name, so the same specifier works there.
    std::cout << "month {:%b} -> " << std::format("{:%b}", month{3}) << '\n';   // Mar
}
