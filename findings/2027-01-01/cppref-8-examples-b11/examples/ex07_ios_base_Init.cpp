#include <iostream>
#include <sstream>

struct static_user
{
    static_user() { std::cout << "static_user constructed (std::cout is already usable)\n"; }
};

std::ios_base::Init io_init;   // <iostream> acts as if it defines one; constructing it explicitly is allowed
static_user su;                // safe: <iostream> was included before this object

int main()
{
    std::ostringstream os;
    os << "basic_ostringstream works too";
    std::cout << os.str() << '\n';
}
