enum class E { A, B };
int main(){ E e = E::A; switch(e){ case E::A: return 0; } return 1; }
