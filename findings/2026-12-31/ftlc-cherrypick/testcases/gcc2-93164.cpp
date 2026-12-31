template <class... Args>
X(Args&&... args) {
}
template<class... Args>
X& operator=(Args&&... args) {
    return *this;
}