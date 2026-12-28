// Abdelrahman: determinant
#include "test_mains.h"

int main() {
    check("determinant", show(make("[1 -2.5;4 5.2]").determinant()), "15.2");
    check("complex determinant", show(make("[1i 0;0 1i]").determinant()), "-1");
    return 0;
}
