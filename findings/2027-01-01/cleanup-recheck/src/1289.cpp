struct NA { private: int x; public: int y; };
int main() { NA n{ .y = 1 }; return n.y; }
