//
// Created by hadar on 14/07/2024.
//
#include "Matrix.h"
#include <iostream>
#include <stdexcept>
#include <cmath>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <cstring>
#define ZERO_FLOAT 0.0f
#define ABS 0.001
Matrix::Matrix(int rows, int cols):_row(rows), _col(cols){
    vec = new float[_row*_col]{ZERO_FLOAT};
}


Matrix::Matrix() : _row(1), _col(1) {
    vec = new float[1]{ZERO_FLOAT};
}

Matrix::Matrix(const Matrix& m):_row(m._row), _col(m._col){
    vec = new float [_row*_col];
    std::copy(m.vec, m.vec+(_row*_col),vec);
}

Matrix::~Matrix(){
    delete[] vec;
}

int Matrix::get_rows() const {
    return _row;
}

// Getter for number of columns
int Matrix::get_cols() const {
    return _col;
}

Matrix& Matrix::transpose() {
    // Allocate memory for the transposed matrix
    float* transp_vec = new float[_col * _row];

    // Perform the transpose
    for (int i = 0; i < _row; ++i) {
        for (int j = 0; j < _col; ++j) {
            transp_vec[j * _row + i] = vec[i * _col + j];
        }
    }

    // Swap dimensions (_row and _col)
    std::swap(_row, _col);

    // Deallocate old memory
    delete[] vec;

    // Assign transposed matrix to vec
    vec = transp_vec;
    return *this;
}

Matrix& Matrix::vectorize(){
       _row = _row*_col;
       _col = 1;
       return *this;
}
// Function to print matrix values
Matrix& Matrix::plain_print() const {
    for (int i = 0; i < _row * _col; ++i) {
        if (i % _col == 0 && i != 0) {
            std::cout << std::endl;
        }
        std::cout << vec[i] << " ";
    }
    std::cout << std::endl; // Ensure the final line ends correctly
    return const_cast<Matrix &>(*this);
}

Matrix Matrix::dot(const Matrix& other) const{
        // Check if dimensions match
        if (_row != other._row || _col != other._col) {
            throw std::invalid_argument("Matrices must have the same "
                                        "dimensions for dot product.");
        }

        // Create a result matrix with the same dimensions
        Matrix result(_row, _col);

        // Compute the dot product
        for (int i = 0; i < _row * _col; ++i) {
            result.vec[i] = vec[i] * other.vec[i];
        }

        return result;
}

float Matrix::norm() const {
    float sum = ZERO_FLOAT;
    for (int i = 0; i < _row * _col; ++i) {
        sum += vec[i] * vec[i];
    }
    return std::sqrt(sum);
}

// Function to compute the reduced row echelon form
Matrix Matrix::rref() const {
    Matrix result(*this); // Create a copy of the original matrix
    int lead = 0;
    for (int r = 0; r < _row; ++r) {
        if (lead >= _col) {
            return result;
        }
        int i = r;
        while (std::abs(result.vec[i * _col + lead]) < ABS) {
            ++i;
            if (i == _row) {
                i = r;
                ++lead;
                if (lead == _col) {
                    return result;
                }
            }
        }
        // Swap rows i and r
        for (int j = 0; j < _col; ++j) {
            std::swap(result.vec[r * _col + j], result.vec[i * _col + j
                                        ]);
        }
        // Normalize row r
        float lv = result.vec[r * _col + lead];
        for (int j = 0; j < _col; ++j) {
            result.vec[r * _col + j] /= lv;
        }
        // Make all rows except row r have 0 in column lead
        for (int i = 0; i < _row; ++i) {
            if (i != r) {
                lv = result.vec[i * _col + lead];
                for (int j = 0; j < _col; ++j) {
                    result.vec[i * _col + j] -= lv * result.vec[r * _col + j];
                }
            }
        }
        ++lead;
    }
    return result;
}
int Matrix::argmax() const {
    int arg_max = 0;
    float num_max = vec[0];
    for (int i = 1; i < _row * _col; ++i){
         if (vec[i] > num_max){
            arg_max = i;
            num_max = vec[i];
        }
    }
    return arg_max;
}

float Matrix::sum() const{
    float sum = ZERO_FLOAT;
    for (int i = 1; i < _row * _col; ++i){
        sum += vec[i];
    }
    return sum;
}


// += operator for matrix addition
Matrix& Matrix::operator+=(const Matrix& other) {
    // Check if dimensions match
    if (_row != other._row || _col != other._col) {
        throw std::invalid_argument("Matrix dimensions must match"
                                    " for addition.");
    }

    // Perform element-wise addition
    for (int i = 0; i < _row * _col; ++i) {
        vec[i] += other.vec[i];
    }

    return *this;  // Return the modified matrix
}

// + operator for matrix addition (non-member function)
Matrix operator+(const Matrix& a, const Matrix& b) {
    // Check if dimensions match
    if (a.get_rows() != b.get_rows() || a.get_cols() != b.get_cols()) {
        throw std::invalid_argument("Matrix dimensions must match "
                                    "for addition.");
    }

    // Create a new matrix to store the result
    Matrix result(a.get_rows(), a.get_cols());

    // Perform element-wise addition
    for (int i = 0; i < result.get_rows() * result.get_cols(); ++i) {
        result.vec[i] = a.vec[i] + b.vec[i];
    }

    return result;
}


