template<typename T>
struct A {
    template<typename U>
    struct C;
};

template struct A<double>;

class B {
    template<typename U> friend struct A<double>::C;
};
