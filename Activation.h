// Activation.h
#ifndef ACTIVATION_H
#define ACTIVATION_H

#include <cmath>
#include "Matrix.h"

// Insert Activation namespace here...

namespace activation {
    Matrix relu(Matrix& m);
    Matrix softmax(Matrix& m);
}




#endif //ACTIVATION_H