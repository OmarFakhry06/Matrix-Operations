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
int main(){
    
    
}