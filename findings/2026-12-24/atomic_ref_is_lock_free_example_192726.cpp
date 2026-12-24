#include <atomic>
#include <iostream>

struct One     { char a; };              // 1 byte, alignment 1
struct Three   { char a[3]; };           // 3 bytes, alignment 1
struct Four    { int a; };               // 4 bytes
struct alignas(4) FourPadded { char a[3]; };  // 3 bytes of data, size 4, alignment 4
struct Sixteen { long long a, b; };      // 16 bytes, alignment 8

template <class T>
void show(const char* name)
{
    std::cout << name
              << ": size=" << sizeof(T)
              << ", alignof=" << alignof(T)
              << ", required_alignment=" << std::atomic_ref<T>::required_alignment
              << ", is_always_lock_free=" << std::atomic_ref<T>::is_always_lock_free
              << '\n';
}

int main()
{
    std::cout << std::boolalpha;
    show<int>("int");
    show<double>("double");
    show<void*>("void*");
    show<long double>("long double");
    show<One>("One");
    show<Three>("Three");
    show<FourPadded>("FourPadded");
    show<Four>("Four");
    show<Sixteen>("Sixteen");

    int value = 0;
    std::atomic_ref<int> ref(value);
    std::cout << "atomic_ref<int>::is_lock_free(): " << ref.is_lock_free() << '\n';
}
