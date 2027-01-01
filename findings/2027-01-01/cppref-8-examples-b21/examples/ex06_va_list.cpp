#include <cstdarg>
#include <iostream>

int sum(int count, ...)
{
    va_list ap;                              // holds the information needed by va_* macros
    va_start(ap, count);
    int total = 0;
    for (int i = 0; i < count; ++i)
        total += va_arg(ap, int);
    va_end(ap);
    return total;
}

int main()
{
    std::cout << "sum(3, 1, 2, 3) = " << sum(3, 1, 2, 3) << '\n';
}
