#include <filesystem>
#include <iostream>

int main()
{
    std::filesystem::directory_entry a("."), b("..");
    a = b;                                  // copy assignment: path (+ cached attributes) copied
    std::cout << "after copy assign, a.path() == b.path(): " << std::boolalpha << (a.path() == b.path()) << '\n';

    std::filesystem::directory_entry c("/tmp");
    a = std::move(c);                       // move assignment
    std::cout << "after move assign, a.path() == '/tmp': " << (a.path() == "/tmp") << '\n';
}
