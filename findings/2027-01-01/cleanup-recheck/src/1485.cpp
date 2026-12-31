template<class T> struct S { typedef int T2; };
int main() {
    S<int>::T2 x(S<int>::T2(3));
    return x == 3 ? 0 : 1;
}
