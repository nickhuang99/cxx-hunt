{
Variant<float, int, char> variant;
BinaryOutputStream stream;
stream << variant;
return 0;
}