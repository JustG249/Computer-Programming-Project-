#include <iostream>   // cin, cout
#include <string>     // string, getline
#include <vector>     // vector (an array that can grow)
#include <complex>    // complex numbers
#include <cmath>      // isfinite
#include <cstdlib>    // exit, atof, atoi
using namespace std;

// The Matrix class: its values and everything we can do with it
class Matrix {
private:
    int rows;
    int cols;
    vector<vector<complex<float> > > data;

    float smallLimit();
    int findPivot(int col);

public:
    Matrix() {                       // empty matrix
        rows = 0;
        cols = 0;
    }

    Matrix(int r, int c) {           // r x c matrix full of zeros
        rows = r;
        cols = c;
        data = vector<vector<complex<float> > >(r, vector<complex<float> >(c));
    }

    void read();
    void print();
    Matrix transpose();
    Matrix add(Matrix b);
    Matrix subtract(Matrix b);
    Matrix multiply(Matrix b);
    Matrix power(int n);
    complex<float> determinant();
    Matrix inverse();
};

// Prints ERROR and stops the program
void fail() {
    cout << "ERROR";
    exit(0);
}

// ============================================================
// Part 4: Omar Medhat Omar Ali (ID: 2500475)
// Add, Subtract, Multiply and Power
// ============================================================

Matrix Matrix::add(Matrix b) {
    if (rows != b.rows || cols != b.cols)
        fail();
    Matrix result(rows, cols);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            result.data[i][j] = data[i][j] + b.data[i][j];
    return result;
}

Matrix Matrix::subtract(Matrix b) {
    if (rows != b.rows || cols != b.cols)
        fail();
    Matrix result(rows, cols);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            result.data[i][j] = data[i][j] - b.data[i][j];
    return result;
}

// Computers leave tiny leftovers like 0.0000001 instead of 0
complex<float> removeTiny(complex<float> number) {
    float real = number.real();
    float imag = number.imag();
    if (abs(real) < 0.000001) real = 0;
    if (abs(imag) < 0.000001) imag = 0;
    return complex<float>(real, imag);
}

Matrix Matrix::multiply(Matrix b) {
    if (cols != b.rows)
        fail();
    Matrix result(rows, b.cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < b.cols; j++) {
            complex<float> sum = 0;
            for (int k = 0; k < cols; k++)
                sum = sum + data[i][k] * b.data[k][j];   // row times column
            result.data[i][j] = removeTiny(sum);
        }
    }
    return result;
}

// Multiply the matrix by itself again and again
Matrix Matrix::power(int n) {
    if (rows != cols)
        fail();
    Matrix result = *this;                 // *this means "this matrix"
    for (int i = 1; i < n; i++)
        result = result.multiply(*this);
    return result;
}

// ============================================================
// Part 5: Abdelrahman Mohamed Hamza (ID: 2500521)
// Determinant
// ============================================================

// Values this small (compared with the biggest value) count as zero
float Matrix::smallLimit() {
    float biggest = 0;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            if (abs(data[i][j]) > biggest)
                biggest = abs(data[i][j]);
    return biggest * 0.000001;
}

// Finds the row (from col downwards) with the biggest value in that column
int Matrix::findPivot(int col) {
    int best = col;
    for (int i = col + 1; i < rows; i++)
        if (abs(data[i][col]) > abs(data[best][col]))
            best = i;
    return best;
}

// Make all values under the diagonal zero, then multiply the diagonal
complex<float> Matrix::determinant() {
    if (rows != cols)
        fail();

    Matrix a = *this;              // work on a copy of this matrix
    float limit = a.smallLimit();
    complex<float> det = 1;

    for (int col = 0; col < a.cols; col++) {
        int pivot = a.findPivot(col);
        if (abs(a.data[pivot][col]) <= limit)
            return 0;

        if (pivot != col) {
            a.data[pivot].swap(a.data[col]);   // swapping rows
            det = -det;                        // changes the sign
        }
        det = det * a.data[col][col];

        for (int i = col + 1; i < a.rows; i++) {
            complex<float> factor = a.data[i][col] / a.data[col][col];
            for (int j = col; j < a.cols; j++)
                a.data[i][j] = a.data[i][j] - factor * a.data[col][j];
        }
    }
    return det;
}

// ============================================================
// Part 6: Ahmed Tamer Hussein Abdelghafar Hagag
// Inverse and main (including Divide)
// ============================================================

// Gauss-Jordan: turn A into the identity; the same steps turn
// the identity into the inverse
Matrix Matrix::inverse() {
    if (rows != cols)
        fail();

    Matrix a = *this;              // work on a copy of this matrix
    int n = rows;
    float limit = a.smallLimit();

    Matrix inv(n, n);
    for (int i = 0; i < n; i++)
        inv.data[i][i] = 1;                    // identity matrix

    for (int col = 0; col < n; col++) {
        int pivot = a.findPivot(col);
        if (abs(a.data[pivot][col]) <= limit)  // no inverse
            fail();

        a.data[pivot].swap(a.data[col]);
        inv.data[pivot].swap(inv.data[col]);

        // make the diagonal value equal 1
        complex<float> d = a.data[col][col];
        for (int j = 0; j < n; j++) {
            a.data[col][j] = a.data[col][j] / d;
            inv.data[col][j] = inv.data[col][j] / d;
        }

        // make the rest of the column zero
        for (int i = 0; i < n; i++) {
            if (i == col)
                continue;
            complex<float> factor = a.data[i][col];
            for (int j = 0; j < n; j++) {
                a.data[i][j] = a.data[i][j] - factor * a.data[col][j];
                inv.data[i][j] = inv.data[i][j] - factor * inv.data[col][j];
            }
        }
    }

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            inv.data[i][j] = removeTiny(inv.data[i][j]);
    return inv;
}

