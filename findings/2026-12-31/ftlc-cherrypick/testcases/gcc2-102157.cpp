
Second is the conversion is also invalid:
struct A{
    constexpr A(double rf){}
};
template<class T, T B>
struct C{};
int main() {
    C<A,0> b;
}