#include <iostream>
#include <vector>
#include <string>
#include <complex>
#include <cstdlib>
#include <sstream>
#include <algorithm>
#include <tuple>
#include "main.h"

using namespace std;


void Matrix::Matrix_Parsing(string s){

    //Clearing matrix before parsing
    n=0,m=0;
    Mat.clear();

    int len=s.size();
    if(len<3||s[0]!='['||s[len-1]!=']'){
        return Throw_ERROR();
    }
    vector<complex<float>>numbers;

    for(int i=1;i<len;){

        //Removing any excess whitespaces
        while(s[i]==' ')i++;
        string num="";

        //Extracting Number According to the format
        while(i<len && s[i]!=' ' && s[i]!=']' && s[i]!=';'){
            num+=s[i];
            i++;
        }

        //Complex Number Extraction
        complex<float>extracted_num;
        complex_extraction(num,extracted_num);
        numbers.push_back(extracted_num);

        //Remove any excess whitespaces
        while(s[i]==' ')i++;

        //Row has been ended
        if(s[i]==';'||s[i]==']'){
            //Whether the number of columns changed or not between different rows
            if(m>0 && m!=numbers.size()){
                return Throw_ERROR();
            }
            m=numbers.size();
            Mat.push_back(numbers);
            n++;
            numbers.clear();
            i++;
        }
    }
    return;
}

void Matrix::Matrix_Printing() const{

    cout<<'['<<'\n';

    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){

            Print_Complex_Number(Mat[i][j]);
            if(j!=m-1)cout<<"    ";
        }
        if(i!=n-1)cout<<'\n';
    }
    cout<<'\n'<<']';
}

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
Matrix Matrix::Power(int exponent) const {

    if(exponent==1)return *this;

    if (n <= 0 || m <= 0 || n != m || exponent <= 0) {
        Matrix err;
        Throw_ERROR();
        return err;
    }

    Matrix result = *this;

    for (int p = 1; p < exponent; p++) {
        result = result.Multiply(*this);
    }
    return result;
}



bool Matrix::Square_Matrix() const{
        return n>0 && n == m;
    // returns true only for square non-empty matricies.
}


Matrix Matrix::Identity(int n) const{
    Matrix id(n, n); 
    for (int i = 0; i < n; i++) {
        id.Mat[i][i] = {1.0f, 0.0f};
    }
    return id;
}

Matrix Matrix::Inverse() const {
    if (!Square_Matrix()) {
        throw std::invalid_argument("Inverse requires a non-empty square matrix.");
    }

    auto mat = Mat;
    Matrix inv = Identity(n);

    // Forward pass: turn matrix into upper triangular (sane on the inv matrix)
    for (int i = 0; i < n; i++) {
        if (std::abs(mat[i][i]) < 1e-9f) {
            bool swapped = false;
            for (int k = i + 1; k < n; k++) {
                if (std::abs(mat[k][i]) > 1e-9f) {
                    std::swap(mat[i], mat[k]);
                    std::swap(inv.Mat[i], inv.Mat[k]);
                    swapped = true;
                    break;
                }
            }
            if (!swapped) {
                throw std::runtime_error("Matrix is singular and cannot be inverted.");
            }
        }

        for (int j = i + 1; j < n; j++) {
            complex<float> factor = mat[j][i] / mat[i][i];
            for (int k = 0; k < n; k++) {
                mat[j][k] -= factor * mat[i][k];
                inv.Mat[j][k] -= factor * inv.Mat[i][k];
            }
        }
    }

    // Backward pass: eliminate entries above the diagonal (same ops on inv)
    for (int i = n - 1; i >= 0; i--) {
        for (int j = i - 1; j >= 0; j--) {
            complex<float> factor = mat[j][i] / mat[i][i];
            for (int k = 0; k < n; k++) {
                mat[j][k] -= factor * mat[i][k];
                inv.Mat[j][k] -= factor * inv.Mat[i][k];
            }
        }
    }

    // Normalize each row by its diagonal entry so mat becomes I and by then the inv is complete.
    for (int i = 0; i < n; i++) {
        complex<float> diag = mat[i][i];
        if (std::abs(diag) < 1e-9f) {
            throw std::runtime_error("Matrix is singular and cannot be inverted.");
        }
        for (int k = 0; k < n; k++) {
                mat[i][k] /= diag;
                inv.Mat[i][k] /= diag;
        }
    }

    return inv;
}


