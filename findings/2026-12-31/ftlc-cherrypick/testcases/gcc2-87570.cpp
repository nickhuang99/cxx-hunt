
template <typename T, typename...>
using limit_argnum = T;

template <typename... T, typename... U>
void foo(limit_argnum<U, T>&&...) {}

int main()
{
    foo<int, long>(1, 2);
}


Clang and MSVC are fine with both examples.