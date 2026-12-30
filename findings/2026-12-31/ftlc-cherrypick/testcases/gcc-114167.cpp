[](auto... ch){
    [ch...](Ts... newvals) {
        (a(ch, newvals), ...);
    }(3,4);
}(1,2);