// Dense.h
#ifndef DENSE_H
#define DENSE_H

#include "Activation.h"
#include <functional>
// Insert Dense class here...

namespace activation {
    Matrix relu( Matrix& m);
    Matrix softmax(Matrix& m);
}

class Dense {
private:
    Matrix _weights;
    Matrix _bias;
    std::function<Matrix(Matrix&)> _activation;

public:
    Dense(const Matrix& weights, const Matrix& bias, std::function<Matrix
    (Matrix&)> activation);

    // Getters
    Matrix get_weights() const;
    Matrix get_bias() const;
    std::function<Matrix(Matrix&)> get_activation() const;

    // Operator to apply the layer on the input
    Matrix operator()(const Matrix& input) const;
};








#endif //DENSE_H