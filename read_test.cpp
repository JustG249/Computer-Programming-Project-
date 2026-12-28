// Omar Mohamed: readLine, read, readPower
#include "test_mains.h"

int main() {
    check("read", show(make("[1 -2.5;4 5.2]")), "[1 -2.5;4 5.2]");
    check("read complex", show(make("[1+2i 3i]")), "[1+2i 3i]");

    istringstream in("hello\n3\n");
    cin.rdbuf(in.rdbuf());
    check("readLine", readLine(), "hello");
    check("readPower", show(complex<float>(readPower(), 0)), "3");
    return 0;
}
