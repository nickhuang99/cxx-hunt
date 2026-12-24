#include <atomic>
#include <iostream>

int main()
{
    int counter = 10;

    {
        std::atomic_ref<int> ref(counter);
        ref += 5;
        ref -= 3;
        std::cout << ref.load() << '\n';
    }

    std::cout << counter << '\n';
}
