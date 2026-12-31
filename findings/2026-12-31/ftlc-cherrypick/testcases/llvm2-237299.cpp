struct S { int a; };
struct T { T(S) {} };
int main() {
 T S(S{1});
}
