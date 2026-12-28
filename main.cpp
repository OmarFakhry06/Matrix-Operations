#include "main.h"
#include "test_parsing_io.cpp"
#include "test_multiply_power.cpp"
#include "test_add_sub_transpose.cpp"
#include "test_inv_det_div.cpp"



int main() {

    Matrix mat1,mat2,result;
    string Matrix1,Matrix2;
    int exponent;
    complex<float> ans;
    string operatorLine;

    getline(cin,Matrix1);
    mat1.Matrix_Parsing(Matrix1);

    getline(cin,operatorLine);
    if(operatorLine.empty() || operatorLine.size()>1){
        Throw_ERROR();
    }
    char op=operatorLine[0];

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