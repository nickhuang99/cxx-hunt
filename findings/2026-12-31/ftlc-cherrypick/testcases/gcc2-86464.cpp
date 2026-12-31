foo( foo const & ) = default;
foo( foo const & foo, int )
    : foo{ foo }
    {}
foo( foo const & foo, char )
    : foo::foo{ foo } // added a redundant type qualifier
    {}