// N3323 — Tweaked wording for contextual conversions (C++14).
// explicit operator bool participates in EVERY contextual conversion to bool
// (if/while/do/for condition, logical !, &&, ||, ?:); it does NOT enable
// implicit conversion in copy-initialization.
#include <cstdio>

struct Flag {
    bool v;
    explicit operator bool() const { return v; }
};

int main() {
    Flag t{true}, f{false};
    int hits = 0;
    if (t) ++hits;
    if (!f) ++hits;
    if (t && !f) ++hits;
    if (t || f) ++hits;
    if (f) hits += 100; else ++hits;
    while (f) { hits += 1000; break; }
    for (; f; ) { hits += 1000; break; }
    do { ++hits; } while (f);
    int r = t ? 10 : 20;                       // ?: contextual conversion
    bool z = (t && t) && (t || f);             // operator bool under && / ||
    bool direct(Flag{true});                   // direct-initialization allows explicit
    bool st = static_cast<bool>(t);
    hits += (int)z + (int)direct + (int)st;
    std::printf("hits=%d r=%d\n", hits, r);
    return 0;
}
