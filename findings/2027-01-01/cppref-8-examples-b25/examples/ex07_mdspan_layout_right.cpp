#include <cstddef>
#include <iostream>
#include <mdspan>

int main()
{
    // layout_right: last dimension has stride 1 (row-major)
    std::layout_right::mapping<std::extents<std::size_t, 2, 3>> m;
    std::cout << "stride(0)=" << m.stride(0) << " stride(1)=" << m.stride(1)
              << " required_span_size=" << m.required_span_size() << '\n'
              << std::boolalpha
              << "mapping == mapping: " << (m == decltype(m){}) << '\n';
}
