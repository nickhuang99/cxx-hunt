int main() {
    cat("Hello","world");  // error: no matching function
    cat(*punk{},*punk{});  // Matches 1st overload
}