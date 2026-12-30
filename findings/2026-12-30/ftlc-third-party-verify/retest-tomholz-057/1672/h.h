#pragma once
struct B {};
namespace { }
template <typename T> int erase(B&, const T&) { return 1; }
