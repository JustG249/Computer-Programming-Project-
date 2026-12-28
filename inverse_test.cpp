// Ahmed Tamer: inverse and divide
#include "test_mains.h"

int main() {
    check("inverse", show(make("[2 0;0 4]").inverse()), "[0.5 0;0 0.25]");
    Matrix a = make("[1 2;3 4]");
    check("divide", show(a.multiply(make("[2 0;0 4]").inverse())), "[0.5 0.5;1.5 1]");
    check("Example 5 (inverse)", show(make("[1 -2.5;4 5.2]").inverse()), "[0.3421 0.1645;-0.2632 0.0658]");
    return 0;
}
