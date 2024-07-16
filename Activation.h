// Activation.h
#ifndef ACTIVATION_H
#define ACTIVATION_H

#include <cmath>
#include "Matrix.h"

// Insert Activation namespace here...
typedef Matrix (*af)(const Matrix&);
namespace activation {
    Matrix relu(const Matrix& m);
    Matrix softmax(const Matrix& m);
}




#endif //ACTIVATION_H