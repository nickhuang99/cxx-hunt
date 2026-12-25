#include <forward_list>
#include <iostream>

int main()
{
    std::forward_list<int> fl{3, 2, 1};

    fl.push_front(4);
    fl.insert_after(fl.begin(), 5);
    fl.sort();

    for (int n : fl)
        std::cout << n << ' ';
    std::cout << '\n';
}
