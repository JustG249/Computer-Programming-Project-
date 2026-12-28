// Mohamed Hashem: printElement, print, transpose
#include "test_mains.h"

int main() {
    check("transpose", show(make("[1 -2.5;4 5.2]").transpose()), "[1 4;-2.5 5.2]");
    check("printElement", show(complex<float>(3, -1)), "3-1i");
    return 0;
}
