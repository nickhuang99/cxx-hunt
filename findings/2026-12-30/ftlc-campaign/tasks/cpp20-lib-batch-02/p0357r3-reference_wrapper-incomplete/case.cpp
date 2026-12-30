#include <functional>
#include <type_traits>
#include <iostream>

struct Incomplete;     // declared, not defined yet
using RW = std::reference_wrapper<Incomplete>;
static_assert(std::is_class_v<std::reference_wrapper<Incomplete>>);
static_assert(sizeof(std::reference_wrapper<Incomplete>) == sizeof(Incomplete*));
std::reference_wrapper<Incomplete>* ptr_slot = nullptr;

struct Incomplete { int v = 5; int get() const { return v; } };

struct Holder { std::reference_wrapper<Incomplete> r; };

int main() {
    Incomplete obj;
    Holder h{std::ref(obj)};
    std::cout << h.r.get().get() << " " << std::is_same_v<std::reference_wrapper<int()>, std::reference_wrapper<int()>> << "\n";
    (void)ptr_slot;
    return 0;
}
