// nested local class with static data member (C++20)
void f(){ struct L { static inline int x = 1; }; (void)L::x; }
int main(){ f(); }
