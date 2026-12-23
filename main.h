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

using namespace std;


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
        void Throw_ERROR(){
            cout<<"ERROR!!\n";
        }
        void Matrix_Parsing(string s);
        void Matrix_Printing();
        bool Square_Matrix();
        complex<float> Determinant();
        Matrix Plus(const Matrix &other);
        Matrix Multiply(const Matrix &other);
        Matrix Power(int exponent);
        Matrix Transpose();
        Matrix Inverse();
        Matrix Division(const Matrix &other);
};

#endif