// Matrix.h
#ifndef MATRIX_H
#define MATRIX_H
#include <iostream>



// You don't have to use the struct. Can help you with MlpNetwork.h
struct matrix_dims {
    int rows, cols;
};


// Insert Matrix class here...
class Matrix{
    private:
        int _row,_col;
        float *vec;

    public:
        Matrix(int rows, int cols);
        Matrix();
        Matrix(const Matrix& m);
        ~Matrix();
        int get_rows()const;
        int get_cols()const;
        Matrix& transpose();
        Matrix& vectorize();
        Matrix& plain_print() const;
        Matrix dot(const Matrix& other) const;
        float norm() const;
        Matrix rref() const;
        int argmax() const ;
        float sum() const ;
        Matrix& operator+=(const Matrix& other);
        friend Matrix operator+(const Matrix& a , const Matrix& b);
        Matrix& operator=(const Matrix& other);
        friend Matrix operator*(const Matrix& a, const Matrix& b);
//        Matrix operator*(const Matrix &rhs) const;
        Matrix operator*(float c) const;
        friend Matrix operator*(float c , const Matrix& m);
        float& operator()(int row, int col);
        float operator()(int i, int j) const;
        float& operator[](int indx);
        float operator[](int k) const;
        friend std::ostream& operator<<(std::ostream& os, const Matrix& matrix
                                                                        );
        friend std::istream& operator>>(std::istream& is, Matrix& matrix);
};



#endif //MATRIX_H