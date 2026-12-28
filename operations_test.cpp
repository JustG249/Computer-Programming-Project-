// Omar Medhat: add, subtract, multiply, power
#include "test_mains.h"

int main() {
    Matrix a = make("[1 2;3 4]");
    Matrix b = make("[5 6;7 8]");
    check("add", show(a.add(b)), "[6 8;10 12]");
    check("subtract", show(a.subtract(b)), "[-4 -4;-4 -4]");
    check("multiply", show(a.multiply(b)), "[19 22;43 50]");
    check("power", show(make("[1 -2.5;4 5.2]").power(2)), "[-9 -15.5;24.8 17.04]");
    check("Example 1 (add)", show(make("[1 -2.5 3;4 5.25 6;7 8 9.12]").add(make("[3 4.2 10.2;12 -1 0;67 2 13]"))), "[4 1.7 13.2;16 4.25 6;74 10 22.12]");
    return 0;
}
