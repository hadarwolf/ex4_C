//
// Created by hadar on 15/07/2024.
//
#include "MlpNetwork.h"
#include <stdexcept> // For std::invalid_argument

MlpNetwork::MlpNetwork(const Matrix weights[], const Matrix biases[]) {
    // Initialize weights and biases arrays
    for (int i = 0; i < MLP_SIZE; ++i) {
        _weights[i] = weights[i];
        _biases[i] = biases[i];

        // Check dimensions consistency
        if (_weights[i].get_cols() != weights_dims[i].cols ||
            _weights[i].get_rows() != weights_dims[i].rows ||
            _biases[i].get_cols() != bias_dims[i].cols ||
            _biases[i].get_rows() != bias_dims[i].rows) {
            throw std::invalid_argument("Incorrect dimensions for weights"
                                        " or biases.");
        }
    }
}

digit MlpNetwork::operator()(const Matrix& input) const {
    Matrix output = input;
    for (int i = 0; i < MLP_SIZE - 1; ++i) {
        output = (_weights[i] * output) + _biases[i];
        output = activation::relu(output); // ReLU for hidden layers
    }

    // Apply the final layer separately
    output = (_weights[MLP_SIZE - 1] * output) + _biases[MLP_SIZE - 1];
    output = activation::softmax(output); // Softmax for the output layer

    // Find the digit with the highest probability
    digit result;
    result.value = output.argmax();
    result.probability = output(result.value, 0);
    // Use the value directly from the output matrix
    return result;
}