#include "main.h"

//For testing only
// #include "test_parsing_io.cpp"

using namespace std;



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
        if (std::abs(mat[i][i]) < 1e-6f) {
            bool swapped = false;
            for (int k = i + 1; k < n; k++) {
                if (std::abs(mat[k][i]) > 1e-6f) {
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
        if (std::abs(mat[i][i]) < 1e-6f) { // <-- added guard
            throw std::runtime_error("Matrix is singular and cannot be inverted.");
        }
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
        if (std::abs(diag) < 1e-6f) {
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
        if (std::abs(utmat[i][i]) < 1e-6f) {
            bool swapped = false;
            for (int k = i + 1; k < n; k++) {
                if (std::abs(utmat[k][i]) > 1e-6f) {
                    std::swap(utmat[i], utmat[k]);
                    //when swapping rows you multiply deteriment by -1;
                    swapped = true;
                    swap = swap * (-1);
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

//For Testing only
// int main(){
//     Matrix mat1,mat2,result;
//     complex<float> z;
//     mat1.Matrix_Parsing("[1 2+i;3 5]");
//     mat2.Matrix_Parsing("[-5i  -4;-2-i +3i]");
//     cout<<"Mat1: \n";
//     mat1.Matrix_Printing();
//     cout<<endl;
//     cout<<"Mat2: \n";
//     mat2.Matrix_Printing();
//     cout<<endl;
//     result = mat1.Division(mat2);
//     cout<<"Divide Mat1 by Mat2: \n";
//     result.Matrix_Printing();
//     cout<< endl;
//     cout<<"Determinant of Mat1: \n";
//     z=mat1.Determinant();
//     Print_Complex_Number(z);
//     cout<<endl;
//     cout<<"Inverse of Mat1: \n";
//     result=mat1.Inverse();
//     result.Matrix_Printing();
//     cout<< endl;
// }
