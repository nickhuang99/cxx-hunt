// second translation unit for the inline-variables test
#include "header.h"

extern int g_plain;

int S::address_is_same() {
    return &K == &(S::K);  // same object: K is inline (implicitly via constexpr static member)
}

int from_tu2() {
    return shared_counter * 10 + S::n;
}
int* tu2_counter_ref() {
    return &shared_counter;
}
int* tu2_s_n_ref() {
    return &S::n;
}
int tu2_plain() {
    return g_plain + S::n;
}
