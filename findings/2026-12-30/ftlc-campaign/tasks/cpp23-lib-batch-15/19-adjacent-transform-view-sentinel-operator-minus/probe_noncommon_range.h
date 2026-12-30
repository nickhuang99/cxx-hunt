#pragma once
#include <cstddef>
#include <iterator>

// FWD: forward, non-common, non-sized range (distinct sentinel type).
struct FwdRange {
  struct It {
    int* p;
    using value_type = int;
    using difference_type = std::ptrdiff_t;
    int& operator*() const { return *p; }
    It& operator++() { ++p; return *this; }
    It operator++(int) { It t = *this; ++p; return t; }
    bool operator==(const It& o) const { return p == o.p; }
  };
  struct Se { int* e; };
  friend bool operator==(const It& i, const Se& s) { return i.p == s.e; }
  int* b; int* e;
  It begin() const { return {b}; }
  Se end() const { return {e}; }
};

// NCR: random-access, sized, non-common forward range (distinct sentinel, sized_sentinel_for holds).
struct NCRange {
  struct It {
    int* p;
    using value_type = int;
    using difference_type = std::ptrdiff_t;
    using iterator_concept = std::random_access_iterator_tag;
    using iterator_category = std::random_access_iterator_tag;
    int& operator*() const { return *p; }
    It& operator++() { ++p; return *this; }
    It operator++(int) { It t = *this; ++p; return t; }
    It& operator--() { --p; return *this; }
    It operator--(int) { It t = *this; --p; return t; }
    It& operator+=(std::ptrdiff_t n) { p += n; return *this; }
    It& operator-=(std::ptrdiff_t n) { p -= n; return *this; }
    It operator+(std::ptrdiff_t n) const { return {p + n}; }
    friend It operator+(std::ptrdiff_t n, const It& i) { return {i.p + n}; }
    It operator-(std::ptrdiff_t n) const { return {p - n}; }
    std::ptrdiff_t operator-(const It& o) const { return p - o.p; }
    int& operator[](std::ptrdiff_t n) const { return p[n]; }
    bool operator==(const It&) const = default;
    auto operator<=>(const It&) const = default;
  };
  struct Se { int* e; };
  friend bool operator==(const It& i, const Se& s) { return i.p == s.e; }
  friend std::ptrdiff_t operator-(const Se& s, const It& i) { return s.e - i.p; }
  friend std::ptrdiff_t operator-(const It& i, const Se& s) { return i.p - s.e; }
  int* b; int* e;
  It begin() const { return {b}; }
  Se end() const { return {e}; }
  std::ptrdiff_t size() const { return e - b; }
};
