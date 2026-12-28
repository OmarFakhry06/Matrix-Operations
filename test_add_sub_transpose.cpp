// For testing only
// #include "test_parsing_io.cpp"

#include "main.h"

using namespace std;

Matrix Matrix::Plus(const Matrix &other) const{
    if(n==other.n&& m==other.m)
    {
        Matrix sum(n, m); 
        for (int i = 0;i < n;i++)
        {
            for (int j = 0;j < m;j++) {
                sum.Mat[i][j] = Mat[i][j] + other.Mat[i][j];
            }
        }
        return sum;
    }
    else {
        Throw_ERROR();
        return Matrix();
    }
}

Matrix Matrix::Subtract(const Matrix &other) const{
    if(n==other.n&& m==other.m)
    {
        Matrix sub(n, m); 
        for (int i = 0;i < n;i++)
        {
            for (int j = 0;j < m;j++) {
                sub.Mat[i][j] = Mat[i][j] - other.Mat[i][j];
            }
        }
        return sub;
    }
    else {
        Throw_ERROR();
        return Matrix();
    }
}

Matrix Matrix::Transpose() const {
    Matrix t(m, n);
    for (int i = 0;i<n;i++)
    {
        for (int j=0; j<m ;j++)
        {
            t.Mat[j][i] = Mat[i][j];
        }
    }
    return t;
}

// For testing only
// int main(){
//     Matrix mat1,mat2,result;
//     mat1.Matrix_Parsing("[2+3i  3i;2 3+3i]");
//     mat2.Matrix_Parsing("[5i  4+2i;3+5i 5]");
//     cout<<"Mat1: \n";
//     mat1.Matrix_Printing();
//     cout<<endl;
//     cout<<"Mat2: \n";
//     mat2.Matrix_Printing();
//     cout<<endl;
//     result = mat1.Plus(mat2);
//     cout<<"Summation of 2 matrices: \n";
//     result.Matrix_Printing();
//     cout<< endl;
//     result = mat1.Subtract(mat2);
//     cout<<"Subtraction of 2 matrices: \n";
//     result.Matrix_Printing();
//     cout<< endl;
//     cout<<"Transpose of mat1: \n";
//     result = mat1.Transpose();
//     result.Matrix_Printing();
// }
