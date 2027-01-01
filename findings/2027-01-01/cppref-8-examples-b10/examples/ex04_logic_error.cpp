#include <iostream>
#include <stdexcept>

int main()
{
    try {
        throw std::logic_error("precondition violated");
    } catch (const std::logic_error& e) {
        std::cout << "logic_error: " << e.what() << '\n';
    } catch (const std::exception& e) {
        std::cout << "std::exception: " << e.what() << '\n';
    }
}
