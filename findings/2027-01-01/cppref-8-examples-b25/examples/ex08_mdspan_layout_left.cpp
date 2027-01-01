#include <cstddef>
#include <iostream>
#include <mdspan>

int main()
{
    // layout_left: first dimension has stride 1 (column-major)
    std::layout_left::mapping<std::extents<std::size_t, 2, 3>> m;
    std::cout << "stride(0)=" << m.stride(0) << " stride(1)=" << m.stride(1)
              << " required_span_size=" << m.required_span_size() << '\n';
}
