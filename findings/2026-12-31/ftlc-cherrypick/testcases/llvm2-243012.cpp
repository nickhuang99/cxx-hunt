void fn() {
    return [](auto ... a) requires([] {return true; }()) {}();
}
