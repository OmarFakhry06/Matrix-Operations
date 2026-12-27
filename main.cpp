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



bool float_num_check(string num){
    int sz=num.size();
    if(num=="" || num=="+" || num=="-" || num[sz-1]=='.')return 0;
    int idx=0;
    if(num[idx]=='+' || num[idx]=='-')idx++;
    bool decimal_point=0;
    for(;idx<sz;idx++){
        if(num[idx]>='0'&& num[idx]<='9')continue;
        if(num[idx]=='.' && decimal_point==0){
            decimal_point=1;
            continue;
        }
        return 0;
    }
    return 1;
}

pair<bool,complex<float>> complex_extraction(string num){
    complex<float> z(0,0);
    int len=num.size();
    if(len==0)return {0,z};
    int idx=len-1;
    if(num[idx]=='i')
    {
        string Img="";
        idx--;
        while(idx>=0 && (num[idx]!='+' && num[idx]!='-')){
            Img+=num[idx--];
        }
        if(idx>=0){
            Img+=num[idx--];
        }
        reverse(Img.begin(),Img.end());

        if(Img=="+"||Img=="-"||Img=="")Img+='1';

        // cout<<Img<<'\n'; 

        if(float_num_check(Img)==0){
            return {0,z};
        }
        z.imag(atof(Img.c_str()));
    }
    string Real=num.substr(0,idx+1);

    if(Real=="")Real="0";

    if(float_num_check(Real)==1){
        z.real(atof(Real.c_str()));
        return {1,z};
    }
    return {0,z};
}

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
        while(s[i]==' ')i++;
        string num="";
        while(i<len && s[i]!=' ' && s[i]!=']' && s[i]!=';'){
            num+=s[i];
            i++;
        }

        auto [flag,extracted_num] = complex_extraction(num);

        if(flag==0){
            return Throw_ERROR();
        }
        numbers.push_back(extracted_num);

        while(s[i]==' ')i++;
        if(s[i]==';'||s[i]==']'){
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
            cout<<real(Mat[i][j]);
            if(imag(Mat[i][j])>0){
                cout<<'+'<<imag(Mat[i][j])<<"i";
            }
            else if(imag(Mat[i][j])<0){
                cout<<imag(Mat[i][j])<<"i";
            }
            else cout<<"+0i";
            if(j!=m-1)cout<<"    ";
        }
        if(i!=n-1)cout<<'\n';
    }
    cout<<'\n'<<']';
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

int main() {

    Matrix mat1,mat2,result;
    mat1.Matrix_Parsing("[1 2;3 5]");
    mat2.Matrix_Parsing("[-5i  -4;-2-i +3i]");
    cout<<"Mat1: \n";
    mat1.Matrix_Printing();
    cout<<endl;
    cout<<"Mat2: \n";
    mat2.Matrix_Printing();
    cout<<endl;
    result = mat1.Multiply(mat2);
    cout<<"Multiplication of 2 matrices: \n";
    result.Matrix_Printing();
    cout<< endl;

}