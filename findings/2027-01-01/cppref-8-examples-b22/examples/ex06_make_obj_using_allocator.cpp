#include <iostream>
#include <memory>

struct Point
{
    int x, y;
    Point(int a, int b) : x(a), y(b) {}
};

int main()
{
    std::allocator<Point> alloc;
    Point p = std::make_obj_using_allocator<Point>(alloc, 3, 4);   // uses-allocator construction
    std::cout << "p = (" << p.x << ", " << p.y << ")\n";
}
