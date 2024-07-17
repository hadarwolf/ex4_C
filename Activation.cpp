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

//    Matrix softmax(const Matrix& m) {
//        Matrix result(m.get_rows(), m.get_cols());
//        for (int i = 0; i < m.get_rows(); ++i) {
//            // Find the max value in the row for numerical stability
//            float max_val = m(i, 0);
//            for (int j = 1; j < m.get_cols(); ++j) {
//                if (m(i, j) > max_val) {
//                    max_val = m(i, j);
//                }
//            }
//
//            // Compute the exponentials and the sum of exponentials
//            float sum = ZERO_FLOAT;
//            for (int j = 0; j < m.get_cols(); ++j) {
//                result(i, j) = std::exp(m(i, j) -
//                                        max_val);
//                sum += result(i, j);
//            }
//
//            // Normalize each element
//            for (int j = 0; j < m.get_cols(); ++j) {
//                result(i, j) /= sum;
//            }
//        }
//        return result;
//    }}

//    Matrix softmax(const Matrix &mat)
//    { Matrix new_mat(mat.get_rows(), mat.get_cols());
//     for(int r=0; r<mat.get_rows(); ++r)
//     {
//         for(int c=0; c<mat.get_cols(); ++c)
//         {
//            new_mat(r,c) = std::exp(mat(r,c));
//         }
//     }
//     float sum = new_mat.sum();
//     for(int r=0; r<mat.get_rows(); ++r)
//         {
//         for(int c=0; c<mat.get_cols(); ++c)
//         {
//            new_mat(r,c) /= sum;
//         }
//         }
//     return new_mat;
//     }
//}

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