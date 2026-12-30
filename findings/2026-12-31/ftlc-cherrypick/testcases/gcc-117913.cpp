void operator delete(Implicit*, std::destroying_delete_t) {
    std::puts("destroyed implicit");
}