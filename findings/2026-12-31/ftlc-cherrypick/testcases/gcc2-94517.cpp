template 
<
    std::enable_if_t
    <   
        std::is_default_constructible_v
        <
            NoDefault
        >
    >* = nullptr
> X() : NoDefault{}
{
}