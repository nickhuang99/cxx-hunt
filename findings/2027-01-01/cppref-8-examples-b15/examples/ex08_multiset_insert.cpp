#include <iostream>
#include <set>

int main()
{
    std::multiset<int> ms;

    // (1) single element: multiset keeps duplicates
    ms.insert(3);
    ms.insert(1);
    ms.insert(3);

    // (5) a range
    int arr[] = {2, 3};
    ms.insert(arr, arr + 2);

    // (6) initializer list
    ms.insert({0, 1});

    std::cout << "elements (" << ms.size() << "):";
    for (int x : ms)
        std::cout << ' ' << x;
    std::cout << '\n';
}
