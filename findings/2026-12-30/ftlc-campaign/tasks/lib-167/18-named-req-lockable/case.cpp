#include <mutex>
#include <cstdio>
struct L {
    int state;
    L() : state(0) {}
    void lock() { state = 1; }
    void unlock() { state = 0; }
    bool try_lock() { if (state) return false; state = 1; return true; }
};
int main() {
    L l;
    bool a = l.try_lock();
    bool b = l.try_lock();
    std::printf("first=%d second=%d state=%d\n", (int)a, (int)b, l.state);
    l.unlock();
    std::printf("after=%d\n", (int)l.try_lock());
    return 0;
}
