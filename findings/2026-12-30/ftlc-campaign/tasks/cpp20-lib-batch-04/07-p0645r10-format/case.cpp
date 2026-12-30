// P0645R10 Text formatting — std::format
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/format.html
// Why: type-safe, printf-like formatting with {} replacement fields, alignment/width/precision specifiers.
#include <format>
#include <string>
#include <vector>
#include <cstdio>

int main() {
    std::string s = std::format("{} {} {}", 42, "str", 3.5);
    printf("a=%s\n", s.c_str());
    printf("b=%s\n", std::format("[{:>5}] [{:<5}] [{:^5}] [{:05}]", 7, 7, 7, 7).c_str());
    printf("c=%s\n", std::format("{:x} {:X} {:o} {:b} {:#x}", 255, 255, 8, 5, 255).c_str());
    printf("d=%s\n", std::format("{:+.3f} {:e} {:g}", 3.14159, 12345.6, 0.0001).c_str());
    printf("e=%s\n", std::format("{{literal}} {:>{}}", "x", 3).c_str());
    printf("f=%c\n", std::format("{}", 65)[0]);
    // runtime format string (std::vformat): argument index out of range & bad spec => format_error
    bool threw = false;
    try { (void)std::vformat(std::string("{} {}"), std::make_format_args(*(new int(1)))); } catch (const std::format_error&) { threw = true; }
    printf("threw=%d\n", (int)threw);
    threw = false;
    try { (void)std::vformat(std::string("{:d}"), std::make_format_args(*(new int(7)))); } catch (const std::format_error&) { threw = true; }
    printf("threw2=%d\n", (int)threw);
    printf("size=%zu\n", std::formatted_size("{}", 12345));
    char buf[4] = {};
    auto r = std::format_to_n(buf, 3, "{}", 12345);
    printf("to_n=%td buf=%c%c%c\n", (long)r.size, buf[0], buf[1], buf[2]);
    return 0;
}
