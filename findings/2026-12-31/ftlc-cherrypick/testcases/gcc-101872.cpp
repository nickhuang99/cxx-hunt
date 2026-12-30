int start() {
    return impl().on_start(); // ... so impl() casts this to incorrect value
}