#include <sstream>
#define main program_main
#include "Project_Final.cpp"
#undef main

// Build a matrix from text, using read()
Matrix make(string text) {
    istringstream in(text);
    streambuf* old = cin.rdbuf(in.rdbuf());
    Matrix m;
    m.read();
    cin.rdbuf(old);
    return m;
}

// Get what print() writes, as a string
string show(Matrix m) {
    ostringstream out;
    streambuf* old = cout.rdbuf(out.rdbuf());
    m.print();
    cout.rdbuf(old);
    return out.str();
}

// Same, for a single value
string show(complex<float> x) {
    ostringstream out;
    streambuf* old = cout.rdbuf(out.rdbuf());
    printElement(x);
    cout.rdbuf(old);
    return out.str();
}

void check(string name, string actual, string expected) {
    cout << name << "\n  expected: " << expected << "\n  actual:   " << actual
         << "\n  " << (actual == expected ? "PASS" : "FAIL") << endl;
}
