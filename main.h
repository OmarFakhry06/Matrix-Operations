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
        void Throw_ERROR() const{
            throw invalid_argument("ERROR");
        }
        void Matrix_Parsing(string s);
        void Matrix_Printing() const;
        bool Square_Matrix() const;
        complex<float> Determinant() const;
        Matrix Plus(const Matrix &other) const;
        Matrix Multiply(const Matrix &other) const;
        Matrix Power(int exponent) const ;
        Matrix Transpose() const;
        Matrix Inverse() const;
        Matrix Division(const Matrix &other) const;
};

#endif
