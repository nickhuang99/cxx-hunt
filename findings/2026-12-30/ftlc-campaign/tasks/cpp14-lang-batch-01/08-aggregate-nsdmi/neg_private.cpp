// NEGATIVE: private member makes the class a non-aggregate.
class P { int a = 1; public: int b = 2; };
int main() { P p{1, 2}; return p.b; }
