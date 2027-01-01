#include <iostream>
#include <stdexcept>

int main()
{
    try {
        throw std::runtime_error("device not responding");
    } catch (const std::runtime_error& e) {
        std::cout << "runtime_error: " << e.what() << '\n';
    } catch (const std::exception& e) {
        std::cout << "std::exception: " << e.what() << '\n';
    }

    try {
        std::runtime_error re("caught through the std::exception base");
        throw re;
    } catch (const std::logic_error&) {
        std::cout << "wrong handler\n";
    } catch (const std::exception& e) {
        std::cout << "as std::exception: " << e.what() << '\n';
    }
}
