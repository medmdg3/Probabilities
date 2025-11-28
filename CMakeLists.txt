cmake_minimum_required(VERSION 4.0)
project(Probabilities)

set(CMAKE_CXX_STANDARD 20)

add_executable(Probabilities main.cpp
        Probabilities.h
        Permutation.h
        RandomPick.h
        Repetition.h)
