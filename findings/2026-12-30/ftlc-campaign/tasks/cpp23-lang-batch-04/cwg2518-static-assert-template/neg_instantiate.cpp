// Negative probe: instantiating bad_type makes the static_assert fail
template <class T>
struct bad_type {
    static_assert(false, "error on instantiation");
};
bad_type<int> x;        // error: static assertion failed
int main() { return 0; }
