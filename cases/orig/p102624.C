template <class T> void spam(decltype([]{}) (*s)[sizeof(T)] = nullptr)
{ }
int main() { spam<int>(); }
