auto L = []() { return 42; };

int foo() { return decltype(L)::__invoke(0); }
