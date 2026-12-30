struct x
{
    template<typename T>
    static void f(T);
};

template<typename T>
struct y
{
    template<typename U>
    static constexpr auto& f = T::template f<U>;
};

void f()
{
    // error: called object type 'void (&)(int)' is not a function or function pointer
    y<x>::f<int>(0);
}
