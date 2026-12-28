#include <chrono>
#include <format>
#include <iostream>
#include <string>
int main() {
    using namespace std::chrono;
    day d5{5};
    for (const char* spec : {"{:%d}", "{:%e}", "{:%Od}", "{:%Oe}", "{:%n}", "{:%t}", "{:%o}", "{:%b}"}) {
        try {
            std::string out = std::vformat(spec, std::make_format_args(d5));
            std::cout << spec << " -> [" << out << "] len=" << out.size() << '\n';
        } catch (const std::format_error& e) {
            std::cout << spec << " -> ERR " << e.what() << '\n';
        }
    }
}
