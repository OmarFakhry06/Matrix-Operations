#ifndef MAIN_H
#define MAIN_H

#include <iostream>
#include <vector>
#include <string>
#include <complex>
#include <cstdlib> 
#include <sstream> 
#include <algorithm>
#include <tuple>
#include <stdexcept>

using namespace std;

void Throw_ERROR(){
    throw invalid_argument("ERROR");
}


class Matrix{
    private:
        int n,m;
        vector<vector<complex<float>>> Mat;
    public:
        Matrix(){
            n=0;
            m=0;
            Mat.clear();
        }
        Matrix(int n2,int m2){
            n=n2;
            m=m2;
            Mat.resize(n,vector<complex<float>>(m,0));
        }
        
        
        void Matrix_Parsing(string s);
        void Matrix_Printing() const;
        bool Square_Matrix() const;
        Matrix Subtract(const Matrix &other) const;
        complex<float> Determinant() const;
        Matrix Plus(const Matrix &other) const;
        Matrix Multiply(const Matrix &other) const;
        Matrix Power(int exponent) const ;
        Matrix Transpose() const;
        Matrix Inverse() const;
        Matrix Division(const Matrix &other) const;
        Matrix Identity(int n) const;
};

void try_parse_float(const string& text, float& value)
{
    if (text.empty()) return Throw_ERROR();

    try {
        size_t parsed = 0;
        float parsed_value = stof(text, &parsed);

        if (parsed != text.size()) return Throw_ERROR();

        value = parsed_value;
        return;
    }
    catch (const invalid_argument&) {
        return Throw_ERROR();
    }
    catch (const out_of_range&) {
        return Throw_ERROR();
    }
}

void complex_extraction(const string& text, complex<float>& z){

    z=complex<float>(0,0);
    int sz=text.size();
    if(sz==0)return Throw_ERROR();

    int idx=sz-1;        
    if(text[idx]=='i')
    {
        //There is imaginary part
        string Img="";
        idx--;

        //Take only the imaginary part
        while(idx>=0 && (text[idx]!='+' && text[idx]!='-')){
            Img+=text[idx--];
        }

        //Add the imaginary part sign
        if(idx>=0){
            Img+=text[idx--];
        }

        //Reversing it back to its right orientation
        reverse(Img.begin(),Img.end());

        //Add '1' if there is only i in complex part
        if(Img=="+"||Img=="-"||Img=="")Img+='1';

        float imaginary;
        try_parse_float(Img,imaginary);
        z.imag(imaginary);
    }

    //Taking the real part
    string Real=text.substr(0,idx+1);
    if(Real=="")Real="0";

    float real;
    try_parse_float(Real,real);
    z.real(real);
}
void Print_Complex_Number(complex<float> z){
    cout<<real(z);
    if(imag(z)>=0)cout<<'+';
    cout<<imag(z);
    cout<<'i';
}



#endif
