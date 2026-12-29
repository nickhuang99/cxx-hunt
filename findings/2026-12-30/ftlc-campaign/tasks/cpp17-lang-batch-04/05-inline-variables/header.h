// shared header for the inline-variables test (included by case.cpp and tu2.cpp)
#ifndef FTLC_B04_05_HEADER_H
#define FTLC_B04_05_HEADER_H

inline int shared_counter = 0;          // inline variable, external linkage, one entity

struct S {
    inline static int n = 42;           // inline static data member (C++17)
    static constexpr int K = 7;         // constexpr static data member: implicitly inline
    static int address_is_same();
};

int from_tu2();
int tu2_plain();
int* tu2_counter_ref();
int* tu2_s_n_ref();

#endif
