// Tareq: isNumber, toNumber, readElement
#include "test_mains.h"

int main() {
    check("isNumber(-2.5)", isNumber("-2.5") ? "true" : "false", "true");
    check("isNumber(2a)", isNumber("2a") ? "true" : "false", "false");
    check("toNumber(+3)", show(complex<float>(toNumber("+3"), 0)), "3");
    check("readElement(3+4i)", show(readElement("3+4i")), "3+4i");
    check("readElement(-i)", show(readElement("-i")), "-1i");
    return 0;
}
