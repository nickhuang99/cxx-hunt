#include <atomic>
#include <iostream>

int main()
{
    int value = 10;
    std::atomic_ref<int> ref(value);

    std::cout << "++ref  -> " << ++ref  << " (value " << value << ")\n"
              << "ref--  -> " << ref--  << " (value " << value << ")\n"
              << "--ref  -> " << --ref  << " (value " << value << ")\n"
              << "ref++  -> " << ref++  << " (value " << value << ")\n";
}
