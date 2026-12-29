// Negative probe from P2468R2: this one is meant to remain rejected
// (user-defined conversion operator + reversed candidate make != ill-formed)
struct Iterator {
    Iterator() = default;
    Iterator(int*) {}
    bool operator==(const Iterator&) const { return true; }
    operator int*() const { return nullptr; }
};
bool b = nullptr != Iterator{};
int main() { return 0; }