// Assignment operator
Matrix& Matrix::operator=(const Matrix& other) {
    if (this != &other) {
        // Check if dimensions match
        if (_row != other._row || _col != other._col) {
            // Resize current matrix if dimensions do not match
            delete[] vec;
            _row = other._row;
            _col = other._col;
            vec = new float[_row * _col];
        }

        // Perform element-wise copy
        for (int i = 0; i < _row * _col; ++i) {
            vec[i] = other.vec[i];
        }
    }
    return *this;
}
//
//Matrix Matrix::operator*(const Matrix &rhs) const
// {
//     if(_col != rhs._row)
//     {
//     throw std::exception();
//     }
//     Matrix new_mat(_row, rhs._col);
//     for (int r=0; r<_row; ++r)
//     {
//        for (int c=0; c<rhs._col; ++c)
//        {
//        new_mat.vec[r*_row +c] = 0;
//            for (int i=0; i<_col; ++i)
//            {
//            new_mat.vec[r*_row +c] += vec[r*_row +i] * rhs.vec[r*_row +c];
//        }
//     }
//     }
//     return new_mat;
// }

//* operator multiply matrix a*b
//Matrix operator*(const Matrix& a, const Matrix& b) {
//    // Check if dimensions match
//    if ( b.get_rows() != a.get_cols() ) {
//        throw std::invalid_argument("Matrix dimensions must match "
//                                    "for addition.");
//    }
//
//    // Create a new matrix to store the result
//    Matrix result(a.get_rows(), b.get_cols());
//
//    // Perform element-wise addition
//    for (int i = 0; i < result.get_rows() * result.get_cols(); ++i) {
//        result.vec[i] = a.vec[i] * b.vec[i];
//    }
//
//    return result;
//}

Matrix operator*(const Matrix& a, const Matrix& b) {
    // Check if dimensions match for matrix multiplication
    if (a.get_cols() != b.get_rows()) {
        throw std::invalid_argument("Matrix dimensions must match for multiplication.");
    }

    // Create a new matrix to store the result
    Matrix result(a.get_rows(), b.get_cols());

    // Perform matrix multiplicatio
    for (int i = 0; i < a.get_rows(); ++i) {
        for (int j = 0; j < b.get_cols(); ++j) {
            float sum = ZERO_FLOAT;
            for (int k = 0; k < a.get_cols(); ++k) {
                sum += a(i, k) * b(k, j);
            }
            result(i, j) = sum;
        }
    }

    return result;
}

//* operator multiply matrix  with scalar m*c
Matrix Matrix::operator*(float c) const {
    // Create a new matrix to store the result
    Matrix result(_row, _col);

    // Perform element-wise addition
    for (int i = 0; i < _row*_col; ++i) {
        result.vec[i] = vec[i] * c;
    }

    return result;
}

//* operator multiply matrix  with scalar c*m
Matrix operator*(float c , const Matrix& m) {
    // Create a new matrix to store the result
    Matrix result(m.get_rows(), m.get_cols());

    // Perform element-wise addition
    for (int i = 0; i < result.get_rows() * result.get_cols(); ++i) {
        result.vec[i] = m.vec[i] * c;
    }

    return result;
}

float& Matrix::operator[](int indx){
    if (indx > _row*_col || indx< 0 ){
        throw std::out_of_range("Index out of range");
    }
    return vec[indx];
}

float Matrix::operator[](int k) const
 {
     if(k<0 || k>=_row*_col)
     {
     throw std::exception();
     }
     return vec[k];}


// Access operator for element access and modification
float& Matrix::operator()(int row, int col) {
    if (row < 0 || row >= _row || col < 0 || col >= _col) {
        throw std::out_of_range("Matrix indices out of range.");
    }
    return vec[(row * _col) + col];
}

float Matrix::operator()(int row, int col) const
{
    if(row < 0 || row >= _row || col<0 || col>= _col)
     {
     throw std::exception();}
    return vec[(row * _col) + col];}

//fsa
// Output operator for easy printing of matrices
std::ostream& operator<<(std::ostream& os, const Matrix& matrix) {
    for (int i = 0; i < matrix._row; ++i) {
        for (int j = 0; j < matrix._col; ++j) {
            os << matrix.vec[i * matrix._col + j] << " ";
        }
        os << std::endl;
    }
    return os;
}
// Output operator for easy printing of matrices
//std::ostream& operator<<(std::ostream& os, const Matrix& matrix) {
//    for (int i = 0; i < matrix.get_rows(); ++i) {
//        for (int j = 0; j < matrix.get_cols(); ++j) {
//            os << matrix(i, j) << " ";
//        }
//        os << std::endl;
//    }
//    return os;
//}

// Input streaming operator>>
//std::istream& operator>>(std::istream& is, Matrix& matrix) {
//    // Read dimensions
//    int rows, cols;
//    is >> rows >> cols;
//
//    // Allocate memory for the matrix
//    matrix = Matrix(rows, cols);
//
//    // Read matrix elements
//    for (int i = 0; i < rows * cols; ++i) {
//        is >> matrix.vec[i];
//    }
//
//    return is;
//}

//sfsdfsadfsgfs

//std::istream& operator>>(std::istream& is, Matrix& matrix) {
//    // Read matrix elements directly as binary data
//    is.read(reinterpret_cast<char*>(&matrix.vec[0]), matrix._row * matrix._col * sizeof(float));
//    return is;
//}

std::istream& operator>>(std::istream& is, Matrix& matrix) {
    // Calculate the expected size in bytes
    std::streamsize expected_size = matrix._row * matrix._col * sizeof(float);

    // Allocate a temporary buffer
    char* buffer = new char[expected_size];

    // Read the data into the temporary buffer
    is.read(buffer, expected_size);

    // Check if the actual read size matches the expected size
    if (is.gcount() != expected_size) {
        delete[] buffer;
        throw std::runtime_error("Matrix dimensions do not match the input data size.");
    }

    // Copy the data from the buffer to the matrix
    std::memcpy(matrix.vec, buffer, expected_size);

    // Clean up the temporary buffer
    delete[] buffer;

    return is;
}