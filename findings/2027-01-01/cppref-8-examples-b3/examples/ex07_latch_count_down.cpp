#include <iostream>
#include <latch>

int main()
{
    std::latch done(3);

    std::cout << "count_down 1\n";
    done.count_down();  // 3 -> 2
    std::cout << "count_down 2\n";
    done.count_down();  // 2 -> 1
    done.count_down(1); // 1 -> 0: unblocks waiting threads
    done.wait();        // returns immediately (counter is already 0)
    std::cout << "wait returned\n";
}
