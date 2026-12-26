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
bool float_num_check(string num){
    int idx=num.size()-1;
    bool decimal_point=0;
    while(idx>=0&&((num[idx]>='0'&&num[idx]<='9')||(num[idx]=='.'&&decimal_point==0))){
        if(num[idx]=='.')decimal_point=1;
        idx--;
    }
    if((idx==0&&(num[idx]=='+'||num[idx]=='-'))||idx<0)
        return 1;

    return 0;
}

pair<bool,complex<float>> complex_extraction(string num){
    complex<float> z(0,0);
    int len=num.size();
    if(len==0)return {0,z};
    int idx=len-1;
    if(num[len-1]=='i')
    {
        string Img="";
        idx--;
        while(idx>=0 && float_num_check(num[idx]+Img)){
            Img=num[idx]+Img;
            idx--;
        }
        if(Img=="+"||Img=="-"||Img=="")Img+='1';
        z.imag(atof(Img.c_str()));
    }
    string Real=num.substr(0,idx+1);
    if(float_num_check(Real)){
        z.real(atof(Real.c_str()));
        return {1,z};
    }
    return {0,z};
}

void Matrix::Matrix_Parsing(string s){
    n=0,m=0;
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


int main(){
    Matrix mat1,mat2,result;
    mat1.Matrix_Parsing("[2+3i  3i;2 3+3i]");
    mat2.Matrix_Parsing("[5i  4+2i;3+5i 5]");
    cout<<"Mat1: \n";
    mat1.Matrix_Printing();
    cout<<endl;
    cout<<"Mat2: \n";
    mat2.Matrix_Printing();
    cout<<endl;
    result = mat1.Plus(mat2);
    cout<<"Summation of 2 matrices: \n";
    result.Matrix_Printing();
    cout<< endl;
    cout<<"Transpose of mat1: \n";
    result = mat1.Transpose();
    result.Matrix_Printing();
}
