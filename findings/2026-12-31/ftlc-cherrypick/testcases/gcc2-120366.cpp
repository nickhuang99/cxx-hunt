accepts_bounded(__PRETTY_FUNCTION__); // ok
[](auto){
    accepts_bounded(__PRETTY_FUNCTION__); // ok
}(0);