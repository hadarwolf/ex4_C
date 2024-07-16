//
// Created by hadar on 15/07/2024.
//
// Dense layer class
#include "Matrix.h"
#include "Activation.h"
#include <functional>

#include "Dense.h"

// Constructor
Dense::Dense(const Matrix& weights, const Matrix& bias, std::function<Matrix
            (Matrix&)> activation)
        : _weights(weights), _bias(bias), _activation(activation) {}

// Getters
Matrix Dense::get_weights() const {
    return _weights;
}

Matrix Dense::get_bias() const {
    return _bias;
}

std::function<Matrix(Matrix&)> Dense::get_activation() const {
    return _activation;
}

// Operator to apply the layer on the input
Matrix Dense::operator()(const Matrix& input) const {
    Matrix result = (_weights * input) + _bias;
    return _activation(result);
}








//
//    Dense(const Matrix &w, const Matrix &b, ActivationFunction af)
//            : weights(w), bias(b), activationFunction(af) {
//        // Verify dimensions if needed
//        if (w._col != b._row) {
//            throw std::invalid_argument(
//                    "Dimension mismatch between weights and bias.");
//        }
//    }
//
//    // Operator () to apply the layer
//    Matrix operator()(const Matrix &input) const {
//        if (input._col != weights._col) {
//            throw std::invalid_argument(
//                    "Input dimensions do not match weight dimensions.");
//        }
//
//        Matrix output(input._row, weights._row);
//        for (int i = 0; i < input._row; ++i) {
//            for (int j = 0; j < weights._row; ++j) {
//                float sum = 0.0f;
//                for (int k = 0; k < input._col; ++k) {
//                    sum += input(i, k) * weights(k, j);
//                }
//                output(i, j) = sum + bias(j, 0);
//            }
//        }
//
//        return activationFunction(output);
//    }
//};