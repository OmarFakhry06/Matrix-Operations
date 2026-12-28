#include "main.h"

// For testing only
// #include "test_parsing_io.cpp"

using namespace std;

Matrix Matrix::Multiply(const Matrix &other) const {
    if (n <= 0 || m <= 0 || other.n <= 0 || other.m <= 0 || m != other.n) {
        Matrix err;
        Throw_ERROR();
        return err;
    }

    Matrix result(n, other.m);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < other.m; j++) {
            for (int k = 0; k < m; k++) {
                result.Mat[i][j] += Mat[i][k] * other.Mat[k][j];
            }
        }
    }
    return result;
}

//Complexity: O(log2(exponent))
//Binary Exponentiation
Matrix Matrix::Power(int exponent) const {
    if(exponent==1)return *this;

    if (n <= 0 || m <= 0 || n != m || exponent <= 0) {
        Matrix err;
        Throw_ERROR();
        return err;
    }

    //Make result Identity Matrix
    Matrix result(n, n);
    for (int i = 0; i < n; i++) {
        result.Mat[i][i] = complex<float>(1.0f, 0.0f);
    }
    Matrix base = *this;

    //Example:
    //exponent=5 -> binary 101
    //101
    //010
    //001
    //000

    while (exponent > 0) {
        if (exponent % 2 == 1) {
            result = result.Multiply(base);
        }
        
        exponent >>= 1;
        if (exponent > 0) {
            base = base.Multiply(base);
        }
    }
    return result;
}


// For testing only
// int main() {

//     Matrix mat1,mat2,result;
//     mat1.Matrix_Parsing("[1 2+i;3 5]");
//     mat2.Matrix_Parsing("[-5i  -4;-2-i +3i]");
//     cout<<"Mat1: \n";
//     mat1.Matrix_Printing();
//     cout<<endl;
//     cout<<"Mat2: \n";
//     mat2.Matrix_Printing();
//     cout<<endl;
//     result = mat1.Multiply(mat2);
//     cout<<"Multiplication of 2 matrices: \n";
//     result.Matrix_Printing();
//     cout<< endl;
//     cout<<"Power of Mat1: \n";
//     result=mat1.Power(2);
//     result.Matrix_Printing();
// }