if (do_ub) {
    D d;
    return static_cast<D*>(&d.member) != nullptr;
}