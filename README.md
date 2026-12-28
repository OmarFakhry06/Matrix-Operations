# Matrix Operations

A C++ project implementing a `Matrix` class for matrix operations, including complex-number support.

## Project Structure

- **`main.h`** — Declares the `Matrix` class and its member functions.

## The `Matrix` Class

Declared in `main.h`, the `Matrix` class stores a matrix using:

- **`n`** — Number of rows.
- **`m`** — Number of columns.
- **`Mat`** — A 2D vector (`vector<vector<complex<float>>>`) holding the matrix elements.

## Member Functions

- `Matrix_Parsing(string s)` — Parses a string representation into `n`, `m`, and `Mat`.
- `Matrix_Printing() const` — Prints the matrix elements to standard output.
- `Square_Matrix() const` — Checks whether the matrix is square (`n == m`).
- `Determinant() const` — Computes the determinant of the matrix.
- `Plus(const Matrix &other) const` — Adds two matrices.
- `Multiply(const Matrix &other) const` — Multiplies two matrices.
- `Power(int exponent) const` — Raises the matrix to an integer power.
- `Transpose() const` — Returns the transpose of the matrix.
- `Inverse() const` — Returns the inverse of the matrix.
- `Division(const Matrix &other) const` — Divides the matrix by `other`.

### Error Handling
- `Throw_ERROR()` — Handles invalid operations or dimension mismatches.

## Team Responsibilities

- **Omar Fakhry (`test_parsing_io.cpp`)** — Input parsing (`Matrix_Parsing`) and output formatting (`Matrix_Printing`).
- **Omar Gamal (`test_add_sub_transpose.cpp`)** — Addition (`Plus`) and transpose (`Transpose`).
- **Hossam (`test_inv_det_div.cpp`)** — Square check (`Square_Matrix`), determinant (`Determinant`), inverse (`Inverse`), and division (`Division`).
- **Abdelrahman (`test_multiply_power.cpp`)** — Multiplication (`Multiply`) and matrix exponentiation (`Power`).


