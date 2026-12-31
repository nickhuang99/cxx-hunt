struct C {
    C() { throw 1; }
    static void* operator new(unsigned long);
    static void operator delete(void*) = delete;
};

C* f() { return new C; }