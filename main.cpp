#include <fcntl.h>
#include <io.h>
#include <iostream>
#include "number_to_text.hpp"

int main() {

    
    _setmode(_fileno(stdout), _O_U16TEXT);
    _setmode(_fileno(stdin), _O_U16TEXT);

    long long number{};
    std::wcin >> number;

    std::wcout
        << number_to_text::convert(number)
        << L'\n';

    return 0;
}