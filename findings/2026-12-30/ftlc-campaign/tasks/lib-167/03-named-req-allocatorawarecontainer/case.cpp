#include <vector>
#include <memory>
#include <cstdio>
template<class T> struct A {
    typedef T value_type;
    int id;
    A(int i = 0) : id(i) {}
    template<class U> A(const A<U>& o) : id(o.id) {}
    T* allocate(std::size_t n) { return static_cast<T*>(::operator new(n * sizeof(T))); }
    void deallocate(T* p, std::size_t) { ::operator delete(p); }
};
int main() {
    std::vector<int, A<int> > v(A<int>(7));
    v.push_back(1); v.push_back(2);
    std::vector<int, A<int> > w(v);
    std::printf("n=%zu id=%d/%d same_alloc_type=%d\n", w.size(), v.get_allocator().id,
                w.get_allocator().id, (int)std::is_same<std::vector<int, A<int> >::allocator_type, A<int> >::value);
    return 0;
}
