//
// Created by hadar on 15/07/2024.
//
#include "Activation.h"
#include <algorithm>
#include <cmath>
#define ZERO_FLOAT 0.0f

namespace activation {
    Matrix relu(const Matrix& m) {
        Matrix result(m.get_rows(), m.get_cols());
        for (int i = 0; i < m.get_rows() * m.get_cols(); ++i) {
            result[i] = std::max(ZERO_FLOAT, m[i]);
        }
        return result;
    }



Matrix softmax(const Matrix &mat) {
    float sum = 0;
    Matrix new_mat(mat.get_rows(), mat.get_cols());

    for (int i = 0; i < mat.get_rows() * mat.get_cols(); ++i)
        {
            sum+= std::exp(mat[i]);
        }
    for (int j = 0; j < mat.get_rows() * mat.get_cols(); ++j)
        {
            new_mat[j] = std::exp(mat[j]) /sum;
        }
    return new_mat;
}}