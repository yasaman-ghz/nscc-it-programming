cmake_minimum_required(VERSION 4.4)
project(RationalNumbers)

set(CMAKE_CXX_STANDARD 23)

add_executable(RationalNumbers main.cpp
        RationalNumber.cpp
        RationalNumber.h
)
