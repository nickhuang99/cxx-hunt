#include <array>
#include <iostream>
#include <mdspan>

int main()
{
    std::array<int, 4> data{10, 20, 30, 40};
    std::mdspan<int, std::dextents<std::size_t, 1>> m(data.data(), 4);

    std::cout << "m[2] = " << m[2] << '\n';
    std::cout << "accessor: ";
    auto acc = m.accessor();                       // std::default_accessor<int>
    for (std::size_t i = 0; i < m.extent(0); ++i)
        std::cout << acc.access(acc.offset(m.data_handle(), i), 0) << ' ';
    std::cout << '\n';
}