Matrix Matrix::Division(const Matrix &other) const {

    auto inv_mat = other.Inverse();
    return Multiply(inv_mat);
    
}
complex<float> Matrix::Determinant() const{

    if(!Square_Matrix()){
        
        throw std::runtime_error("can't find determinant of non-square matrix");
    }
    
    auto utmat = Mat;
    complex<float> determinant = 1;
    int swap = 1;

    for (int i = 0; i < n; i++) {
        // Partial Pivoting: Find a non-zero pivot below to avoid division by zero
        if (std::abs(utmat[i][i]) < 1e-9f) {
            bool swapped = false;
            for (int k = i + 1; k < n; k++) {
                if (std::abs(utmat[k][i]) > 1e-9f) {
                    std::swap(utmat[i], utmat[k]);
                    //when swapping rows you multiply deteriment by -1;
                    swapped = true;
                    swap *= -1;
                    break;
                }
            }
            if (!swapped){
                return 0;
            } // matrix rows aren't linearly indpendant
        }

        // Eliminate entries below the pivot A[i][i]
        for (int j = i + 1; j < n; j++) {
            complex<float> factor = utmat[j][i] / utmat[i][i];
            for (int k = i; k < m; k++) {
                utmat[j][k] -= factor * utmat[i][k];
            }
        }
    }
    for(int i = 0; i < n ; i++){
        determinant = determinant*utmat[i][i];
    }
    determinant *= swap;
    return determinant;
}

int main() {

    // Matrix mat1,mat2,result;
    // mat1.Matrix_Parsing("[1 2;3 5]");
    // mat2.Matrix_Parsing("[-5i  -4;-2-i +3i]");
    // cout<<"Mat1: \n";
    // mat1.Matrix_Printing();
    // cout<<endl;
    // cout<<"Mat2: \n";
    // mat2.Matrix_Printing();
    // cout<<endl;
    // result = mat1.Multiply(mat2);
    // cout<<"Multiplication of 2 matrices: \n";
    // result.Matrix_Printing();
    // cout<< endl;

    Matrix mat1,mat2,result;
    string Matrix1,Matrix2;
    int exponent;
    complex<float> ans;
    char op;

    getline(cin,Matrix1);
    mat1.Matrix_Parsing(Matrix1);

    cin>>op;

    switch(op){
        case '+':
            getline(cin,Matrix2);
            mat2.Matrix_Parsing(Matrix2);
            result=mat1.Plus(mat2);
            break;
        case '-':
            getline(cin,Matrix2);
            mat2.Matrix_Parsing(Matrix2);
            result=mat1.Subtract(mat2);
            break;
        case '*':
            getline(cin,Matrix2);
            mat2.Matrix_Parsing(Matrix2);
            result=mat1.Multiply(mat2);
            break;
        case '^':
            cin>>exponent;
            result=mat1.Power(exponent);
            break;
        case 'T':
            result=mat1.Transpose();
            break;
        case 'D':
            ans=mat1.Determinant();
            Print_Complex_Number(ans);
            return 0;
        case 'I':
            result=mat1.Inverse();
            break;
        case '/':
            getline(cin,Matrix2);
            mat2.Matrix_Parsing(Matrix2);
            result=mat1.Division(mat2);
            break;
        default:
            Throw_ERROR();
    }
    result.Matrix_Printing();
    return 0;
}