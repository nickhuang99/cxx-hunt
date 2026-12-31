void foo() const
{
    [*this]() mutable
    {
        a = 0;
    }();
}