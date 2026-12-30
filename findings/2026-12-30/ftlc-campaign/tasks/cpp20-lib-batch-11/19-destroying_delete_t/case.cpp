// 19-destroying_delete_t — std::destroying_delete_t / std::destroying_delete (C++20, P0722R3)
// Why: allows a class-specific operator delete to be "destroying" — the compiler
// does NOT call the destructor before operator delete, so operator delete gets the
// pointer to the still-alive object and can decide the real size/type (sized delete
// with virtual destructors, class-specific allocation).
#include <new>
#include <cstdio>
#include <cstddef>
#include <type_traits>

struct Base {
    static inline int dtor = 0;
    int tag = 1;
    virtual ~Base() { ++dtor; }
    // destroying delete: compiler skips the destructor call; we destroy by hand
    static void operator delete(Base* p, std::destroying_delete_t) {
        std::printf("destroying delete called tag=%d\n", p->tag);
        p->~Base();
        ::operator delete(p);
    }
    static void* operator new(std::size_t n) { return ::operator new(n); }
};

struct Derived : Base {
    int extra = 2;
    ~Derived() override { ++dtor; }
};

int main() {
    std::printf("is_empty=%d is_same=%d\n", (int)std::is_empty_v<std::destroying_delete_t>,
                (int)std::is_same_v<decltype(std::destroying_delete), const std::destroying_delete_t>);
    Base* p = new Derived();
    std::printf("before dtor=%d\n", Base::dtor);
    delete p;  // dynamic type Derived; destroying delete sees the real object
    std::printf("after dtor=%d\n", Base::dtor);
    // destroying_delete_t is NOT default constructible in a way that matters:
    // static_assert(!std::is_default_constructible_v<std::destroying_delete_t>); // explicit default ctor exists
    static_assert(std::is_trivially_default_constructible_v<std::destroying_delete_t>);
    std::printf("ok\n");
}