// ============================================================
// Part 3: Mohamed Hashem Awd Allah (ID: 2500731)
// Printing and Transpose
// ============================================================

void printElement(complex<float> number) {
    float real = number.real();
    float imag = number.imag();

    if (!isfinite(real) || !isfinite(imag))    // number became too big
        fail();

    if (real == 0) real = 0;        // so we never print -0

    if (imag == 0) {                // real number
        cout << real;
    } else if (real == 0) {         // imaginary number
        cout << imag << "i";
    } else {                        // both parts
        cout << real;
        if (imag > 0) cout << "+";
        cout << imag << "i";
    }
}

void Matrix::print() {
    // check all values first, so we print only ERROR if one is too big
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            if (!isfinite(data[i][j].real()) || !isfinite(data[i][j].imag()))
                fail();

    cout << "[";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printElement(data[i][j]);
            if (j < cols - 1) cout << " ";
        }
        if (i < rows - 1) cout << ";";
    }
    cout << "]";
}

// Rows become columns
Matrix Matrix::transpose() {
    Matrix result(cols, rows);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            result.data[j][i] = data[i][j];
    return result;
}

// ============================================================
// Part 1: Tareq Suhail Obaid (ID: 2401011)
// Turning one piece of text into a number
// ============================================================

// Is the text a normal number like 5, -2.5 or +3 ?
bool isNumber(string text) {
    int digits = 0;
    int dots = 0;
    for (int i = 0; i < text.length(); i++) {
        if (text[i] >= '0' && text[i] <= '9')
            digits++;
        else if (text[i] == '.')
            dots++;
        else if ((text[i] == '+' || text[i] == '-') && i == 0)
            continue;                  // a sign is allowed at the start
        else
            return false;
    }
    return digits > 0 && dots <= 1;
}

float toNumber(string text) {
    if (!isNumber(text))
        fail();
    return atof(text.c_str());
}

// Reads 5, -2.5, 4i, -i, 3+4i or 3-i
complex<float> readElement(string text) {
    if (text.length() == 0)
        fail();

    // no i at the end: it is a real number
    if (text[text.length() - 1] != 'i')
        return complex<float>(toNumber(text), 0);

    text = text.substr(0, text.length() - 1);      // remove the i

    // find the sign that separates the real and imaginary parts
    int split = 0;
    for (int i = 1; i < text.length(); i++)
        if (text[i] == '+' || text[i] == '-')
            split = i;

    float real = 0;
    if (split > 0)
        real = toNumber(text.substr(0, split));

    string imagText = text.substr(split);
    float imag;
    if (imagText == "" || imagText == "+")
        imag = 1;
    else if (imagText == "-")
        imag = -1;
    else
        imag = toNumber(imagText);

    return complex<float>(real, imag);
}

// ============================================================
// Part 2: Omar Mohamed Said Mohamed (ID: 2500481)
// Reading the input
// ============================================================

string readLine() {
    string line;
    if (!getline(cin, line))     // there is no line to read
        fail();
    return line;
}

// Reads a matrix like [1 2;3 4]
void Matrix::read() {
    string line = readLine();
    int length = line.length();

    if (length < 3 || line[0] != '[' || line[length - 1] != ']')
        fail();

    vector<vector<complex<float> > > allRows;
    vector<complex<float> > row;
    string word = "";

    // go through the characters between [ and ]
    for (int i = 1; i < length; i++) {
        if (line[i] == ' ' || line[i] == ';' || i == length - 1) {
            row.push_back(readElement(word));      // a number ended
            word = "";

            if (line[i] == ';' || i == length - 1) {   // a row ended
                allRows.push_back(row);
                row.clear();
            }
        } else {
            word = word + line[i];
        }
    }

    rows = allRows.size();
    cols = allRows[0].size();
    if (rows > 100 || cols > 100)
        fail();

    for (int i = 0; i < rows; i++)
        if (allRows[i].size() != cols)     // rows must have the same length
            fail();

    data = allRows;
}

// Reads the power, which must be a positive whole number
int readPower() {
    string line = readLine();
    if (line.length() == 0 || line.length() > 9)
        fail();

    for (int i = 0; i < line.length(); i++)
        if (line[i] < '0' || line[i] > '9')
            fail();

    int power = atoi(line.c_str());
    if (power == 0)
        fail();
    return power;
}

// ============================================================
// main (Part 6: Ahmed Tamer Hussein Abdelghafar Hagag) ID: 2500173
// ============================================================

int main() {
    Matrix a;
    a.read();
    string op = readLine();

    if (op == "+" || op == "-" || op == "*" || op == "/") {
        Matrix b;
        b.read();
        if (op == "+")      a.add(b).print();
        else if (op == "-") a.subtract(b).print();
        else if (op == "*") a.multiply(b).print();
        else                a.multiply(b.inverse()).print();
    } else if (op == "^") {
        int n = readPower();
        a.power(n).print();
    } else if (op == "T") {
        a.transpose().print();
    } else if (op == "D") {
        printElement(a.determinant());
    } else if (op == "I") {
        a.inverse().print();
    } else {
        fail();
    }
    return 0;
}
