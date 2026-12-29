enum class E : unsigned char { A = 1 };
int main(){ E e{300}; return (int)e; }       // narrowing: must be rejected
