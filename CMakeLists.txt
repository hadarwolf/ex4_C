cmake_minimum_required(VERSION 3.22)
project(ex4_hadar19)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(ex4_hadar19
        Activation.h
        Dense.h
        main.cpp
        Matrix.h
        MlpNetwork.h
        Matrix.cpp
        Activation.cpp
        Dense.cpp
        MlpNetwork.cpp)


add_executable(test10
        Activation.h
        Dense.h
        autotest_utils.h
        io/Test_10.cpp
        Matrix.h
        MlpNetwork.h
        Matrix.cpp
        Activation.cpp
        Dense.cpp
        MlpNetwork.cpp)

add_executable(test5
        Activation.h
        Dense.h
        autotest_utils.h
        io/Test_5.cpp
        Matrix.h
        MlpNetwork.h
        Matrix.cpp
        Activation.cpp
        Dense.cpp
        MlpNetwork.cpp)

add_executable(test13
        Activation.h
        Dense.h
        autotest_utils.h
        io/Test_13.cpp
        Matrix.h
        MlpNetwork.h
        Matrix.cpp
        Activation.cpp
        Dense.cpp
        MlpNetwork.cpp)

add_executable(test17
        Activation.h
        Dense.h
        autotest_utils.h
        io/Test_17.cpp
        Matrix.h
        MlpNetwork.h
        Matrix.cpp
        Activation.cpp
        Dense.cpp
        MlpNetwork.cpp)

add_executable(test18
        Activation.h
        Dense.h
        autotest_utils.h
        io/Test_18.cpp
        Matrix.h
        MlpNetwork.h
        Matrix.cpp
        Activation.cpp
        Dense.cpp
        MlpNetwork.cpp)
