public:
    operator int*() { return m_int = nullptr; }
private:
    int* m_int;