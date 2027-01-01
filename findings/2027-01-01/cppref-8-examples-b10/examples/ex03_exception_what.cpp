#include <exception>
#include <iostream>

int main()
{
    try {
        throw std::exception{};
    } catch (const std::exception& e) {
        std::cout << "caught std::exception, what() = " << e.what() << '\n';
    }
    std::cout << "what() pointer is valid until the exception is destroyed\n";
}
