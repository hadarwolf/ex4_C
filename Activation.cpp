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

    Matrix softmax(const Matrix& m) {
        Matrix result(m.get_rows(), m.get_cols());
        for (int i = 0; i < m.get_rows(); ++i) {
            // Find the max value in the row for numerical stability
            float max_val = m(i, 0);
            for (int j = 1; j < m.get_cols(); ++j) {
                if (m(i, j) > max_val) {
                    max_val = m(i, j);
                }
            }

            // Compute the exponentials and the sum of exponentials
            float sum = ZERO_FLOAT;
            for (int j = 0; j < m.get_cols(); ++j) {
                result(i, j) = std::exp(m(i, j) -
                                        max_val);
                sum += result(i, j);
            }

            // Normalize each element
            for (int j = 0; j < m.get_cols(); ++j) {
                result(i, j) /= sum;
            }
        }
        return result;
    }
}
