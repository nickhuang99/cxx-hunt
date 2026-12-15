// P3424R2 deallocation functions with throwing exception spec ill-formed ; clang official: No
void operator delete(void*) noexcept(false);
int main(){}
